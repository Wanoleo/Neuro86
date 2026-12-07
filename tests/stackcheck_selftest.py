"""Negative/positive self-tests for stackcheck.py using small synthetic sources."""
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
HEAD = '.8086\n.model small\n.stack 100h\n.data\nx dw 0\n.code\n'
CASES = {
    'balanced': (0, 'leaf proc near\n push ax\n push bx\n pop bx\n pop ax\n ret\nleaf endp\n'
                    'mid proc near\n push cx\n call leaf\n pop cx\n ret\nmid endp\n'
                    'main proc\n call mid\n mov ax,4c00h\n int 21h\nmain endp\nend main\n', 'maximum 10 bytes'),
    'tailjump': (0, 'leaf proc near\n push ax\n pop ax\n ret\nleaf endp\n'
                    'mid proc near\n push cx\n pop cx\n jmp leaf\nmid endp\n'
                    'main proc\n call mid\n mov ax,4c00h\n int 21h\nmain endp\nend main\n', 'maximum 4 bytes'),
    'unbalanced_ret': (1, 'leaf proc near\n push ax\n cmp ax,1\n je out\n pop ax\nout:\n ret\nleaf endp\n'
                          'main proc\n call leaf\n mov ax,4c00h\n int 21h\nmain endp\nend main\n', 'reached with SP offsets'),
    'push_loop': (1, 'leaf proc near\nagain:\n push ax\n dec cx\n jnz again\n ret\nleaf endp\n'
                     'main proc\n call leaf\n mov ax,4c00h\n int 21h\nmain endp\nend main\n', 'reached with SP offsets'),
    'recursion': (1, 'leaf proc near\n call leaf\n ret\nleaf endp\n'
                     'main proc\n call leaf\n mov ax,4c00h\n int 21h\nmain endp\nend main\n', 'recursion'),
    'indirect': (1, 'leaf proc near\n call bx\n ret\nleaf endp\n'
                    'main proc\n call leaf\n mov ax,4c00h\n int 21h\nmain endp\nend main\n', 'indirect call'),
    'sp_write': (1, 'leaf proc near\n sub sp,8\n ret\nleaf endp\n'
                    'main proc\n call leaf\n mov ax,4c00h\n int 21h\nmain endp\nend main\n', 'writes SP'),
    'int_frame': (0, 'leaf proc near\n push ax\n push bx\n int 10h\n pop bx\n pop ax\n ret\nleaf endp\n'
                     'main proc\n call leaf\n mov ax,4c00h\n int 21h\nmain endp\nend main\n', 'INT including 6-byte CPU frame: 12 bytes'),
}


def main():
    failures = 0
    with tempfile.TemporaryDirectory() as work:
        for name, (code, body, expect) in CASES.items():
            path = os.path.join(work, name + '.asm')
            with open(path, 'w') as handle:
                handle.write(HEAD + body)
            result = subprocess.run([sys.executable, os.path.join(HERE, 'stackcheck.py'), path, work],
                                    capture_output=True, text=True)
            ok = result.returncode == code and expect in result.stdout
            failures += not ok
            print(f"{'PASS' if ok else 'FAIL'} {name}: exit {result.returncode}, expected {code} and '{expect}'")
            if not ok:
                print(result.stdout)
    print('PASS: stackcheck self-tests' if not failures else f'FAIL: {failures} self-tests')
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main())
