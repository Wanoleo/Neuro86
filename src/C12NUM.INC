; AX=signed value, CX=x, DX=y, BL=font style, BH=colour.
; Preserves general registers, DS, ES and DF. CF reports invalid input.
; Uses shared non-reentrant scratch and the c12_text component.
c12_number proc near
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
 mov c12NumStatus,1
 cmp bl,3
 ja c12_number_exit
 cmp bh,15
 ja c12_number_exit
 mov c12NumX,cx
 mov c12NumY,dx
 mov c12NumStyle,bl
 mov c12NumColor,bh
 mov si,ax
 mov di,offset c12NumBuf+6
 mov byte ptr [di],0
 test ax,8000h
 jz c12_number_digits
 neg ax
c12_number_digits:
 mov bx,10
c12_number_loop:
 xor dx,dx
 div bx
 add dl,'0'
 dec di
 mov [di],dl
 or ax,ax
 jnz c12_number_loop
 test si,8000h
 jz c12_number_render
 dec di
 mov byte ptr [di],'-'
c12_number_render:
 mov si,di
 mov cx,c12NumX
 mov dx,c12NumY
 xor bx,bx
 mov bl,c12NumStyle
 mov al,c12NumColor
 call c12_text
 jc c12_number_exit
 mov c12NumStatus,0
c12_number_exit:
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
 cmp c12NumStatus,0
 jne c12_number_bad
 clc
 ret
c12_number_bad:
 stc
 ret
c12_number endp
; Signed 32-bit value DI:AX (DI high word), CX=x, DX=y, BL=style, BH=colour.
; Same contract as c12_number: preserves general registers, DS, ES and DF;
; CF reports invalid style/colour or a c12_text rejection.  Up to eleven
; characters ("-2147483648") are formed in c12WideBuf; c12_text clips at x=640.
c12_wide proc near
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
 mov c12NumStatus,1
 cmp bl,3
 ja c12_wide_exit
 cmp bh,15
 ja c12_wide_exit
 mov c12NumX,cx
 mov c12NumY,dx
 mov c12NumStyle,bl
 mov c12NumColor,bh
 mov c12WideSign,di
 mov dx,di
 test dx,8000h
 jz c12_wide_mag
 not ax
 not dx
 add ax,1
 adc dx,0
c12_wide_mag:
 mov di,offset c12WideBuf+11
 mov byte ptr [di],0
 mov bx,10
c12_wide_loop:
 mov si,ax
 mov ax,dx
 xor dx,dx
 div bx
 mov bp,ax
 mov ax,si
 div bx
 add dl,'0'
 dec di
 mov [di],dl
 mov dx,bp
 mov si,ax
 or si,dx
 jnz c12_wide_loop
 test c12WideSign,8000h
 jz c12_wide_render
 dec di
 mov byte ptr [di],'-'
c12_wide_render:
 mov si,di
 mov cx,c12NumX
 mov dx,c12NumY
 xor bx,bx
 mov bl,c12NumStyle
 mov al,c12NumColor
 call c12_text
 jc c12_wide_exit
 mov c12NumStatus,0
c12_wide_exit:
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
 cmp c12NumStatus,0
 jne c12_wide_bad
 clc
 ret
c12_wide_bad:
 stc
 ret
c12_wide endp
