; CX=x, DX=y, BX=width, BP=height, AL=colour. Clip right/bottom edges.
; Reject offscreen origin, zero size or invalid colour. Preserve general
; registers, DS, ES, DF and selected VGA state; CF=1 on rejection.
; Non-reentrant, shares c12_text VGA and pixel scratch storage.
c12_rect proc near
 pushf
 push ax
 push bx
 push cx
 push dx
 push si
 push di
 push bp
 push ds
 push es
 cld
 mov c12RectStatus,1
 cmp al,15
 ja c12_rect_exit
 cmp cx,640
 jae c12_rect_exit
 cmp dx,480
 jae c12_rect_exit
 or bx,bx
 jz c12_rect_exit
 or bp,bp
 jz c12_rect_exit
 mov c12RectColor,al
 mov c12RectX,cx
 mov c12RectY,dx
 mov ax,cx
 add ax,bx
 jc c12_rect_max_x
 cmp ax,640
 jbe c12_rect_end_x
c12_rect_max_x:
 mov ax,640
c12_rect_end_x:
 mov c12RectEndX,ax
 sub ax,cx
 mov c12RectWidth,ax
 mov ax,dx
 add ax,bp
 jc c12_rect_max_y
 cmp ax,480
 jbe c12_rect_end_y
c12_rect_max_y:
 mov ax,480
c12_rect_end_y:
 mov c12RectEndY,ax
 sub ax,dx
 mov c12RectHeight,ax
 ; Fill the byte-aligned interior in planar memory, leaving at most
 ; seven pixels per side for the BIOS-clipped edge fallback.
 mov ax,c12RectX
 add ax,7
 and ax,0fff8h
 cmp ax,c12RectEndX
 jbe c12_rect_inner_start
 mov ax,c12RectEndX
c12_rect_inner_start:
 mov c12RectInnerX,ax
 mov ax,c12RectEndX
 and ax,0fff8h
 cmp ax,c12RectInnerX
 jae c12_rect_inner_end
 mov ax,c12RectInnerX
c12_rect_inner_end:
 mov c12RectInnerEnd,ax
 sub ax,c12RectInnerX
 jz c12_rect_edges
 mov bx,ax
 mov cx,c12RectInnerX
 mov dx,c12RectY
 mov bp,c12RectHeight
 mov al,c12RectColor
 call c12_fill
 jc c12_rect_exit
c12_rect_edges:
 mov ax,c12RectX
 cmp ax,c12RectInnerX
 jne c12_rect_slow
 mov ax,c12RectInnerEnd
 cmp ax,c12RectEndX
 je c12_rect_success
c12_rect_slow:
 call c12_text_save_vga
 mov al,c12RectColor
 mov c12TextColor,al
 mov dx,c12RectY
c12_rect_row:
 mov cx,c12RectX
c12_rect_left:
 cmp cx,c12RectInnerX
 jae c12_rect_right_start
 call c12_text_pixel
 inc cx
 jmp c12_rect_left
c12_rect_right_start:
 mov cx,c12RectInnerEnd
c12_rect_right:
 cmp cx,c12RectEndX
 jae c12_rect_next_row
 call c12_text_pixel
 inc cx
 jmp c12_rect_right
c12_rect_next_row:
 inc dx
 cmp dx,c12RectEndY
 jb c12_rect_row
 call c12_text_restore_vga
c12_rect_success:
 mov c12RectStatus,0
c12_rect_exit:
 pop es
 pop ds
 pop bp
 pop di
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 popf
 cmp c12RectStatus,0
 jne c12_rect_bad
 clc
 ret
c12_rect_bad:
 stc
 ret
c12_rect endp
