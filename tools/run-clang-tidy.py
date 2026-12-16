#!/usr/bin/env python3
"""
Runs clang-tidy in parallel on the project's translation units, as listed in the
compilation database of a build directory (CMAKE_EXPORT_COMPILE_COMMANDS).

Headers are not analyzed on their own; their diagnostics come from the translation
units that include them (see HeaderFilterRegex in .clang-tidy) and are reported
once, however many translation units include them.

Writes the complete, deduplicated diagnostics to a log file and prints a summary.
Exits with 1 if there are any diagnostics, otherwise 0.

With --changed-files, only the translation units affected by the listed files are
analyzed: the changed source files themselves and every source file that includes
a changed header, at least transitively. A change to a Clang-Tidy or CMake
configuration file (or to this script) affects all translation units.

With --fix, the suggested fixes are collected per translation unit and applied
afterward in one go (via clang-apply-replacements), so that a header included by
several translation units is not edited concurrently or more than once.
"""

import argparse
import collections
import concurrent.futures
import datetime
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time

REPO_ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
SOURCE_ROOTS = ['flangee77/src', 'flangee77-tests/src', 'HelloWorld/src']

# The LLVM version the configuration is maintained for (also used by the CI).
# Other versions may know different checks (or the same ones by other names).
EXPECTED_VERSION = '23.1.7'
DEFAULT_CLANG_TIDY_LOCATIONS = [
    r'C:\Program Files\LLVM\bin\clang-tidy.exe',
    '/usr/bin/clang-tidy-23',
]

# Files whose change affects every translation unit, matched against the file name.
GLOBAL_CONFIG_RE = re.compile(r'^(\.clang-tidy|CMakeLists\.txt|CMakePresets\.json|.*\.cmake|run-clang-tidy\.py)$')
INCLUDE_RE = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]')

DIAGNOSTIC_RE = re.compile(r'^(?P<path>.+?):(?P<line>\d+):(?P<col>\d+): (?P<level>warning|error): (?P<message>.*?)(?: \[(?P<check>[^\]]+)\])?$')
NOTE_RE = re.compile(r'^.+?:\d+:\d+: note: ')
NOISE_RE = re.compile(r'^(\d+ warnings? (and \d+ errors? )?generated\.|Suppressed \d+ warnings? .*|Use -header-filter=.*|Error while processing .*)$')


def to_repo_path(path):
    path = os.path.normpath(path)
    try:
        rel = os.path.relpath(path, REPO_ROOT)
    except ValueError:
        return path.replace(os.sep, '/')
    return path.replace(os.sep, '/') if rel.startswith('..') else rel.replace(os.sep, '/')


def is_project_source(repo_path):
    return any(repo_path.startswith(root + '/') for root in SOURCE_ROOTS)


def load_translation_units(build_dir, filters):
    with open(os.path.join(build_dir, 'compile_commands.json'), encoding='utf-8') as f:
        entries = json.load(f)
    units = set()
    for entry in entries:
        path = entry['file']
        if not os.path.isabs(path):
            path = os.path.join(entry['directory'], path)
        repo_path = to_repo_path(path)
        if not is_project_source(repo_path):
            continue
        if filters and not any(re.search(f, repo_path) for f in filters):
            continue
        units.add(repo_path)
    return sorted(units)


def resolve_include(including_path, kind, name):
    """Resolves an include to a project file (as tools/check-includes.py does), or None."""
    candidates = []
    if kind == '"':
        candidates.append(os.path.join(os.path.dirname(including_path), name))
    candidates.extend(os.path.join(root, name) for root in SOURCE_ROOTS)
    for candidate in candidates:
        candidate = os.path.normpath(candidate).replace(os.sep, '/')
        if os.path.isfile(os.path.join(REPO_ROOT, candidate)):
            return candidate
    return None


def collect_includers():
    """Maps each project file to the project files that include it directly."""
    includers = collections.defaultdict(set)
    for root in SOURCE_ROOTS:
        for directory, _, names in os.walk(os.path.join(REPO_ROOT, root)):
            for name in names:
                if not name.endswith(('.h', '.cpp')):
                    continue
                path = to_repo_path(os.path.join(directory, name))
                with open(os.path.join(REPO_ROOT, path), encoding='utf-8', errors='replace') as f:
                    for line in f:
                        m = INCLUDE_RE.match(line)
                        included = m and resolve_include(path, *m.groups())
                        if included:
                            includers[included].add(path)
    return includers


