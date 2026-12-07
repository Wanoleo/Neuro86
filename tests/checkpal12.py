from pathlib import Path
import sys
p=Path(sys.argv[1])
assert (p/'ATTR.BIN').read_bytes()==bytes(range(16))
expected=bytes([2,5,8,4,9,13,14,48,29,6,14,18,48,16,19,29,20,40,43,32,15,36,41,45,10,16,20,6,15,19,15,51,32,8,49,54,55,23,23,40,28,49,59,46,22,55,58,60])
assert (p/'PALETTE.BIN').read_bytes()==expected
print('PASS: all 16 VGA attribute mappings and 48 DAC channel values match')
