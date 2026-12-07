"""Static worst-case stack analysis for the Neuro86 TASM sources.

Host-side verification only.  Parses a root .ASM file and its includes,
builds the instruction-level control-flow graph of the code segment and
explores every path from every CALL target with an exact SP offset:

* PUSH/PUSHF add 2, POP/POPF subtract 2;
* CALL adds 2 (return address) plus the callee's proven maximum depth;
* RET requires the path offset to be zero (balanced procedure);
* JMP follows the target label with the same offset, so cross-procedure
  tail jumps are analysed as part of the caller's frame;
* conditional jumps, LOOP and JCXZ follow both successors;
* INT sites are recorded separately: the CPU pushes FLAGS/CS/IP (6 bytes)
  onto the application stack, the handler's own use is outside the
  application's control and is reported separately.

Any construct that would make the bound unsound fails the analysis:
indirect CALL/JMP, writes to SP, recursion, an unbalanced RET, an
instruction reached with two different SP offsets, popping below the
procedure frame, or falling off the end of the code.
"""
import json
import os
import re
import sys

COND = {'ja', 'jae', 'jb', 'jbe', 'jc', 'jcxz', 'je', 'jg', 'jge', 'jl', 'jle',
        'jna', 'jnae', 'jnb', 'jnbe', 'jnc', 'jne', 'jng', 'jnge', 'jnl', 'jnle',
        'jno', 'jnp', 'jns', 'jnz', 'jo', 'jp', 'jpe', 'jpo', 'js', 'jz',
        'loop', 'loope', 'loopne', 'loopnz', 'loopz'}
DATA = {'db', 'dw', 'dd', 'dq', 'dt'}
DIRECTIVES = {'.8086', 'jumps', '.model', '.stack', '.data', '.code', 'end',
              'assume', 'even', 'align'}
LABEL = re.compile(r'^([A-Za-z_@?$][\w@?$]*)\s*:(.*)$')
PROC = re.compile(r'^([A-Za-z_@?$][\w@?$]*)\s+proc\b', re.I)
ENDP = re.compile(r'^([A-Za-z_@?$][\w@?$]*)\s+endp\b', re.I)
SP_WRITE = re.compile(r'^(mov|add|sub|xchg|lea|and|or|xor|inc|dec|adc|sbb|pop|lss)\s+sp\b', re.I)


class Instr:
    def __init__(self, file, line, mnem, ops, proc):
        self.file, self.line, self.mnem, self.ops, self.proc = file, line, mnem, ops, proc

    def where(self):
        return f'{self.file}:{self.line}'


def strip_comment(text):
    out, quote = [], None
    for ch in text:
        if quote:
            out.append(ch)
            if ch == quote:
                quote = None
        elif ch in '\'"':
            quote = ch
            out.append(ch)
        elif ch == ';':
            break
        else:
            out.append(ch)
    return ''.join(out).strip()


