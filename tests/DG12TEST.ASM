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
; Pattern for digit 4 (5x7)
digit4 db 1,0,0,1,0, 1,0,0,1,0, 1,0,0,1,0, 1,1,1,1,1, 0,0,0,1,0, 0,0,0,1,0, 0,0,0,1,0
; Independent reference for this out-of-fixture shape: predicted class 5.
digit4Scores dw -7,-6,-9,-12,0,5,-6,-4,-28,-3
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
STKTAG equ <'DG12TEST'>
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
 and al,7fh
 mov oldMode,al
 mov ax,12h
 int 10h
 call c12_palette
 ; 1. Train digit model via real digits proc
 call digit_fixtures
 mov al,7
 jc test_bad_code
 call dg12_do_train
 cmp dEpoch,0
 jne dg12_chk_err
 mov al,8
 jmp test_bad_code
dg12_chk_err:
 mov al,2
 cmp dg12Error,0
 jne test_bad_code
 cmp dModel,1
 jne test_bad_code
 ; Exercise the actual progress renderer with the completed trainer values.
 ; This is a direct renderer capture, not a claim of observing physical input.
 call dg12_draw
 mov al,9
 jc test_bad_code
 call dg12_progress
 cmp dg12Error,0
 jne test_bad
 mov shot,'T'
 call save_frame
 jc test_bad
 mov shot,'P'
 ; 2. Copy digit 4 into vGrid and recognize
 xor bx,bx
copy_4:
 mov al,digit4[bx]
 mov vGrid[bx],al
 inc bx
 cmp bx,35
 jb copy_4
 mov dg12Cursor,33
 call dg12_do_recognize
 mov al,3
 cmp dg12Msg,2
 jne test_bad_code
 call dg12_draw
 mov al,4
 jc test_bad_code
 call save_frame
 jc test_bad_code
 cmp dBest,5
 mov al,5
 jne test_bad_code
 xor bx,bx
 xor si,si
score_check:
 mov ax,digit4Scores[si]
 cmp ax,word ptr dScores[bx]
 jne test_bad
 cwd
 cmp dx,word ptr dScores[bx+2]
 jne test_bad
 add si,2
 add bx,4
 cmp si,20
 jb score_check
 ; 3. Weights modal for digit 4
 mov dg12Neuron,4
 call dg12_weights_draw
 mov al,6
 jc test_bad_code
 mov shot,'W'
 call save_frame
 jc test_bad
 ; 4. Hit-test cell (0,0) and button 0
 mov cx,162
 mov dx,118
 call dg12_hit_test
 jnc test_bad
 cmp al,'C'
 jne test_bad
 cmp bx,0
 jne test_bad
 mov cx,144
 mov dx,388
 call dg12_hit_test
 jnc test_bad
 cmp al,'B'
 jne test_bad
 cmp bx,0
 jne test_bad
 mov al,oldMode
 xor ah,ah
 int 10h
ifdef STACKPROBE
 call stk_report
endif
 mov ax,4c00h
 int 21h
test_bad:
 mov al,1
test_bad_code:
 push ax
 mov al,oldMode
 xor ah,ah
 int 10h
 pop ax
 mov ah,4ch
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

