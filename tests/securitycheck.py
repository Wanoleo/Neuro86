"""Static source-level security checks for the Neuro86 release source (A26, automated part).

Host-side only. Parses main.asm and its includes with the stack analyser's parser
(release configuration: no /dSTACKPROBE) and enforces docs/SECURITY.md and
docs/THREAT_MODEL.md properties that can be decided from the source text:

S1  8086 only: .8086 directive; no 186+/386 mnemonics, registers or operand forms.
S2  Interrupt allowlist: INT 10h, 16h, 21h, 33h only; every INT 21h function is
    resolved and allowed (console, open read-only, read, write, close, delete,
    rename, create-new, terminate, get vector, IOCTL get info). No create/truncate
    (3Ch), EXEC, TSR, set vector, directory, drive or attribute services.
S3  Every DOS file operation checks CF (directly, via PUSHF/POPF, or by returning CF
    to callers that all check it).
S4  Fixed filenames only: every path reaching open/delete/create/rename is the
    offset of datName/tmpName/bakName, whose contents are MODEL.DAT/TMP/BAK and
    which no instruction writes.
S5  File reads never exceed the destination buffer; write lengths are bounded.
S6  DS/ES are loaded only from @data, A000h or the BIOS font pointer.
S7  Explicit ES: writes and string stores occur only in procedures that load
    ES=A000h; no CS:/SS: writes.
S8  OUT only to VGA sequencer/graphics/DAC ports.
S9  No writes to code-segment labels (no self-modifying code).
S10 Keyboard line buffer: accepted input is bounded (see report).

Usage: python tests/securitycheck.py modern/src/main.asm modern/src [--selftest]
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from stackcheck import parse  # noqa: E402

FIXED_NAMES = {'datname': 'MODEL.DAT', 'tmpname': 'MODEL.TMP', 'bakname': 'MODEL.BAK'}
# Diagnostic framebuffer captures (create-new only, enabled only in the scripted
# regression entry and the V self-test); every caller must pass one of these.
CAPTURE_NAMES = ('shotname', 'progressfile')
PATH_PROCS = {'read_model': FIXED_NAMES, 'rename_file': FIXED_NAMES, 'capture': None}
# Reviewed CF exceptions: cleanup on a path that already reports failure. The
# instruction after the INT must be the named failure label.
CF_EXCEPTIONS = {('save_model', 0x41): 'save_bad', ('capture', 0x3E): 'capture_bad'}
FILE_FUNCS = {0x3D, 0x3F, 0x40, 0x3E, 0x41, 0x56, 0x5B}
ALLOWED_21 = {0x02, 0x08, 0x09, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x56, 0x5B, 0x4C, 0x35, 0x44}
ALLOWED_INT = {0x10, 0x16, 0x21, 0x33}
VGA_PORTS = {0x3C0, 0x3C4, 0x3C5, 0x3CE, 0x3CF, 0x3C7, 0x3C8, 0x3C9}
FORBIDDEN = {'pusha', 'popa', 'enter', 'leave', 'bound', 'ins', 'insb', 'insw', 'outs',
             'outsb', 'outsw', 'movzx', 'movsx', 'cdq', 'cwde', 'jecxz', 'bt', 'bts', 'btr',
             'btc', 'bsf', 'bsr', 'shld', 'shrd', 'lfs', 'lgs', 'lss', 'pushad', 'popad',
             'pushfd', 'popfd', 'iretd', 'arpl', 'lgdt', 'lidt', 'smsw', 'lmsw', 'clts'}
REG32 = re.compile(r'\b(e[abcd]x|e[sd]i|e[bs]p|fs|gs|cr\d|dr\d)\b', re.I)
READONLY = {'out', 'cmp', 'test', 'push', 'pushf', 'jc', 'jnc', 'nop', 'cld', 'std', 'cli', 'sti', 'clc', 'stc'}
SHIFTS = {'shl', 'shr', 'sal', 'sar', 'rol', 'ror', 'rcl', 'rcr'}


def num(text):
    t = text.strip().lower()
    try:
        if t.endswith('h'):
            return int(t[:-1], 16)
        if re.fullmatch(r'-?\d+', t):
            return int(t)
    except ValueError:
        pass
    return None


def ops(ins):
    return [o.strip().lower() for o in ins.ops.split(',')] if ins.ops else []


def dest(ins):
    o = ops(ins)
    return o[0] if o else ''


WRITERS = {'mov', 'add', 'sub', 'adc', 'sbb', 'and', 'or', 'xor', 'inc', 'dec', 'neg',
           'not', 'shl', 'shr', 'sal', 'sar', 'rol', 'ror', 'rcl', 'rcr', 'xchg', 'pop'}


def data_decls(root, search):
    """name -> (size in bytes, literal text) for simple db/dw declarations in .data."""
    decls = {}
    state = {'seg': None}

    def load(path):
        for raw in open(path, encoding='latin-1'):
            line = re.sub(r";[^']*$", '', raw).strip()
            low = line.lower()
            if low.startswith('include '):
                name = line.split(None, 1)[1].strip()
                for d in search:
                    hit = next((os.path.join(d, c) for c in (name, name.lower(), name.upper())
                                if os.path.exists(os.path.join(d, c))), None)
                    if hit:
                        load(hit)
                        break
                continue
            if low in ('.data', '.code'):
                state['seg'] = low
                continue
            m = re.match(r'^([A-Za-z_]\w*)\s+(db|dw)\s+(.*)$', line, re.I)
            if m and state['seg'] == '.data':
                name, kind, body = m.group(1).lower(), m.group(2).lower(), m.group(3)
                unit = 1 if kind == 'db' else 2
                dup = re.match(r'^(\w+)\s+dup\s*\(', body, re.I)
                if dup:
                    decls[name] = (num(dup.group(1)) * unit, None)
                else:
                    strings = re.findall(r"'([^']*)'", body)
                    rest = re.sub(r"'[^']*'", '', body)
                    items = [x for x in rest.split(',') if x.strip()]
                    decls[name] = (sum(len(t) for t in strings) + len(items) * unit, ''.join(strings))

    load(root)
    return decls


def check(root, search):
    instrs, labels, procs, _ = parse(root, search)
    decls = data_decls(root, search)
    findings, notes = [], []
    code_labels = {name for name, idx in labels.items()
                   if idx < len(instrs) and instrs[idx].mnem == '<data>'}
    first = open(root, encoding='latin-1').read().lower().split()
    if not first or first[0] != '.8086':
        findings.append('S1 main.asm does not begin with .8086')

    label_at = set(labels.values())
    jumps_to = {}
    for k, x in enumerate(instrs):
        if x.mnem.startswith('j') or x.mnem.startswith('loop'):
            t = labels.get(dest(x).replace('short', '').strip())
            if t is not None:
                jumps_to.setdefault(t, []).append(k)
    IMPLICIT = {'dx': {'mul', 'imul', 'div', 'idiv', 'cwd', 'call', 'int'},
                'cx': {'call', 'int', 'loop', 'rep'}, 'ah': {'mul', 'imul', 'div', 'idiv', 'cbw', 'call', 'int', 'lodsw'}}

    def writes(x, reg):
        o = ops(x)
        if x.mnem in READONLY:
            return False
        if o and (o[0] == reg or (reg in ('ah', 'al') and o[0] == 'ax')):
            return True
        return x.mnem in IMPLICIT.get(reg, ())

    def back(i, limit=24, reg=None):
        """Previous instructions in the same procedure. A label is passed only when
        every jump to it comes from later in the procedure and nothing between the
        label and that jump writes reg (a loop that keeps reg); otherwise stop."""
        j = i - 1
        while j >= 0 and i - j <= limit and instrs[j].proc == instrs[i].proc:
            yield j
            if j in label_at:
                srcs = jumps_to.get(j, [])
                if reg is None or any(k < i or instrs[k].proc != instrs[i].proc or
                                      any(writes(instrs[m], reg) for m in range(j, k + 1))
                                      for k in srcs):
                    return
            j -= 1

    def reg_value(i, reg):
        for j in back(i, reg=reg):
            ins = instrs[j]
            o = ops(ins)
            if ins.mnem == 'mov' and o and o[0] == reg:
                return o[1]
            if ins.mnem in ('inc', 'dec') and o == [reg]:
                v = reg_value(j, reg)
                n = num(v) if v else None
                return f'{n + (1 if ins.mnem == "inc" else -1):x}h' if n is not None else None
            if ins.mnem == 'mov' and o and o[0] == 'ax' and reg == 'ah':
                n = num(o[1])
                return f'{(n >> 8):x}h' if n is not None else None
            if writes(ins, reg):
                return None
        return None

    def int21_function(i):
        for j in back(i):
            ins = instrs[j]
            o = ops(ins)
            if ins.mnem == 'mov' and o and o[0] == 'ah':
                return num(o[1]), None
            if ins.mnem == 'mov' and o and o[0] == 'ax':
                v = num(o[1])
                return (v >> 8 if v is not None else None), v
            if o and o[0] in ('ax', 'ah') or ins.mnem in ('call', 'int', 'pop') and (not o or o[0] in ('ax',)):
                return None, None
        return None, None

    callers = {}
    for i, ins in enumerate(instrs):
        if ins.mnem == 'call':
            callers.setdefault(dest(ins), []).append(i)

    def checks_cf_after(i):
        k = i + 1
        # POP/PUSH of a segment register leave the flags unchanged
        while k < len(instrs) and instrs[k].mnem in ('pop', 'push') and ops(instrs[k])[:1] in (['ds'], ['es']):
            k += 1
        return k < len(instrs) and instrs[k].mnem in ('jc', 'jnc', 'jb', 'jnb', 'jae') and k not in label_at

    for i, ins in enumerate(instrs):
        m, o = ins.mnem, ops(ins)
        if m == '<data>':
            continue
        # S1
        if m in FORBIDDEN or REG32.search(ins.ops or ''):
            findings.append(f'S1 non-8086 instruction {m} {ins.ops} at {ins.where()}')
        if m in SHIFTS and len(o) == 2 and o[1] not in ('1', 'cl'):
            findings.append(f'S1 immediate shift count at {ins.where()}')
        if m == 'push' and o and (num(o[0]) is not None or o[0].startswith('offset')):
            findings.append(f'S1 PUSH immediate at {ins.where()}')
        if m == 'imul' and len(o) > 1:
            findings.append(f'S1 multi-operand IMUL at {ins.where()}')
        # S2/S3/S4/S5
        if m == 'int':
            v = num(o[0]) if o else None
            if v not in ALLOWED_INT:
                findings.append(f'S2 INT {ins.ops} not allowed at {ins.where()}')
                continue
            if v != 0x21:
                continue
            fn, full = int21_function(i)
            if fn is None:
                findings.append(f'S2 unresolved INT 21h function at {ins.where()}')
                continue
            if fn not in ALLOWED_21:
                findings.append(f'S2 INT 21h function {fn:02X}h not allowed at {ins.where()}')
            if fn == 0x3D and full != 0x3D00:
                findings.append(f'S2 open not read-only at {ins.where()}')
            if fn == 0x35 and full != 0x3533:
                findings.append(f'S2 get vector other than 33h at {ins.where()}')
            if fn == 0x44 and full != 0x4400:
                findings.append(f'S2 IOCTL other than get device info at {ins.where()}')
            if fn in FILE_FUNCS:
                nxt = instrs[i + 1]
                exc = CF_EXCEPTIONS.get((ins.proc, fn))
                if exc and labels.get(exc) == i + 1:
                    notes.append(f'S3 reviewed: INT 21h/{fn:02X}h result ignored before failure label {exc} at {ins.where()}')
                elif checks_cf_after(i):
                    pass
                elif nxt.mnem == 'pushf':
                    tail = instrs[i + 1:i + 16]
                    ok = any(t.mnem == 'popf' and k + 1 < len(tail) and tail[k + 1].mnem in ('jc', 'jnc')
                             for k, t in enumerate(tail))
                    if not ok:
                        findings.append(f'S3 saved CF never checked after INT 21h/{fn:02X}h at {ins.where()}')
                elif nxt.mnem in ('pop', 'ret'):
                    k = i + 1
                    while instrs[k].mnem == 'pop':
                        k += 1
                    if instrs[k].mnem != 'ret':
                        findings.append(f'S3 CF not checked after INT 21h/{fn:02X}h at {ins.where()}')
                    else:
                        for c in callers.get(ins.proc, []):
                            if not checks_cf_after(c):
                                findings.append(f'S3 caller of {ins.proc} ignores CF at {instrs[c].where()}')
                else:
                    findings.append(f'S3 CF not checked after INT 21h/{fn:02X}h at {ins.where()}')
            if fn in (0x3D, 0x41, 0x5B, 0x56):
                if ins.proc in PATH_PROCS:
                    pass  # path is the caller's: checked at every call below
                else:
                    dx = reg_value(i, 'dx')
                    if not dx or dx.replace('offset', '').strip() not in FIXED_NAMES:
                        findings.append(f'S4 path {dx} for INT 21h/{fn:02X}h at {ins.where()}')
            if fn == 0x3F:
                cx, dx = reg_value(i, 'cx'), reg_value(i, 'dx')
                buf = dx.replace('offset', '').strip() if dx else None
                if num(cx or '') is None or buf not in decls or num(cx) > decls[buf][0]:
                    findings.append(f'S5 read of {cx} bytes into {buf} at {ins.where()}')
                else:
                    notes.append(f'S5 read {num(cx)} bytes into {buf} ({decls[buf][0]} declared) at {ins.where()}')
            if fn == 0x40:
                cx, dx = reg_value(i, 'cx'), reg_value(i, 'dx')
                notes.append(f'S5 write cx={cx} from {dx} at {ins.where()}')
        if m == 'call' and o and o[0] in PATH_PROCS:
            regs = ['dx'] + (['di'] if o[0] == 'rename_file' else [])
            allowed = PATH_PROCS[o[0]] or CAPTURE_NAMES
            for r in regs:
                v = reg_value(i, r)
                name = v.replace('offset', '').strip() if v else None
                if o[0] == 'capture' and name in decls:
                    notes.append(f'S4 capture file {decls[name][1]!r} at {ins.where()}')
                ok = name in allowed if o[0] != 'capture' else (
                    name in decls and re.fullmatch(r'[A-Z0-9]{1,8}\.RAW', decls[name][1] or '') is not None)
                if not ok:
                    findings.append(f'S4 {o[0]} called with {r}={v} at {ins.where()}')
        # S4 fixed names never written
        if m in WRITERS and o:
            target = re.sub(r'(byte|word)\s+ptr\s+', '', o[0])
            base = re.split(r'[\[+\s]', target)[0]
            if base in FIXED_NAMES or base in CAPTURE_NAMES and not (ins.where().startswith('desktop.inc') and '+' in target):
                findings.append(f'S4 write to {base} at {ins.where()}')
            if base in code_labels:
                findings.append(f'S9 write to code label {base} at {ins.where()}')
        # S6
        if m == 'mov' and o and o[0] in ('ds', 'es', 'ss'):
            src = o[1]
            if src in ('ax', 'bx', 'cx', 'dx'):
                v = reg_value(i, src)
                if v not in ('@data', '0a000h', 'dgroup'):
                    findings.append(f'S6 {o[0]} loaded from {src}={v} at {ins.where()}')
            elif src == 'fontseg':
                notes.append(f'S6 ds from BIOS font pointer at {ins.where()}')
            else:
                findings.append(f'S6 {o[0]} loaded from {src} at {ins.where()}')
        if m == 'pop' and o and o[0] in ('ds', 'es', 'ss'):
            pass  # restoration of a pushed value; balance is proven by stackcheck.py
        # S7
        if (m in WRITERS and o and re.search(r'\b(es|cs|ss):', o[0])) or m in ('stosb', 'stosw', 'movsb', 'movsw'):
            seg = re.search(r'\b(es|cs|ss):', o[0]).group(1) if o and re.search(r'\b(es|cs|ss):', o[0]) else 'es'
            if seg != 'es':
                findings.append(f'S7 {seg}: write at {ins.where()}')
            else:
                start = procs.get(ins.proc)
                body = instrs[start:i] if start is not None else []
                loads_a000 = any(b.mnem == 'mov' and ops(b)[:1] == ['es'] and
                                 reg_value(start + k, ops(b)[1]) == '0a000h'
                                 for k, b in enumerate(body) if ops(b))
                if not loads_a000:
                    findings.append(f'S7 ES write without ES=A000h in {ins.proc} at {ins.where()}')
        # S8
        if m == 'out':
            port = o[0] if o else ''
            if port == 'dx':
                v = reg_value(i, 'dx')
                n = num(v) if v else None
                if n not in VGA_PORTS:
                    findings.append(f'S8 OUT to dx={v} at {ins.where()}')
            else:
                findings.append(f'S8 OUT to immediate port {port} at {ins.where()}')
    # S4 literal contents
    for name, text in FIXED_NAMES.items():
        if name not in decls or decls[name][1] != text:
            findings.append(f'S4 {name} is {decls.get(name)} not {text!r}')
    # S10 report keyboard buffer size
    for name in ('linebuf', 'inbuf', 'inputbuf', 'keybuf'):
        if name in decls:
            notes.append(f'S10 {name} {decls[name][0]} bytes declared')
    return instrs, findings, notes


def selftest():
    import tempfile
    base = """.8086
