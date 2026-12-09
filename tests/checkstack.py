"""Compare DOSBox stack high-water marks with the static analysis.

usage: checkstack.py STAGE_DIR
STAGE_DIR must be a stagestack.ps1 stage that completed its guest batch.
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
SRC = os.path.join(ROOT, 'modern', 'src')
STACK = 1024
# Minimum number of DOS processes in the batch whose watermark must be present.
EXPECTED = {'NEURO86T': 1, 'NEURO86D': 20, 'NEURO86V': 1, 'NEURO86G': 1, 'NEURO86 ': 1,
            'NEURO86S': 1, 'NEURO86Q': 1, 'NEURO86Z': 1, 'NEURO86X': 1,
            'P12TEST ': 1, 'DG12TEST': 1, 'A12TEST ': 1, 'H12TEST ': 1, 'I12TEST ': 1,
            'F12TEST ': 1, 'Q12TEST ': 1, 'G12RES  ': 1, 'NAV12   ': 1, 'J12TEST ': 1,
            'EDIT12  ': 1, 'STORE12S': 1, 'STORE12L': 1, 'STORE12B': 1, 'DRAW12  ': 1,
            'GFXB12  ': 1, 'MOUSE12 ': 1, 'DASH12  ': 1, 'INTER12 ': 1, 'FONT12  ': 1}
# Consistency allowance for emulator BIOS/DOS handler frames and nested
# hardware interrupts above the deepest application INT site.  Exceeding it
# indicates stack use that the static model does not explain.
ALLOWANCE = 64


def static(source):
    extra = ['--isr', 'mhook'] if source.upper().endswith('MOUSE12.ASM') else []
    # Harnesses that include KEYFEED.INC replace INT 16h with kfhook, which
    # runs on the application stack below the INT frame.
    if 'include KEYFEED.INC' in open(source, encoding='latin1').read():
        extra += ['--isr', 'kfhook']
    out = subprocess.run([sys.executable, os.path.join(HERE, 'stackcheck.py'), source, SRC,
                          '--define', 'STACKPROBE'] + extra, capture_output=True, text=True)
    if out.returncode:
        raise SystemExit(f'static analysis failed for {source}\n{out.stdout}{out.stderr}')
    app = intb = None
    for line in out.stdout.splitlines():
        if 'proven application-controlled maximum' in line:
            app = int(line.split('maximum ')[1].split()[0])
        if 'INT including 6-byte CPU frame' in line:
            intb = int(line.split(':')[-1].split()[0])
        if line.startswith('test interrupt handler'):
            hook = int(line.split(':')[1].split()[0])
            # mhook: nested INT 16h inside the test INT 33h handler;
            # kfhook: INT 21h/10h frames of its frame capture.
            intb += hook + 6
    return app, intb


def main():
    stage = sys.argv[1]
    lines = open(os.path.join(stage, 'STACK.HW'), encoding='ascii').read().splitlines()
    seen, worst, rows, failures = {}, 0, [], []
    cache = {}
    for line in lines:
        if len(line) != 20:
            failures.append(f'malformed line {line!r}')
            continue
        tag, used, size = line[:8], int(line[9:14]), int(line[15:20])
        seen[tag] = seen.get(tag, 0) + 1
        source = os.path.join(SRC, 'main.asm') if tag.startswith('NEURO86') else \
            os.path.join(HERE, tag.strip().rstrip('SLB') + '.ASM' if tag.startswith('STORE12') else tag.strip() + '.ASM')
        if source not in cache:
            cache[source] = static(source)
        app, intb = cache[source]
        if size != STACK:
            failures.append(f'{tag}: probe size {size} != {STACK}')
        if used > intb + ALLOWANCE:
            failures.append(f'{tag}: observed {used} exceeds static INT bound {intb} + {ALLOWANCE}')
        worst = max(worst, used)
        rows.append((tag, used, app, intb, used - app))
    for tag, count in EXPECTED.items():
        if seen.get(tag, 0) < count:
            failures.append(f'missing watermark for {tag!r}: {seen.get(tag, 0)} < {count}')
    summary = {}
    for tag, used, app, intb, excess in rows:
        old = summary.get(tag)
        if not old or used > old[0]:
            summary[tag] = (used, app, intb, excess)
    print('process   observed  static-app  static-at-INT  observed-minus-app')
    for tag, (used, app, intb, excess) in summary.items():
        print(f'{tag:9} {used:8} {app:11} {intb:14} {excess:19}')
    print(f'{len(lines)} DOS processes; maximum observed {worst} of {STACK} bytes; '
          f'observed headroom {STACK - worst} bytes')
    max_excess = max(r[4] for r in rows)
    print(f'largest observed excess over proven application depth: {max_excess} bytes '
          '(interrupt/BIOS/DOS/emulator frames)')
    if failures:
        for failure in failures:
            print('FAIL: ' + failure)
        return 1
    print('PASS: every expected process reported a watermark within its static bound plus '
          f'{ALLOWANCE}-byte interrupt allowance')
    return 0


if __name__ == '__main__':
    sys.exit(main())
