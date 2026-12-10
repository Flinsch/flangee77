#!/usr/bin/env python3
"""
Checks the include conventions around CoreLabs/root.h:

1. Standard headers already provided by root.h are not included again.
2. Every file includes root.h, at least transitively.
3. A file includes root.h directly only if it includes no other project header.

With --fix, violations are corrected in place (as far as possible).
Exits with 1 if violations remain, otherwise 0.
"""

import argparse
import os
import re
import sys

REPO_ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
SOURCE_ROOTS = ['flangee77/src', 'flangee77-tests/src', 'HelloWorld/src']
ROOT_HEADER = 'flangee77/src/CoreLabs/root.h'
ROOT_INCLUDE_LINE = '#include <CoreLabs/root.h>'

INCLUDE_RE = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]')
GUARD_DEFINE_RE = re.compile(r'^\s*#\s*define\s+\w+_H\s*$')


class SourceFile:

    def __init__(self, path):
        self.path = path
        with open(os.path.join(REPO_ROOT, path), 'rb') as f:
            data = f.read()
        self.newline = '\r\n' if b'\r\n' in data else '\n'
        self.lines = data.decode('utf-8').splitlines()
        self.has_final_newline = data.endswith(b'\n')
        self.parse()

    def parse(self):
        # Each entry: (line index, kind, name, resolved project path or None).
        self.includes = []
        for i, line in enumerate(self.lines):
            m = INCLUDE_RE.match(line)
            if m:
                kind, name = m.groups()
                self.includes.append((i, kind, name, resolve(self.path, kind, name)))

    def project_includes(self):
        return [r for (_, _, _, r) in self.includes if r]

    def write(self):
        text = self.newline.join(self.lines)
        if self.has_final_newline:
            text += self.newline
        with open(os.path.join(REPO_ROOT, self.path), 'wb') as f:
            f.write(text.encode('utf-8'))

    def remove_line(self, index):
        # Also drop one adjacent blank line if the removed line stood alone
        # between blank lines, so no excess vertical gap is left behind.
        before_blank = index > 0 and not self.lines[index - 1].strip()
        after_blank = index + 1 < len(self.lines) and not self.lines[index + 1].strip()
        del self.lines[index]
        if before_blank and after_blank:
            del self.lines[index - 1]

    def insert_root_include(self):
        for i, line in enumerate(self.lines):
            if GUARD_DEFINE_RE.match(line):
                self.lines[i + 1:i + 1] = ['', ROOT_INCLUDE_LINE]
                return True
        return False


def resolve(including_path, kind, name):
    candidates = []
    if kind == '"':
        candidates.append(os.path.join(os.path.dirname(including_path), name))
    candidates.extend(os.path.join(root, name) for root in SOURCE_ROOTS)
    for candidate in candidates:
        candidate = os.path.normpath(candidate).replace(os.sep, '/')
        if os.path.isfile(os.path.join(REPO_ROOT, candidate)):
            return candidate
    return None


def collect_files():
    paths = []
    for root in SOURCE_ROOTS:
        for directory, _, names in os.walk(os.path.join(REPO_ROOT, root)):
            for name in names:
                if name.endswith(('.h', '.cpp')):
                    full = os.path.join(directory, name)
                    paths.append(os.path.relpath(full, REPO_ROOT).replace(os.sep, '/'))
    return sorted(paths)


def reaching_root(files):
    """Returns the set of files that include the root header, at least transitively."""
    result = {ROOT_HEADER}
    changed = True
    while changed:
        changed = False
        for path, f in files.items():
            if path not in result and any(r in result for r in f.project_includes()):
                result.add(path)
                changed = True
    return result


def check(files, fix):
    root_std = {name for (_, kind, name, r) in files[ROOT_HEADER].includes
                if kind == '<' and not r and '.' not in name}
    violations = []
    modified = set()

    # Rules 1 and 3: redundant includes. Collected first, then removed bottom-up
    # so that line indices stay valid.
    reached = reaching_root(files)
    for path, f in files.items():
        if path == ROOT_HEADER:
            continue
        redundant = []
        for (i, kind, name, r) in f.includes:
            if kind == '<' and not r and name in root_std:
                violations.append(f'{path}:{i + 1}: <{name}> is already provided by root.h')
                redundant.append(i)
            elif r == ROOT_HEADER and any(p != ROOT_HEADER and p in reached for p in f.project_includes()):
                violations.append(f'{path}:{i + 1}: root.h is already included via another project header')
                redundant.append(i)
        if fix and redundant:
            for i in sorted(redundant, reverse=True):
                f.remove_line(i)
            f.parse()
            modified.add(path)

    # Rule 2: every file reaches the root header. Leaves (files without project
    # includes) are fixed first, since that may already fix their includers.
    while True:
        reached = reaching_root(files)
        missing = [p for p in files if p not in reached]
        if not missing:
            break
        if not fix:
            violations.extend(f'{p}:1: root.h is not included, not even transitively' for p in missing)
            break
        leaves = [p for p in missing if not files[p].project_includes()] or missing
        progress = False
        for path in leaves:
            if files[path].insert_root_include():
                files[path].parse()
                modified.add(path)
                progress = True
            else:
                violations.append(f'{path}:1: root.h is not included (no include guard to insert it after)')
        if not progress:
            break

    for path in sorted(modified):
        files[path].write()
        if fix:
            print(f'fixed: {path}')

    return violations


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--fix', action='store_true', help='correct violations in place')
    args = parser.parse_args()

    files = {path: SourceFile(path) for path in collect_files()}
    violations = check(files, args.fix)

    if args.fix:
        # Re-check from scratch to report only what could not be fixed.
        files = {path: SourceFile(path) for path in collect_files()}
        violations = check(files, False)

    for v in violations:
        print(v)
    print(f'{len(violations)} violation(s) in {len(files)} files.')
    return 1 if violations else 0


if __name__ == '__main__':
    sys.exit(main())
