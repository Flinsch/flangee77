#!/usr/bin/env python3
"""
Runs clang-tidy in parallel on the project's translation units, as listed in the
compilation database of a build directory (CMAKE_EXPORT_COMPILE_COMMANDS).

Headers are not analyzed on their own; their diagnostics come from the translation
units that include them (see HeaderFilterRegex in .clang-tidy) and are reported
once, however many translation units include them.

Writes the complete, deduplicated diagnostics to a log file and prints a summary.
Exits with 1 if there are any diagnostics, otherwise 0.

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
        lines = (proc.stderr + '\n' + proc.stdout).splitlines()
        failure = next((l.strip() for l in lines if l.strip()), f'exit code {proc.returncode}')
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
        print(f'WARNING: The configuration is maintained for LLVM {EXPECTED_VERSION}; results may differ.')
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

    log_path = args.log or os.path.join(REPO_ROOT, f'clang-tidy-{datetime.datetime.now():%Y-%m-%d_%H-%M-%S}.log')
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
