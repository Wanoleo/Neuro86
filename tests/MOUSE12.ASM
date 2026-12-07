.8086
jumps
.model small
.stack 400h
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
STKTAG equ <'MOUSE12 '>
include STKPROBE.INC
endif
; Test-only INT 33h stand-in.  Function 0 reports an installed two-button
; driver, function 3 returns the next scripted (x,y,buttons) state and every
; other function is a no-op.  Each click is one pressed and one released
; state, so the application's real press, hit-test and wait-for-release code
; runs.  An extra status request after the script sets mOverrun and queues
; Esc,Esc,Enter so a defective journey terminates and fails.
mOldOff dw 0
mOldSeg dw 0
mIndex dw 0
mOverrun db 0
mScript label word
 dw 200,190,1, 200,190,0 ; dashboard Gate card
 dw 150,350,1, 150,350,0 ; gate Train button
 dw 170,180,1, 170,180,0 ; gate X1 node
 dw 170,250,1, 170,250,0 ; gate X2 node
 dw 170,250,1, 170,250,0 ; gate X2 node repeat
 dw 600,10,1, 600,10,0 ; gate header Back
 dw 200,280,1, 200,280,0 ; dashboard Digit card
 dw 400,400,1, 400,400,0 ; digit Train button
 dw 170,125,1, 170,125,0 ; digit cell 0
 dw 210,125,1, 210,125,0 ; digit cell 1
 dw 210,125,1, 210,125,0 ; digit cell 1 repeat
 dw 150,400,1, 150,400,0 ; digit Predict button
 dw 40,175,1, 40,175,0 ; sidebar 05 Learning
 dw 600,10,1, 600,10,0 ; analytics header Back
 dw 40,430,1, 40,430,0 ; dashboard Exit
 dw 400,250,1, 400,250,0 ; exit dialog No
 dw 40,430,1, 40,430,0 ; dashboard Exit again
 dw 250,250,1, 250,250,0 ; exit dialog Yes
mScriptEnd label word

mhook proc far
 or ax,ax
 jnz mh_not_reset
 mov ax,0ffffh
 mov bx,2
 iret
mh_not_reset:
 cmp ax,3
 je mh_status
 iret
mh_status:
 push si
 mov si,cs:mIndex
 cmp si,offset mScriptEnd-offset mScript
 jae mh_over
 mov cx,cs:mScript[si]
 mov dx,cs:mScript[si+2]
 mov bx,cs:mScript[si+4]
 add si,6
 mov cs:mIndex,si
 pop si
 iret
mh_over:
 pop si
 xor bx,bx
 xor cx,cx
 xor dx,dx
 cmp cs:mOverrun,0
 jne mh_over_done
 mov cs:mOverrun,1
 push ax
 mov ah,5
 mov cx,011bh
 int 16h
 mov ah,5
 mov cx,011bh
 int 16h
 mov ah,5
 mov cx,1c0dh
 int 16h
 pop ax
 xor cx,cx
mh_over_done:
 iret
mhook endp

main proc
ifdef STACKPROBE
 call stk_fill
endif
 mov ax,@data
 mov ds,ax
 mov ah,0fh
 int 10h
 and al,7fh
 mov oldMode,al
 call digit_fixtures
 jc test_fail
 push es
 mov ax,3533h
 int 21h
 mov cs:mOldOff,bx
 mov cs:mOldSeg,es
 pop es
 push ds
 push cs
 pop ds
 mov dx,offset mhook
 mov ax,2533h
 int 21h
 pop ds
 call d12_run
 pushf
 push ax
 push ds
 mov dx,cs:mOldOff
 mov ds,cs:mOldSeg
 mov ax,2533h
 int 21h
 pop ds
 pop ax
 popf
 jc test_bad
 cmp al,27
 jne test_bad
 cmp cs:mOverrun,0
 jne test_bad
 cmp cs:mIndex,offset mScriptEnd-offset mScript
 jne test_bad
 cmp d12Mouse,1
 jne test_bad
 ; Gate Lab by mouse: AND trained to the independent (2,1,-3) at epoch 6;
 ; X1 toggled once, X2 toggled twice (repeat click restores it).
 cmp valid,1
 jne test_bad
 cmp gate,0
 jne test_bad
 cmp epoch,6
 jne test_bad
 cmp w1,2
 jne test_bad
 cmp w2,1
 jne test_bad
 cmp bias,-3
 jne test_bad
 cmp bits,2
 jne test_bad
 ; Digit studio by mouse: trained, cell 0 set, cell 1 set then cleared,
 ; prediction of the single pixel is the independently derived tie 3/5/7.
 cmp dModel,1
 jne test_bad
 cmp vGrid[0],1
 jne test_bad
 xor bx,bx
 mov cx,34
cell_rest:
 inc bx
 cmp vGrid[bx],0
 jne test_bad
 loop cell_rest
 cmp dBest,3
 jne test_bad
 cmp dTie,1
 jne test_bad
 mov ah,0fh
 int 10h
 and al,7fh
 cmp al,oldMode
 jne test_bad
ifdef STACKPROBE
 call stk_report
endif
 mov ax,4c00h
 int 21h
test_bad:
 mov al,oldMode
 xor ah,ah
 int 10h
test_fail:
ifdef STACKPROBE
 call stk_report
endif
 mov ax,4c01h
 int 21h
main endp
end main