def affected_units(units, changed_files_path):
    """
    Returns the translation units affected by the files listed (one repository path
    per line) in the given file, or all of them if a global configuration file changed.
    """
    with open(changed_files_path, encoding='utf-8') as f:
        changed = {line.strip().replace('\\', '/') for line in f if line.strip()}
    if any(GLOBAL_CONFIG_RE.match(os.path.basename(path)) for path in changed):
        return units
    # Deleted files are of no interest; their includers have changed as well.
    affected = {path for path in changed if is_project_source(path) and os.path.isfile(os.path.join(REPO_ROOT, path))}
    if any(path.endswith('.h') for path in affected):
        includers = collect_includers()
        pending = list(affected)
        while pending:
            for includer in includers[pending.pop()]:
                if includer not in affected:
                    affected.add(includer)
                    pending.append(includer)
    return [unit for unit in units if unit in affected]


def parse_output(output):
    """Splits clang-tidy output into diagnostics, each with its notes and snippets."""
    diagnostics = []
    current = None
    for line in output.splitlines():
        if NOISE_RE.match(line):
            continue
        m = DIAGNOSTIC_RE.match(line)
        if m and not NOTE_RE.match(line):
            current = {
                'path': to_repo_path(m['path']),
                'line': int(m['line']),
                'col': int(m['col']),
                'level': m['level'],
                'message': m['message'],
                'check': m['check'] or '(none)',
                'details': [],
            }
            diagnostics.append(current)
        elif current is not None:
            current['details'].append(line)
    return diagnostics


def run_one(clang_tidy, build_dir, unit, extra_args, fixes_path):
    cmd = [clang_tidy, '-p', build_dir, '--quiet', *extra_args]
    if fixes_path:
        cmd.append(f'--export-fixes={fixes_path}')
    cmd.append(os.path.join(REPO_ROOT, unit))
    proc = subprocess.run(cmd, cwd=REPO_ROOT, capture_output=True, text=True, encoding='utf-8', errors='replace')
    output = proc.stdout + '\n' + proc.stderr
    diagnostics = parse_output(output)
    # A failure without any diagnostics means clang-tidy did not get to analyze
    # the unit at all (e.g., no checks enabled or a broken configuration).
    failure = None
    if proc.returncode != 0 and not diagnostics:
        # Prefers the actual error (e.g., a location-less one about the command
        # line) over the generic "Error while processing ..." summary.
        lines = [l.strip() for l in (proc.stderr + '\n' + proc.stdout).splitlines() if l.strip()]
        failure = next((l for l in lines if 'error:' in l), lines[0] if lines else f'exit code {proc.returncode}')
    return unit, failure, diagnostics


def find_clang_tidy(explicit):
    """Prefers an explicit choice, then the default LLVM installation, then the PATH."""
    if explicit:
        return explicit
    if os.environ.get('CLANG_TIDY'):
        return os.environ['CLANG_TIDY']
    for candidate in DEFAULT_CLANG_TIDY_LOCATIONS:
        if os.path.isfile(candidate):
            return candidate
    found = shutil.which('clang-tidy')
    if not found:
        sys.exit('ERROR: clang-tidy not found; use --clang-tidy or the CLANG_TIDY environment variable to specify it.')
    return found


def normalize_fix_paths(fixes_dir):
    """
    Spells every file path in the exported fixes the same way. A header reached
    via differently spelled include paths (e.g., "a/b.h" and "a/./b.h") would
    otherwise be taken for different files, and the same fix applied repeatedly.
    """
    path_re = re.compile(r"^(\s*-?\s*FilePath:\s*)'((?:[^']|'')*)'", re.M)
    for name in os.listdir(fixes_dir):
        full = os.path.join(fixes_dir, name)
        with open(full, encoding='utf-8') as f:
            text = f.read()
        text = path_re.sub(lambda m: m[1] + "'" + os.path.normcase(os.path.normpath(m[2].replace("''", "'"))).replace("'", "''") + "'", text)
        with open(full, 'w', encoding='utf-8') as f:
            f.write(text)


def apply_fixes(clang_tidy, fixes_dir):
    normalize_fix_paths(fixes_dir)
    name ='clang-apply-replacements' + ('.exe' if os.name == 'nt' else '')
    tool = os.path.join(os.path.dirname(clang_tidy), name)
    if not os.path.isfile(tool):
        tool = shutil.which('clang-apply-replacements')
    if not tool:
        sys.exit('ERROR: clang-apply-replacements not found (expected next to clang-tidy or in the PATH).')
    proc = subprocess.run([tool, fixes_dir], capture_output=True, text=True)
    if proc.returncode != 0:
        sys.exit(f'ERROR: clang-apply-replacements failed:\n{proc.stdout}{proc.stderr}')