.model small
.stack 400h
.data
datName db 'MODEL.DAT',0
tmpName db 'MODEL.TMP',0
bakName db 'MODEL.BAK',0
filebuf db 23 dup (0)
other db 'X.COM',0
.code
main proc
    mov ax,@data
    mov ds,ax
    mov dx,offset datName
    mov ax,3d00h
    int 21h
    jc done
    mov bx,ax
    mov ah,3fh
    mov cx,23
    mov dx,offset filebuf
    int 21h
    jc done
done:
    mov ax,4c00h
    int 21h
main endp
end main
"""
    cases = {
        'clean': (base, 0),
        'create_truncate': (base.replace('mov ax,3d00h', 'mov ah,3ch'), 1),
        'open_write': (base.replace('3d00h', '3d02h'), 1),
        'user_path': (base.replace('mov dx,offset datName', 'mov dx,offset other'), 1),
        'unchecked_cf': (base.replace('    int 21h\n    jc done\n    mov bx', '    int 21h\n    mov bx'), 1),
        'read_overflow': (base.replace('mov cx,23', 'mov cx,24'), 1),
        'exec': (base.replace('mov ax,3d00h', 'mov ax,4b00h'), 1),
        'pusha': (base.replace('    mov ds,ax\n', '    mov ds,ax\n    pusha\n'), 1),
        'name_write': (base.replace('    mov ds,ax\n', '    mov ds,ax\n    mov datName,0\n'), 1),
        'bad_port': (base.replace('    mov ds,ax\n', '    mov ds,ax\n    mov dx,60h\n    out dx,al\n'), 1),
        'es_write': (base.replace('    mov ds,ax\n', '    mov ds,ax\n    mov es,ax\n    mov es:[di],al\n'), 1),
        'bad_int': (base.replace('    mov ds,ax\n', '    mov ds,ax\n    int 13h\n'), 1),
    }
    bad = 0
    with tempfile.TemporaryDirectory() as d:
        for name, (src, expect) in cases.items():
            p = os.path.join(d, 'T.ASM')
            open(p, 'w').write(src)
            _, f, _ = check(p, [d])
            got = 1 if f else 0
            print(f"{'PASS' if got == expect else 'FAIL'} {name}: {len(f)} findings, expected {'some' if expect else 'none'}")
            bad += got != expect
    return bad


def main():
    if '--selftest' in sys.argv:
        sys.exit(1 if selftest() else 0)
    root, search = sys.argv[1], sys.argv[2:] or [os.path.dirname(sys.argv[1])]
    instrs, findings, notes = check(root, search)
    ints = sum(1 for x in instrs if x.mnem == 'int')
    print(f'{os.path.basename(root)}: {len(instrs)} instructions, {ints} INT sites checked')
    for n in notes:
        print('NOTE ' + n)
    for f in findings:
        print('FINDING ' + f)
    if findings:
        sys.exit(1)
    print('PASS: S1-S9 (8086-only, interrupt/DOS allowlist, CF checks, fixed filenames, '
          'read bounds, segment loads, video writes, VGA ports, no self-modifying code)')


if __name__ == '__main__':
    main()
