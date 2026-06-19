#!/usr/bin/env python3
from pathlib import Path
root = Path(__file__).resolve().parents[1]
include = {'.c', '.h'}
excluded_parts = {'fuzz', 'tests', 'test', 'docs', 'vendor', 'vendored', 'build'}
count = 0
files = []
for path in sorted(root.rglob('*')):
    if not path.is_file() or path.suffix not in include:
        continue
    rel = path.relative_to(root)
    if any(part in excluded_parts for part in rel.parts):
        continue
    n = 0
    for line in path.read_text(errors='ignore').splitlines():
        if line.strip():
            n += 1
    count += n
    files.append((str(rel), n))
print(count)
for rel, n in files:
    print(f'{n:5d} {rel}')