def parse(root, search, defines=()):
    instrs, labels, procs = [], {}, {}
    state = {'seg': None, 'proc': None, 'stack': None}
    conditions = []

    def load(path):
        base = os.path.basename(path)
        with open(path, encoding='latin-1') as handle:
            for number, raw in enumerate(handle, 1):
                text = strip_comment(raw)
                if not text:
                    continue
                low = text.lower()
                words = low.split()
                if words[0] in ('ifdef', 'ifndef'):
                    defined = words[1] in {d.lower() for d in defines}
                    conditions.append(defined if words[0] == 'ifdef' else not defined)
                    continue
                if words[0] == 'else':
                    conditions[-1] = not conditions[-1]
                    continue
                if words[0] == 'endif':
                    conditions.pop()
                    continue
                if not all(conditions):
                    continue
                if words[0] in ('if', 'ife', 'ifb', 'ifnb', 'ifidn', 'ifdif', 'elseif', 'macro', 'rept', 'irp'):
                    raise SystemExit(f'unsupported directive {words[0]} at {base}:{number}')
                if low.startswith('include '):
                    name = text.split(None, 1)[1].strip()
                    found = None
                    for directory in search:
                        candidate = os.path.join(directory, name)
                        for alt in (candidate, os.path.join(directory, name.lower()),
                                    os.path.join(directory, name.upper())):
                            if os.path.exists(alt):
                                found = alt
                                break
                        if found:
                            break
                    if not found:
                        raise SystemExit(f'missing include {name} from {base}:{number}')
                    load(found)
                    continue
                if low.startswith('.stack'):
                    state['stack'] = int(low.split()[1].rstrip('h'), 16) if low.split()[1].endswith('h') else int(low.split()[1])
                    continue
                if low == '.data':
                    state['seg'] = 'data'
                    continue
                if low == '.code':
                    state['seg'] = 'code'
                    continue
                if state['seg'] != 'code':
                    continue
                match = PROC.match(text)
                if match:
                    name = match.group(1).lower()
                    state['proc'] = name
                    procs[name] = len(instrs)
                    labels[name] = len(instrs)
                    continue
                match = ENDP.match(text)
                if match:
                    state['proc'] = None
                    continue
                while True:
                    match = LABEL.match(text)
                    if not match:
                        break
                    labels[match.group(1).lower()] = len(instrs)
                    text = match.group(2).strip()
                if not text:
                    continue
                parts = text.split(None, 1)
                mnem = parts[0].lower()
                ops = parts[1].strip() if len(parts) > 1 else ''
                if mnem in DIRECTIVES or mnem.startswith('.'):
                    if mnem == 'end':
                        state['seg'] = None
                    continue
                if mnem in ('rep', 'repe', 'repz', 'repne', 'repnz', 'lock') and ops:
                    sub = ops.split(None, 1)
                    mnem = sub[0].lower()
                    ops = sub[1] if len(sub) > 1 else ''
                if len(parts) > 1 and parts[1].split(None, 1)[0].lower() in DATA:
                    # "name db ..." inside code: data, never executed by design.
                    labels[mnem] = len(instrs)
                    instrs.append(Instr(base, number, '<data>', ops, state['proc']))
                    continue
                if mnem in DATA:
                    instrs.append(Instr(base, number, '<data>', ops, state['proc']))
                    continue
                instrs.append(Instr(base, number, mnem, ops, state['proc']))

    load(root)
    return instrs, labels, procs, state['stack']


def target_of(ops):
    words = ops.replace(',', ' ').split()
    words = [w for w in words if w.lower() not in ('short', 'near', 'ptr', 'far')]
    if len(words) != 1:
        return None
    return words[0].lower()


# Counted digit-emission loops: each iteration executes exactly one PUSH DX
# and one INC CX starting from CX=0, and the output loop executes POP DX and
# LOOP the same CX times, so the procedure is balanced.  The iteration bound
# is the number of decimal digits of the largest magnitude:
#   number   : |signed 16-bit| <= 32768          -> 5 digits
#   wide_num : |signed 32-bit| <= 2147483648     -> 10 digits
# The summary is only accepted if the procedure text matches the reviewed
# fingerprint below; any edit invalidates it and fails the analysis.
COUNTED = {
    'number': {'loop_pushes': 5, 'prefix_push': 0,
               'fingerprint': ['test ax,8000h', 'jz magnitude', "mov dl,'-'", 'call putc', 'neg ax',
                               'mov bx,10', 'xor cx,cx', 'xor dx,dx', 'div bx', 'push dx', 'inc cx',
                               'or ax,ax', 'jnz digits_loop', 'pop dx', "add dl,'0'", 'call putc',
                               'loop write_digits', "mov dl,' '", 'call putc', 'ret']},
    'wide_num': {'loop_pushes': 10, 'prefix_push': 2,
                 'fingerprint': ['test dx,8000h', 'jz wide_mag', 'push dx', "mov dl,'-'", 'call putc',
                                 'pop dx', 'neg ax', 'adc dx,0', 'neg dx', 'xor cx,cx', 'mov bx,10',
                                 'mov si,ax', 'mov ax,dx', 'xor dx,dx', 'div bx', 'mov di,ax',
                                 'mov ax,si', 'div bx', 'push dx', 'inc cx', 'mov dx,di', 'mov si,ax',
                                 'or si,dx', 'jnz wide_div', 'pop dx', "add dl,'0'", 'call putc',
                                 'loop wide_out', "mov dl,' '", 'call putc', 'ret']},
}


def is_exit(instrs, index):
    """INT 21h immediately preceded by MOV AX,4Cxxh or MOV AH,4Ch terminates."""
    if index == 0:
        return False
    prev = instrs[index - 1]
    ops = prev.ops.replace(' ', '').lower()
    return prev.mnem == 'mov' and (re.fullmatch(r'ax,4c[0-9a-f]{2}h', ops) or ops == 'ah,4ch')


