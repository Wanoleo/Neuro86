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
; Test-only INT 33h stand-in modelling the driver functions the program
; uses. Function 0 reports a two-button driver and hides the pointer
; (hide counter -1); 1/2 show/hide with the driver's counter semantics;
; 5 (button press information) delivers the next scripted press; 3
; (status) consumes held/release entries while the button is down.
; Script entries are (x,y,b): b=1 press (or still held while down),
; b=0 release, b=3 a fast click pressed and released between two polls,
; which a status-polling program would miss.
; Every function-5 poll from ui_wait is an idle wait: the pointer must be
; visible then (mHiddenWait counts violations). An extra poll after the
; script sets mOverrun and queues Esc,Esc,Enter so a defective journey
; terminates and fails.
mOldOff dw 0
mOldSeg dw 0
mIndex dw 0
mOverrun db 0
mHide dw 0
mDown db 0
mHiddenWait dw 0
mPolls dw 0
mScript label word
 dw 200,190,1, 200,190,0 ; dashboard Gate card
 dw 150,350,1, 150,350,0 ; gate Train button
 dw 170,180,3 ; gate X1 node, fast click
 dw 170,250,1, 170,250,1, 170,250,1, 170,250,1, 170,250,0 ; X2, held
 dw 170,250,3 ; gate X2 node repeat, fast click
 dw 600,10,1, 600,10,0 ; gate header Back
 dw 200,280,1, 200,280,0 ; dashboard Digit card
 dw 400,400,1, 400,400,0 ; digit Train button
 dw 170,125,3 ; digit cell 0, fast click
 dw 210,125,1, 210,125,0 ; digit cell 1
 dw 210,125,1, 210,125,1, 210,125,1, 210,125,0 ; digit cell 1 repeat, held
 dw 150,400,1, 150,400,0 ; digit Predict button
 dw 40,175,1, 40,175,0 ; sidebar 05 Learning
 dw 600,10,1, 600,10,0 ; analytics header Back
 dw 40,430,1, 40,430,0 ; dashboard Exit
 dw 400,250,1, 400,250,0 ; exit dialog No
 dw 40,430,3 ; dashboard Exit again, fast click
 dw 250,250,1, 250,250,0 ; exit dialog Yes
mScriptEnd label word

mhook proc far
 or ax,ax
 jnz mh_not_reset
 mov cs:mHide,-1
 mov cs:mDown,0
 mov ax,0ffffh
 mov bx,2
 iret
mh_not_reset:
 cmp ax,1
 jne mh_not_show
 cmp cs:mHide,0
 jge mh_ret
 inc cs:mHide
 iret
mh_not_show:
 cmp ax,2
 jne mh_not_hide
 dec cs:mHide
 iret
mh_not_hide:
 cmp ax,3
 je mh_status
 cmp ax,5
 je mh_press
mh_ret:
 iret
mh_status:
 ; While down, the next held (1) or release (0) entry is consumed.
 xor bx,bx
 cmp cs:mDown,0
 je mh_status_done
 push si
 mov si,cs:mIndex
 cmp si,offset mScriptEnd-offset mScript
 jae mh_status_release
 mov cx,cs:mScript[si]
 mov dx,cs:mScript[si+2]
 mov bx,cs:mScript[si+4]
 cmp bx,1
 ja mh_status_release
 add si,6
 mov cs:mIndex,si
 mov cs:mDown,bl
 pop si
 iret
mh_status_release:
 mov cs:mDown,0
 xor bx,bx
 pop si
mh_status_done:
 iret
mh_press:
 ; Only the idle poll in ui_wait is a person's next click; a flush
 ; elsewhere (after training) sees no new press.
 push bp
 mov bp,sp
 cmp word ptr [bp+2],offset ui_wait_mouse_polled
 pop bp
 je mh_idle_press
 xor bx,bx
 xor ax,ax
 iret
mh_idle_press:
 inc cs:mPolls
 cmp cs:mHide,0
 je mh_visible
 inc cs:mHiddenWait
mh_visible:
 push si
 mov si,cs:mIndex
 cmp si,offset mScriptEnd-offset mScript
 jae mh_over
 mov cx,cs:mScript[si]
 mov dx,cs:mScript[si+2]
 mov bx,cs:mScript[si+4]
 or bx,bx
 jz mh_no_press
 add si,6
 mov cs:mIndex,si
 mov cs:mDown,0
 cmp bx,3
 je mh_one_press
 mov cs:mDown,1
mh_one_press:
 mov bx,1
 xor ax,ax
 mov al,cs:mDown
 pop si
 iret
mh_no_press:
 xor bx,bx
 xor ax,ax
 pop si
 iret
mh_over:
 pop si
 xor bx,bx
 xor ax,ax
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
 ; The pointer was visible at every wait for input and is hidden again.
 cmp cs:mHiddenWait,0
 jne test_bad
 cmp cs:mPolls,0
 je test_bad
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