def get_version(clang_tidy):
    output = subprocess.run([clang_tidy, '--version'], capture_output=True, text=True).stdout
    m = re.search(r'version (\S+)', output)
    return m.group(1) if m else 'unknown'


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('-p', '--build-dir', default='build/msvc-x64-debug', help='build directory containing compile_commands.json (default: %(default)s)')
    parser.add_argument('-j', '--jobs', type=int, default=os.cpu_count(), help='number of parallel clang-tidy processes (default: %(default)s)')
    parser.add_argument('--clang-tidy', help='clang-tidy executable (default: CLANG_TIDY environment variable, then the default LLVM installation, then the PATH)')
    parser.add_argument('--log', help='log file (default: clang-tidy-<timestamp>.log in the repository root)')
    parser.add_argument('--checks', help='overrides the enabled checks, e.g., "-*,readability-trailing-comma" (passed through to clang-tidy)')
    parser.add_argument('--fix', action='store_true', help='apply the suggested fixes')
    parser.add_argument('--changed-files', metavar='FILE', help='only analyze the translation units affected by the files listed in FILE (one repository path per line)')
    parser.add_argument('--require-version', action='store_true', help=f'fail unless clang-tidy is of the LLVM version the configuration is maintained for ({EXPECTED_VERSION})')
    parser.add_argument('--extra-arg', action='append', default=[], help='additional argument passed through to clang-tidy')
    parser.add_argument('filters', nargs='*', help='only analyze translation units whose repository path matches any of these regular expressions')
    args = parser.parse_args()

    build_dir = os.path.normpath(os.path.join(REPO_ROOT, args.build_dir))
    clang_tidy = find_clang_tidy(args.clang_tidy)
    units = load_translation_units(build_dir, args.filters)
    if not units:
        sys.exit('ERROR: no matching translation units found.')

    version = get_version(clang_tidy)
    print(f'{clang_tidy} (LLVM {version})')
    if version != EXPECTED_VERSION:
        if args.require_version:
            sys.exit(f'ERROR: The configuration is maintained for LLVM {EXPECTED_VERSION}.')
        print(f'WARNING: The configuration is maintained for LLVM {EXPECTED_VERSION}; results may differ.')

    log_path = args.log or os.path.join(REPO_ROOT, f'clang-tidy-{datetime.datetime.now():%Y-%m-%d_%H-%M-%S}.log')

    if args.changed_files:
        units = affected_units(units, args.changed_files)
        if not units:
            open(log_path, 'w', encoding='utf-8').close()
            print('No translation units affected by the changed files.')
            return 0

    print(f'Analyzing {len(units)} translation unit(s) with {args.jobs} job(s) ...')

    extra_args = list(args.extra_arg)
    if args.checks:
        extra_args.append(f'--checks={args.checks}')
    fixes_dir = tempfile.mkdtemp(prefix='clang-tidy-fixes-') if args.fix else None

    unique = {}
    failed_units = []
    tool_failures = []
    start = time.monotonic()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = [
            pool.submit(run_one, clang_tidy, build_dir, u, extra_args, fixes_dir and os.path.join(fixes_dir, f'{i}.yaml'))
            for i, u in enumerate(units)
        ]
        for done, future in enumerate(concurrent.futures.as_completed(futures), 1):
            unit, failure, diagnostics = future.result()
            if failure:
                tool_failures.append((unit, failure))
            for d in diagnostics:
                key = (d['path'], d['line'], d['col'], d['check'], d['message'])
                unique.setdefault(key, d)
            if any(d['level'] == 'error' for d in diagnostics):
                failed_units.append(unit)
            print(f'\r[{done}/{len(units)}] {unit:<100.100}', end='', flush=True)
    print(f'\nDone in {time.monotonic() - start:.0f} s.')

    if fixes_dir:
        try:
            apply_fixes(clang_tidy, fixes_dir)
        finally:
            shutil.rmtree(fixes_dir, ignore_errors=True)
        print('Fixes applied; the diagnostics below are from before applying them.')

    diagnostics = sorted(unique.values(), key=lambda d: (d['path'], d['line'], d['col'], d['check']))

    with open(log_path, 'w', encoding='utf-8') as log:
        for d in diagnostics:
            log.write(f"{d['path']}:{d['line']}:{d['col']}: {d['level']}: {d['message']} [{d['check']}]\n")
            for line in d['details']:
                log.write(line + '\n')

    by_check = collections.Counter(d['check'] for d in diagnostics)
    by_file = collections.Counter(d['path'] for d in diagnostics)
    print(f'\n{len(diagnostics)} unique diagnostic(s) in {len(by_file)} file(s); log: {to_repo_path(log_path)}')
    if by_check:
        print('\nBy check:')
        for check, count in by_check.most_common():
            print(f'  {count:6}  {check}')
    if failed_units:
        print(f'\n{len(failed_units)} translation unit(s) with errors (e.g., unparsable), first ones:')
        for unit in sorted(failed_units)[:10]:
            print(f'  {unit}')
    if tool_failures:
        print(f'\n{len(tool_failures)} translation unit(s) not analyzed at all, first ones:')
        for unit, failure in sorted(tool_failures)[:10]:
            print(f'  {unit}: {failure}')
    return 1 if diagnostics or tool_failures else 0


if __name__ == '__main__':
    sys.exit(main())
