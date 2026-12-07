; CX=x, DX=y, BX=width, BP=height, AL=colour. Rectangle must be
; byte-aligned and entirely within 640x480. Preserves all registers and ES.
; Preserves the direction flag, VGA sequencer index and map mask. CF=1 for invalid input,
; with no framebuffer writes; CF=0 on success.
c12_fill proc near
 pushf
 push ax
 push bx
 push cx
 push dx
 push si
 push di
 push bp
 push es
 mov c12Result,1
 cmp al,15
 ja c12_exit
 mov c12Color,al
 or bx,bx
 jz c12_exit
 or bp,bp
 jz c12_exit
 cmp cx,640
 jae c12_exit
 cmp dx,480
 jae c12_exit
 test cx,7
 jnz c12_exit
 test bx,7
 jnz c12_exit
 mov ax,cx
 add ax,bx
 jc c12_exit
 cmp ax,640
 ja c12_exit
 mov ax,dx
 add ax,bp
 jc c12_exit
 cmp ax,480
 ja c12_exit
 mov c12X,cx
 mov c12Y,dx
 mov c12Width,bx
 mov c12Height,bp
 mov ax,dx
 mov bx,80
 mul bx
 mov bx,c12X
 mov cl,3
 shr bx,cl
 add ax,bx
 mov c12Start,ax
 mov ax,0a000h
 mov es,ax
 cld
 mov dx,3c4h
 in al,dx
 mov c12OldIndex,al
 mov al,2
 out dx,al
 inc dx
 in al,dx
 mov c12OldMask,al
 mov c12Plane,0
c12_plane:
 mov dx,3c4h
 mov al,2
 mov ah,1
 mov cl,c12Plane
 shl ah,cl
 out dx,ax
 mov al,1
 shl al,cl
 test al,c12Color
 mov al,0
 jz c12_value
 mov al,0ffh
c12_value:
 mov di,c12Start
 mov bp,c12Height
c12_row:
 mov cx,c12Width
 shr cx,1
 shr cx,1
 shr cx,1
 rep stosb
 add di,80
 mov bx,c12Width
 shr bx,1
 shr bx,1
 shr bx,1
 sub di,bx
 dec bp
 jnz c12_row
 inc c12Plane
 cmp c12Plane,4
 jb c12_plane
 mov dx,3c4h
 mov al,2
 mov ah,c12OldMask
 out dx,ax
 mov al,c12OldIndex
 out dx,al
 mov c12Result,0
c12_exit:
 pop es
 pop bp
 pop di
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 popf
 cmp c12Result,0
 jne c12_bad
 clc
 ret
c12_bad:
 stc
 ret
c12_fill endp
