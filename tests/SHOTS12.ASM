.8086
jumps
.model small
.stack 400h
; Screenshot journey (candidate 05 visual evidence). Test harness only,
; never packaged. One keyboard journey through every screen and state;
; KEYFEED saves the frame at every idle point (Knnp.RAW: the screen the
; user sees just before key nn). Frame list, also read by tests/shots12.py:
; K00: dashboard initial
; K01: dashboard focus moved
; K02: inspector empty
; K03: dashboard
; K04: analytics empty
; K05: dashboard
; K06: gate empty
; K07: gate input x1=1
; K08: gate AND trained
; K09: truth table
; K10: gate trained
; K11: editor W1 fresh
; K12: editor W1 -
; K13: editor W1 -9
; K14: editor W2
; K15: editor bias
; K16: editor cap
; K17: cap 2
; K18: cap 20
; K19: cap 200
; K20: cap range error
; K21: gate after cancel
; K22: editor
; K23: editor W1 empty
; K24: empty error
; K25: gate
; K26: OR
; K27: NAND
; K28: NOR
; K29: XOR selected
; K30: XOR trained to cap
; K31: XOR stepped
; K32: XOR truth table
; K33: XOR stepped
; K34: dashboard
; K35: 2D empty
; K36: 2D trained
; K37: 2D editor X
; K38: X -
; K39: X -7
; K40: editor Y
; K41: Y 5
; K42: 2D point committed
; K43: 2D editor
; K44: X 9
; K45: 2D range error
; K46: 2D
; K47: 2D table
; K48: 2D
; K49: dashboard
; K50: digit empty
; K51: digit trained
; K52: cursor moved
; K53: cell filled
; K54: cursor down
; K55: cell
; K56: cursor
; K57: cell
; K58: cursor
; K59: 4 cells drawn
; K60: digit predicted
; K61: weights
; K62: weights neuron 3
; K63: digit
; K64: digit cleared
; K65: dashboard
; K66: analytics trained
; K67: dashboard
; K68: heatmap
; K69: dashboard
; K70: inspector populated
; K71: dashboard
; K72: model manager
; K73: save confirmation
; K74: manager
; K75: dashboard
; K76: help
; K77: dashboard
; K78: exit dialog
.data
include gatedata.inc
include pointdat.inc
include digitdat.inc
include digitvar.inc
include vgadat.inc
include uidata.inc
include deskdat.inc
include C12DATA.INC
include C12TDAT.INC
include C12RDAT.INC
include C12PDAT.INC
include C12NDAT.INC
include C12CDAT.INC
include D12DATA.INC
include G12DATA.INC
include P12DATA.INC
include DG12DATA.INC
include A12DATA.INC
include H12DATA.INC
include I12DATA.INC
include F12DATA.INC
include Q12DATA.INC
oldMode db 0
jShots label word
 dw 0,4D00h
 dw 0,1769h
 dw 0,011Bh
 dw 0,1474h
 dw 0,011Bh
 dw 0,2267h
 dw 0,0231h
 dw 0,1C0Dh
 dw 0,2F76h
 dw 0,011Bh
 dw 0,1265h
 dw 0,0C2Dh
 dw 0,0A39h
 dw 0,0F09h
 dw 0,0F09h
 dw 0,0F09h
 dw 0,0332h
 dw 0,0B30h
 dw 0,0B30h
 dw 0,1C0Dh
 dw 0,011Bh
 dw 0,1265h
 dw 0,0E08h
 dw 0,1C0Dh
 dw 0,011Bh
 dw 0,4D00h
 dw 0,4D00h
 dw 0,4D00h
 dw 0,4D00h
 dw 0,1C0Dh
 dw 0,1F73h
 dw 0,2F76h
 dw 0,011Bh
 dw 0,011Bh
 dw 0,1970h
 dw 0,1C0Dh
 dw 0,1265h
 dw 0,0C2Dh
 dw 0,0837h
 dw 0,0F09h
 dw 0,0635h
 dw 0,1C0Dh
 dw 0,1265h
 dw 0,0A39h
 dw 0,1C0Dh
 dw 0,011Bh
 dw 0,2F76h
 dw 0,011Bh
 dw 0,011Bh
 dw 0,2064h
 dw 0,1474h
 dw 0,4D00h
 dw 0,3920h
 dw 0,5000h
 dw 0,3920h
 dw 0,5000h
 dw 0,3920h
 dw 0,5000h
 dw 0,3920h
 dw 0,1C0Dh
 dw 0,1157h
 dw 0,0433h
 dw 0,011Bh
 dw 0,2E63h
 dw 0,011Bh
 dw 0,1474h
 dw 0,011Bh
 dw 0,2368h
 dw 0,011Bh
 dw 0,1769h
 dw 0,011Bh
 dw 0,2166h
 dw 0,1F73h
 dw 0,011Bh
 dw 0,011Bh
 dw 0,353Fh
 dw 0,011Bh
 dw 0,011Bh
 dw 0,1C0Dh
jShotsEnd label word
.code
.code
.code
include math.inc
include selftest.inc
include text.inc
include gates.inc
include modelio.inc
include digits.inc
include points.inc
include vpages.inc
include vga.inc
include menu.inc
include desktop.inc
include C12CODE.INC
include C12TEXT.INC
include C12RECT.INC
include C12PAL.INC
include C12NUM.INC
include C12COMP.INC
include D12DRAW.INC
include D12ICON.INC
include D12INPUT.INC
include G12DRAW.INC
include G12EXTRA.INC
include G12INPUT.INC
include P12DRAW.INC
include P12INPUT.INC
include DG12DRAW.INC
include DG12IN.INC
include A12CODE.INC
include H12CODE.INC
include I12CODE.INC
include F12CODE.INC
include Q12CODE.INC
ifdef STACKPROBE
STKSIZE equ 400h
STKTAG equ <'SHOTS12 '>
include STKPROBE.INC
endif
include KEYFEED.INC
main proc
ifdef STACKPROBE
 call stk_fill
endif
 mov ax,@data
 mov ds,ax
 call kf_install
 mov ah,0fh
 int 10h
 and al,7fh
 mov oldMode,al
 call digit_fixtures
 mov al,2
 jc bad
 mov si,offset jShots
 mov di,offset jShotsEnd
qj:
 cmp si,di
 jae qd
 lodsw
 lodsw
 mov cx,ax
 call queue_key
 mov al,3
 jc bad
 jmp qj
qd:
 mov cs:kfCapture,1
 call d12_run
 mov al,4
 jc bad
 mov al,5
 cmp cs:kfOverrun,0
 jne bad
 mov ax,cs:kfHead
 cmp ax,cs:kfTail
 mov al,6
 jne bad
 mov al,oldMode
 xor ah,ah
 int 10h
ifdef STACKPROBE
 call stk_report
endif
 call kf_remove
 mov ax,4c00h
 int 21h
bad:
 push ax
 mov al,oldMode
 xor ah,ah
 int 10h
 pop ax
ifdef STACKPROBE
 call stk_report
endif
 call kf_remove
 mov ah,4ch
 int 21h
main endp
end main
