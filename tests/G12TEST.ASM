.8086
jumps
.model small
.stack 100h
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
oldMode db 0
shot db 'P0.RAW',0
shotPlane db 0
shotHandle dw 0
hitCases dw 560,0,'E', 639,37,'E', 559,0,0
 dw 144,88,'T', 223,115,'T', 224,88,0, 232,88,'T'
 dw 160,172,'1', 207,205,'1', 160,244,'2', 207,277,'2'
 dw 144,340,'B', 255,371,'B', 256,340,0, 504,340,'B'
hitCasesEnd label word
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
main proc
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
 ; 1. Initial Gate Lab (AND, no model)
 mov choiceGate,0
 call g12_do_reset
 call g12_draw
 jc test_bad
 call save_frame
 jc test_bad
 ; 2. Train AND gate via real trainer and capture
 call g12_do_train
 jc test_bad
 cmp g12Error,0
 jne test_bad
 cmp valid,1
 jne test_bad
 cmp miss,0
 jne test_bad
 call g12_draw
 jc test_bad
 mov shot,'Q'
 call save_frame
 jc test_bad
 ; 3. Truth table capture
 call g12_truth_draw
 jc test_bad
 mov shot,'T'
 call save_frame
 jc test_bad
 ; 4. Hit-test boundary assertions
 mov si,offset hitCases
hit_loop:
 cmp si,offset hitCasesEnd
 jae hit_ok
 mov cx,[si]
 mov dx,[si+2]
 mov bx,[si+4]
 push si
 push bx
 call g12_hit_test
 pop bx
 pop si
 jnc hit_none
 or bx,bx
 jz test_bad
 cmp al,bl
 jne test_bad
 jmp hit_next
hit_none:
 or bx,bx
 jnz test_bad
hit_next:
 add si,6
 jmp hit_loop
hit_ok:
 ; Restore video mode
 mov al,oldMode
 xor ah,ah
 int 10h
 mov ax,4c00h
 int 21h
test_bad:
 mov al,oldMode
 xor ah,ah
 int 10h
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
