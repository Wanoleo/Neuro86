; Reusable Mode 12h UI components and Bresenham line primitive.
; All procedures preserve general registers, DS, ES, DF and VGA state.

; Outlined panel: CX=x, DX=y, BX=w, BP=h, AL=border, AH=fill. CF=1 on reject.
c12_panel proc near
 pushf
 push ax
 push bx
 push cx
 push dx
 push bp
 mov c12PanBorder,al
 mov c12PanFill,ah
 cmp bx,2
 jbe c12_panel_solid
 cmp bp,2
 jbe c12_panel_solid
 ; Border as four edges and the interior once, so no pixel is painted
 ; twice (the final image equals border-filled-then-interior).
 cmp cx,640
 jae c12_panel_bad
 cmp dx,480
 jae c12_panel_bad
 push bp
 mov bp,1
 call c12_rect
 pop bp
 jc c12_panel_bad
 push dx
 add dx,bp
 dec dx
 cmp dx,480
 jae c12_panel_no_bottom
 push bp
 mov bp,1
 call c12_rect
 pop bp
c12_panel_no_bottom:
 pop dx
 jc c12_panel_bad
 inc dx
 sub bp,2
 push bx
 mov bx,1
 call c12_rect
 pop bx
 jc c12_panel_bad
 push cx
 add cx,bx
 dec cx
 cmp cx,640
 jae c12_panel_no_right
 push bx
 mov bx,1
 call c12_rect
 pop bx
c12_panel_no_right:
 pop cx
 jc c12_panel_bad
 inc cx
 sub bx,2
 mov al,c12PanFill
 call c12_rect
 jc c12_panel_bad
 jmp c12_panel_ok
c12_panel_solid:
 call c12_rect
 jc c12_panel_bad
c12_panel_ok:
 pop bp
 pop dx
 pop cx
 pop bx
 pop ax
 popf
 clc
 ret
c12_panel_bad:
 pop bp
 pop dx
 pop cx
 pop bx
 pop ax
 popf
 stc
 ret
c12_panel endp

; Graphical button with 4 states (0=normal,1=focus,2=pressed,3=disabled).
; Inputs: CX=x, DX=y, BX=w, BP=h, AL=state, SI=label ptr, DI=badge ptr (or 0).
c12_button proc near
 pushf
 push ax
 push bx
 push cx
 push dx
 push si
 push di
 push bp
 mov c12BtnX,cx
 mov c12BtnY,dx
 mov c12BtnW,bx
 mov c12BtnH,bp
 mov c12BtnState,al
 mov c12BtnLabel,si
 mov c12BtnBadge,di
 cmp al,0
 je c12_btn_norm
 cmp al,1
 je c12_btn_foc
 cmp al,2
 je c12_btn_prs
 cmp al,3
 je c12_btn_dis
 jmp c12_btn_bad
c12_btn_norm:
 mov al,8
 mov ah,1
 mov c12BtnText,15
 mov c12BtnBadgeCol,7
 jmp c12_btn_draw
c12_btn_foc:
 mov al,11
 mov ah,3
 mov c12BtnText,15
 mov c12BtnBadgeCol,11
 jmp c12_btn_draw
c12_btn_prs:
 mov al,11
 mov ah,9
 mov c12BtnText,15
 mov c12BtnBadgeCol,14
 jmp c12_btn_draw
c12_btn_dis:
 mov al,8
 mov ah,0
 mov c12BtnText,8
 mov c12BtnBadgeCol,8
c12_btn_draw:
 call c12_panel
 jc c12_btn_bad
 mov si,c12BtnLabel
 or si,si
 jz c12_btn_badge_chk
 mov cx,c12BtnX
 add cx,10
 mov ax,c12BtnH
 sub ax,8
 shr ax,1
 add ax,c12BtnY
 mov dx,ax
 mov bx,1
 mov al,c12BtnText
 call c12_text
 jc c12_btn_bad
c12_btn_badge_chk:
 mov si,c12BtnBadge
 or si,si
 jz c12_btn_ok
 xor cx,cx
c12_btn_len:
 cmp byte ptr [si],0
 je c12_btn_len_done
 inc cx
 inc si
 cmp cx,32
 jb c12_btn_len
c12_btn_len_done:
 mov ax,cx
 mov bx,6
 mul bx
 mov c12TextWidth,ax
 mov si,c12BtnBadge
 mov cx,c12BtnX
 add cx,c12BtnW
 sub cx,c12TextWidth
 sub cx,8
 cmp cx,c12BtnX
 jbe c12_btn_bad
 mov ax,c12BtnH
 sub ax,7
 shr ax,1
 add ax,c12BtnY
 mov dx,ax
 xor bx,bx
 mov al,c12BtnBadgeCol
 call c12_text
 jc c12_btn_bad
c12_btn_ok:
 pop bp
 pop di
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 popf
 clc
 ret
c12_btn_bad:
 pop bp
 pop di
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 popf
 stc
 ret
c12_button endp

; Half-open hit test: CX=x, DX=y, SI->4 words (x,y,w,h). CF=1 if hit.
c12_hit proc near
 push ax
 mov ax,[si]
 cmp cx,ax
 jb c12_hit_no
 add ax,[si+4]
 cmp cx,ax
 jae c12_hit_no
 mov ax,[si+2]
 cmp dx,ax
 jb c12_hit_no
 add ax,[si+6]
 cmp dx,ax
 jae c12_hit_no
 pop ax
 stc
 ret
c12_hit_no:
 pop ax
 clc
 ret
c12_hit endp

; Bresenham line from (c12LineX0,c12LineY0) to (c12LineX1,c12LineY1), AL=color.
; Clips pixels to 640x480; preserves registers, DS, ES, DF and VGA state.
c12_line proc near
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
 cmp al,15
 ja c12_line_bad
 mov c12TextColor,al
 call c12_text_save_vga
 mov cx,c12LineX0
 mov dx,c12LineY0
 mov ax,c12LineX1
 sub ax,cx
 jns c12_dx_pos
 neg ax
 mov c12LineSX,-1
 jmp c12_dx_set
c12_dx_pos:
 mov c12LineSX,1
c12_dx_set:
 mov c12LineDX,ax
 mov ax,c12LineY1
 sub ax,dx
 jns c12_dy_pos
 neg ax
 mov c12LineSY,-1
 jmp c12_dy_set
c12_dy_pos:
 mov c12LineSY,1
c12_dy_set:
 mov c12LineDY,ax
 mov ax,c12LineDX
 sub ax,c12LineDY
 mov c12LineErr,ax
c12_line_step:
 cmp cx,640
 jae c12_line_skip
 cmp dx,480
 jae c12_line_skip
 call c12_text_pixel
c12_line_skip:
 cmp cx,c12LineX1
 jne c12_line_next
 cmp dx,c12LineY1
 je c12_line_done
c12_line_next:
 mov ax,c12LineErr
 shl ax,1
 mov bx,c12LineDY
 neg bx
 cmp ax,bx
 jl c12_line_chk_y
 mov bx,c12LineDY
 sub c12LineErr,bx
 add cx,c12LineSX
c12_line_chk_y:
 cmp ax,c12LineDX
 jg c12_line_step
 mov bx,c12LineDX
 add c12LineErr,bx
 add dx,c12LineSY
 jmp c12_line_step
c12_line_done:
 call c12_text_restore_vga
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
 clc
 ret
c12_line_bad:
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
 stc
 ret
c12_line endp
