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
shot db 'P0.RAW',0
shotPlane db 0
shotHandle dw 0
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
STKTAG equ <'G12RES  '>
include STKPROBE.INC
endif
main proc
ifdef STACKPROBE
 call stk_fill
endif
 mov ax,@data
 mov ds,ax
 mov graphical,1
 mov c12Active,1
 mov ah,0fh
 int 10h
 mov oldMode,al
 mov ax,12h
 int 10h
 call c12_palette
 mov choiceGate,0
 mov choiceLimit,1
 mov al,'-'
 call g12_limit_key
 jnc test_bad
 cmp choiceLimit,1
 jne test_bad
 mov al,'+'
 call g12_limit_key
 jnc test_bad
 cmp choiceLimit,2
 jne test_bad
 mov choiceLimit,100
 mov al,'+'
 call g12_limit_key
 jnc test_bad
 cmp choiceLimit,100
 jne test_bad
 mov choiceLimit,3
 call g12_do_reset
 call g12_do_step
 cmp g12Error,0
 jne test_bad
 cmp epoch,1
 jne test_bad
 call save_model
 jc test_bad
 call g12_do_reset
 mov choiceLimit,100
 call load_model
 jc test_bad
 cmp choiceLimit,3
 jne test_bad
 call g12_do_step
 cmp g12Error,0
 jne test_bad
 cmp epoch,2
 jne test_bad
 cmp limit,3
 jne test_bad
 cmp w1,2
 jne test_bad
 cmp w2,1
 jne test_bad
 cmp bias,-1
 jne test_bad
 ; Loaded version 2 has no old history: its sole recorded point is epoch 2.
 call a12_draw
 jc test_bad
 cmp histCount,1
 jne test_bad
 cmp a12StartEpoch,2
 jne test_bad
 call g12_do_step
 cmp epoch,3
 jne test_bad
 call g12_do_step
 cmp epoch,3
 jne test_bad
 ; A successful load cannot claim that old in-memory update data was loaded.
 call load_model
 jc test_bad
 cmp lastUpdateValid,0
 jne test_bad
 ; A resumed zero-mistake epoch must not create an update trace.
 mov gate,0
 mov choiceGate,0
 mov valid,1
 mov loaded,0
 mov epoch,5
 mov limit,100
 mov choiceLimit,100
 mov miss,1
 mov histCount,0
 mov w1,2
 mov w2,1
 mov bias,-3
 mov lastUpdateValid,0
 call g12_do_step
 cmp epoch,6
 jne test_bad
 cmp miss,0
 jne test_bad
 cmp histCount,1
 jne test_bad
 cmp lastUpdateValid,0
 jne test_bad
 call i12_draw
 jc test_bad
 mov shot,'N'
 call save_frame
 jc test_bad
 mov shot,'P'
 ; Starting a new gate after a loaded state must permit further steps.
 mov loaded,1
 mov choiceGate,1
 mov choiceLimit,100
 call g12_do_step
 cmp epoch,1
 jne test_bad
 cmp loaded,0
 jne test_bad
 call g12_do_step
 cmp epoch,2
 jne test_bad
 call g12_draw
 jc test_bad
 call save_frame
 jc test_bad
 call g12_truth_draw
 jc test_bad
 mov shot,'T'
 call save_frame
 jc test_bad
 mov al,oldMode
 xor ah,ah
 int 10h
ifdef STACKPROBE
 call stk_report
endif
 mov ax,4c00h
 int 21h
test_bad:
 mov al,oldMode
 xor ah,ah
 int 10h
ifdef STACKPROBE
 call stk_report
endif
 mov ax,4c01h
 int 21h
main endp

save_frame proc near
 mov shotPlane,0
 mov shot+1,'0'
save_plane:
 mov dx,3ceh
 mov al,4
 mov ah,shotPlane
 out dx,ax
 mov dx,offset shot
 xor cx,cx
 mov ah,3ch
 int 21h
 jc save_fail
 mov shotHandle,ax
 mov bx,ax
 push ds
 mov ax,0a000h
 mov ds,ax
 xor dx,dx
 mov cx,38400
 mov ah,40h
 int 21h
 pop ds
 jc save_close_fail
 cmp ax,38400
 jne save_close_fail
 mov ah,3eh
 int 21h
 jc save_fail
 inc shotPlane
 inc byte ptr shot+1
 cmp shotPlane,4
 jb save_plane
 clc
 ret
save_close_fail:
 mov ah,3eh
 int 21h
save_fail:
 stc
 ret
save_frame endp
end main





