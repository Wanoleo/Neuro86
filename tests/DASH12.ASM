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
; Dashboard geometry, focus, palette and half-open hit boundaries (A22/A27),
; ported from modern/graphics12/D12TEST.ASM to the complete current source.
oldMode db 0
shot db 'P0.RAW',0
shotPlane db 0
shotHandle dw 0
drawStart dw 0
drawTicks0 dw 0
drawTicks1 dw 0
timeName db 'D12TIME.BIN',0
attrName db 'ATTR.BIN',0
dacName db 'PALETTE.BIN',0
attrData db 16 dup (0)
dacData db 48 dup (0)
hitCases dw 144,160,'g',375,235,'g',392,160,'p',623,235,'p'
 dw 144,248,'d',375,323,'d',392,248,'t',623,323,'t'
 dw 144,336,'i',375,411,'i',392,336,'f',623,411,'f'
 dw 143,160,0,376,160,0,391,160,0,624,160,0
 dw 144,159,0,144,236,0,144,247,0,144,324,0,144,335,0,144,412,0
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
STKTAG equ <'DASH12  '>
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
 mov d12Focus,0
 xor ah,ah
 int 1ah
 mov drawStart,dx
 call d12_draw
 jc test_bad
 xor ah,ah
 int 1ah
 sub dx,drawStart
 mov drawTicks0,dx
 call save_frame
 jc test_bad
 mov ax,4d00h
 call d12_key
 jc test_bad
 cmp d12Focus,1
 jne test_bad
 xor ah,ah
 int 1ah
 mov drawStart,dx
 mov d12Card,0
 call d12_draw_card
 jc test_bad
 mov d12Card,1
 call d12_draw_card
 jc test_bad
 xor ah,ah
 int 1ah
 sub dx,drawStart
 mov drawTicks1,dx
 mov shot,'Q'
 call save_frame
 jc test_bad
 mov ax,1c0dh
 call d12_key
 jnc test_bad
 cmp al,'p'
 jne test_bad
 mov ax,2247h
 call d12_key
 jnc test_bad
 cmp al,'g'
 jne test_bad
 mov ax,011bh
 call d12_key
 jnc test_bad
 cmp al,27
 jne test_bad
 ; Test half-open card hit boundaries and inter-card gaps.
 mov cx,144
 mov dx,160
 call d12_mouse_hit
 jnc test_bad
 cmp al,'g'
 jne test_bad
 mov cx,375
 mov dx,235
 call d12_mouse_hit
 jnc test_bad
 cmp al,'g'
 jne test_bad
 mov cx,376
 call d12_mouse_hit
 jc test_bad
 mov cx,392
 mov dx,160
 call d12_mouse_hit
 jnc test_bad
 cmp al,'p'
 jne test_bad
 mov cx,623
 mov dx,411
 call d12_mouse_hit
 jnc test_bad
 cmp al,'f'
 jne test_bad
 mov cx,624
 call d12_mouse_hit
 jc test_bad
 mov cx,144
 mov dx,236
 call d12_mouse_hit
 jc test_bad
 mov dx,412
 call d12_mouse_hit
 jc test_bad
 mov si,offset hitCases
all_hits:
 mov cx,[si]
 mov dx,[si+2]
 call d12_mouse_hit
 jc hit_accepted
 cmp word ptr [si+4],0
 jne test_bad
 jmp hit_next
hit_accepted:
 cmp word ptr [si+4],0
 je test_bad
 cmp al,[si+4]
 jne test_bad
hit_next:
 add si,6
 cmp si,offset hitCasesEnd
 jb all_hits
 mov d12Focus,0
 mov ax,5000h
 call d12_key
 jc test_bad
 cmp d12Focus,2
 jne test_bad
 mov ax,4d00h
 call d12_key
 jc test_bad
 cmp d12Focus,3
 jne test_bad
 mov ax,5000h
 call d12_key
 jc test_bad
 cmp d12Focus,5
 jne test_bad
 mov ax,1c0dh
 call d12_key
 jnc test_bad
 cmp al,'f'
 jne test_bad
 xor bx,bx
 mov di,offset attrData
read_attr:
 mov dx,3dah
 in al,dx
 mov dx,3c0h
 mov al,bl
 or al,20h
 out dx,al
 mov dx,3c1h
 in al,dx
 mov [di],al
 inc di
 inc bl
 cmp bl,16
 jb read_attr
 mov dx,3c7h
 xor al,al
 out dx,al
 mov dx,3c9h
 mov di,offset dacData
 mov cx,48
read_dac:
 in al,dx
 mov [di],al
 inc di
 loop read_dac
 mov dx,offset timeName
 mov si,offset drawTicks0
 mov cx,4
 call save_bytes
 jc test_bad
 mov dx,offset attrName
 mov si,offset attrData
 mov cx,16
 call save_bytes
 jc test_bad
 mov dx,offset dacName
 mov si,offset dacData
 mov cx,48
 call save_bytes
 jc test_bad
 mov al,oldMode
 xor ah,ah
 int 10h
 mov ah,0fh
 int 10h
 cmp al,oldMode
 jne fail_exit
ifdef STACKPROBE
 call stk_report
endif
 mov ax,4c00h
 int 21h
test_bad:
 cld
 mov al,oldMode
 xor ah,ah
 int 10h
fail_exit:
ifdef STACKPROBE
 call stk_report
endif
 mov ax,4c01h
 int 21h
main endp
save_frame proc near
 mov shotPlane,0
d12_capture_plane:
 mov dx,3ceh
 mov al,4
 mov ah,shotPlane
 out dx,ax
 mov al,shotPlane
 add al,'0'
 mov shot+1,al
 mov dx,offset shot
 xor cx,cx
 mov ah,3ch
 int 21h
 jc d12_capture_bad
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
 jc d12_capture_close_bad
 cmp ax,38400
 jne d12_capture_close_bad
 mov bx,shotHandle
 mov ah,3eh
 int 21h
 jc d12_capture_bad
 inc shotPlane
 cmp shotPlane,4
 jb d12_capture_plane
 clc
 ret
d12_capture_close_bad:
 mov bx,shotHandle
 mov ah,3eh
 int 21h
d12_capture_bad:
 stc
 ret
save_frame endp
save_bytes proc near
 push cx
 xor cx,cx
 mov ah,3ch
 int 21h
 pop cx
 jc dash_save_bad
 mov shotHandle,ax
 mov bx,ax
 mov dx,si
 mov ah,40h
 int 21h
 pushf
 push ax
 mov bx,shotHandle
 mov ah,3eh
 int 21h
 jc save_close_bad
 pop ax
 popf
 jc dash_save_bad
 cmp ax,cx
 jne dash_save_bad
 clc
 ret
save_close_bad:
 pop ax
 popf
dash_save_bad:
 stc
 ret
save_bytes endp
end main





