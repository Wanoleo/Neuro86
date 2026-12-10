"""Consolidate the Mode 12h source into one TASM file (academic submission).

usage: consolidate.py SRC_DIR OUT_FILE

Starts at SRC_DIR/main.asm and replaces every `include NAME` line with the
contents of NAME (case-insensitive, recursively), wrapped in begin/end
comments naming the original file. Test-only `ifdef STACKPROBE` blocks
are omitted. No other line is changed, so the assembled program is
identical; the build must be checked by hash against the multi-file build.
Host-side tooling only: the output is plain 8086
assembly for TASM.
"""
import re
import sys
from pathlib import Path

src = Path(sys.argv[1])
out = Path(sys.argv[2])
files = {p.name.lower(): p for p in src.iterdir() if p.is_file()}
inc = re.compile(r'^\s*include\s+(\S+)\s*$', re.I)
seen = []


def expand(name, depth):
    path = files[name.lower()]
    if name.lower() in seen:
        raise SystemExit(f'{name} included twice')
    seen.append(name.lower())
    lines = path.read_text(encoding='ascii').splitlines()
    result = []
    skipping = False
    for line in lines:
        # Test-only stack watermark hooks (tests/stagestack.ps1 assembles
        # with /dSTACKPROBE). Never assembled in a release build.
        if re.match(r'^\s*ifdef\s+STACKPROBE\s*$', line, re.I):
            skipping = True
            result.append('; (test-only STACKPROBE hook omitted: not part of the release build)')
            continue
        if skipping:
            if re.match(r'^\s*endif\s*$', line, re.I):
                skipping = False
            elif re.match(r'^\s*(if|ifdef|ifndef|else)\b', line, re.I):
                raise SystemExit('nested conditional inside STACKPROBE block')
            continue
        m = inc.match(line)
        if m:
            child = m.group(1)
            result.append(f'; ==== begin {child.upper()} (included from {path.name.upper()}) ====')
            result.extend(expand(child, depth + 1))
            result.append(f'; ==== end {child.upper()} ====')
        else:
            result.append(line)
    return result


body = expand('main.asm', 0)
header = [
    '; NEURO86.ASM - Neuro86 candidate 05, consolidated single-file source.',
    '; Intel 8086 assembly for TASM 4.1 / TLINK 7.1 (DOS, VGA Mode 12h).',
    '; Generated from modern/src by tests/consolidate.py: each original file',
    '; is marked by "==== begin/end" comments; no instruction was changed.',
    ';   TASM /la NEURO86.ASM',
    ';   TLINK /m NEURO86.OBJ,NEURO86.EXE,NEURO86.MAP',
    ';   NEURO86 Y',
    '',
]
out.write_bytes(('\r\n'.join(header + body) + '\r\n').encode('ascii'))
unused = sorted(set(files) - set(seen))
print(f'{out}: {len(header) + len(body)} lines from {len(seen)} files')
if unused:
    print('not included:', ', '.join(unused))