class Analysis:
    def __init__(self, instrs, labels, isrs=()):
        self.instrs, self.labels = instrs, labels
        self.isrs = set(isrs)
        self.errors, self.depth, self.busy = [], {}, set()
        self.int_sites, self.edges, self.ret_count = {}, {}, {}

    def fail(self, instr, message):
        self.errors.append(f'{instr.where()} [{instr.proc}] {message}')

    def max_depth(self, name):
        if name in self.depth:
            return self.depth[name]
        if name in self.busy:
            self.errors.append(f'recursion through {name}')
            return 10 ** 6
        if name not in self.labels:
            self.errors.append(f'unknown call target {name}')
            return 10 ** 6
        if name in COUNTED:
            spec = COUNTED[name]
            start = self.labels[name]
            body = []
            for instr in self.instrs[start:]:
                body.append(f"{instr.mnem} {instr.ops}".strip().lower().replace(', ', ','))
                if instr.mnem == 'ret':
                    break
            if body != spec['fingerprint']:
                self.errors.append(f'{name}: reviewed counted-loop summary no longer matches source')
            inner = self.max_depth('putc')
            best = max(spec['prefix_push'] + 2 + inner, spec['loop_pushes'] * 2 + 2 + inner)
            self.depth[name], self.edges[name], self.ret_count[name] = best, ['putc'], 1
            return best
        self.busy.add(name)
        start = self.labels[name]
        seen = {}
        work = [(start, 0)]
        best, path_max_int, callees, rets = 0, 0, set(), 0
        while work:
            index, offset = work.pop()
            while True:
                if index >= len(self.instrs):
                    self.errors.append(f'{name}: path falls off end of code')
                    break
                instr = self.instrs[index]
                if index in seen:
                    if seen[index] != offset:
                        self.fail(instr, f'reached with SP offsets {seen[index]} and {offset} from {name}')
                    break
                seen[index] = offset
                best = max(best, offset)
                m, ops = instr.mnem, instr.ops
                if m == '<data>':
                    self.fail(instr, f'execution reaches data from {name}')
                    break
                if SP_WRITE.match(f'{m} {ops}'):
                    self.fail(instr, 'writes SP')
                    break
                if m in ('push', 'pushf'):
                    offset += 2
                    best = max(best, offset)
                elif m in ('pop', 'popf'):
                    offset -= 2
                    if offset < 0:
                        self.fail(instr, f'pops below frame of {name}')
                        break
                elif m == 'call':
                    target = target_of(ops)
                    if target is None or target in ('ax', 'bx', 'cx', 'dx', 'si', 'di', 'bp') or '[' in ops:
                        self.fail(instr, f'indirect call {ops}')
                        break
                    callees.add(target)
                    inner = self.max_depth(target)
                    best = max(best, offset + 2 + inner)
                elif m == 'int':
                    path_max_int = max(path_max_int, offset + 6)
                    key = ops.lower()
                    self.int_sites.setdefault(key, []).append((instr.where(), name, offset))
                    if key == '21h' and is_exit(self.instrs, index):
                        break
                elif m in ('ret', 'retn'):
                    rets += 1
                    if offset != 0:
                        self.fail(instr, f'RET with unbalanced offset {offset} in {name}')
                    if ops:
                        self.fail(instr, 'RET n not modelled')
                    break
                elif m == 'iret' and name in self.isrs:
                    rets += 1
                    if offset != 0:
                        self.fail(instr, f'IRET with unbalanced offset {offset} in {name}')
                    break
                elif m in ('retf', 'iret'):
                    self.fail(instr, f'{m} not expected')
                    break
                elif m == 'jmp':
                    target = target_of(ops)
                    if target is None or target not in self.labels:
                        self.fail(instr, f'indirect or unknown jump {ops}')
                        break
                    index = self.labels[target]
                    continue
                elif m in COND:
                    target = target_of(ops)
                    if target is None or target not in self.labels:
                        self.fail(instr, f'unknown conditional target {ops}')
                        break
                    work.append((self.labels[target], offset))
                elif m in ('hlt',):
                    break
                index += 1
        self.busy.discard(name)
        self.depth[name] = best
        self.edges[name] = sorted(callees)
        self.ret_count[name] = rets
        return best

    def int_depth(self, name, memo=None):
        """Maximum application-controlled SP offset at any INT, including the 6-byte frame."""
        memo = {} if memo is None else memo
        if name in memo:
            return memo[name]
        memo[name] = 0
        if name in COUNTED:
            memo[name] = COUNTED[name]['loop_pushes'] * 2 + 2 + self.int_depth('putc', memo)
            return memo[name]
        start = self.labels[name]
        seen, work, best = {}, [(start, 0)], 0
        while work:
            index, offset = work.pop()
            while index < len(self.instrs):
                instr = self.instrs[index]
                if index in seen:
                    break
                seen[index] = offset
                m, ops = instr.mnem, instr.ops
                if m in ('push', 'pushf'):
                    offset += 2
                elif m in ('pop', 'popf'):
                    offset -= 2
                elif m == 'call':
                    target = target_of(ops)
                    if target in self.labels:
                        best = max(best, offset + 2 + self.int_depth(target, memo))
                elif m == 'int':
                    best = max(best, offset + 6)
                    if ops.lower() == '21h' and is_exit(self.instrs, index):
                        break
                elif m in ('ret', 'retn', 'retf', 'iret', 'hlt', '<data>'):
                    break
                elif m == 'jmp':
                    if target_of(ops) not in self.labels:
                        break
                    index = self.labels[target_of(ops)]
                    continue
                elif m in COND and target_of(ops) in self.labels:
                    work.append((self.labels[target_of(ops)], offset))
                index += 1
        memo[name] = best
        return best

    def worst_path(self, name):
        """Reconstruct one call chain achieving the maximum depth."""
        chain, current = [name], name
        while self.edges.get(current):
            nxt = max(self.edges[current], key=lambda c: self.depth.get(c, -1))
            if nxt not in self.depth:
                break
            if self.depth[nxt] + 2 > self.depth[current]:
                break
            chain.append(nxt)
            current = nxt
        return chain


def main():
    if len(sys.argv) < 3:
        raise SystemExit('usage: stackcheck.py ROOT.ASM INCLUDE_DIR [--json OUT] [--entry NAME]')
    root, include = sys.argv[1], sys.argv[2]
    out = sys.argv[sys.argv.index('--json') + 1] if '--json' in sys.argv else None
    entry = sys.argv[sys.argv.index('--entry') + 1].lower() if '--entry' in sys.argv else 'main'
    defines = [sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == '--define']
    search = [os.path.dirname(os.path.abspath(root)), include, os.path.dirname(os.path.abspath(__file__))]
    instrs, labels, procs, stack = parse(root, search, defines)
    isrs = [sys.argv[i + 1].lower() for i, a in enumerate(sys.argv) if a == '--isr']
    analysis = Analysis(instrs, labels, isrs)
    total = analysis.max_depth(entry)
    for name in procs:
        analysis.max_depth(name)
    int_total = analysis.int_depth(entry)
    report = {
        'root': os.path.basename(root), 'entry': entry, 'defines': defines, 'instructions': len(instrs),
        'procedures': len(procs), 'reachable_from_entry': None,
        'stack_bytes_declared': stack, 'app_max_depth_bytes': total,
        'app_max_depth_at_int_including_frame': int_total,
        'worst_chain': analysis.worst_path(entry), 'errors': analysis.errors,
        'depths': {k: analysis.depth[k] for k in sorted(analysis.depth)},
        'callgraph': analysis.edges,
        'int_vectors': {k: len({site for site, _, _ in v}) for k, v in sorted(analysis.int_sites.items())},
    }
    reach, todo = set(), [entry]
    while todo:
        n = todo.pop()
        if n in reach:
            continue
        reach.add(n)
        todo.extend(analysis.edges.get(n, []))
    report['reachable_from_entry'] = len(reach)
    if out:
        with open(out, 'w') as handle:
            json.dump(report, handle, indent=1)
    print(f"{report['root']}: {len(instrs)} instructions, {len(procs)} procs, {len(reach)} reachable from {entry}")
    print(f"declared stack {stack} bytes; proven application-controlled maximum {total} bytes below entry SP")
    print(f"maximum application SP offset at an INT including 6-byte CPU frame: {int_total} bytes")
    print('worst chain: ' + ' -> '.join(f'{c}({analysis.depth.get(c)})' for c in report['worst_chain']))
    for isr in isrs:
        print(f'test interrupt handler {isr}: {analysis.depth.get(isr)} bytes below its 6-byte INT frame')
    print('INT vectors used: ' + ', '.join(f'{k} x{v}' for k, v in report['int_vectors'].items()))
    if analysis.errors:
        print(f'{len(analysis.errors)} SOUNDNESS ERRORS:')
        for e in analysis.errors:
            print('  ' + e)
        return 1
    print('PASS: no indirect transfers, SP writes, recursion, unbalanced returns or merge conflicts')
    return 0


if __name__ == '__main__':
    sys.exit(main())
