; Program logical palette indices and 16 DAC entries in Mode 12h.
; Preserves general registers, DS, ES and DF; changes VGA palette state.
c12_palette proc near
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
 xor bx,bx
c12_palette_map:
 mov dx,3dah
 in al,dx
 mov dx,3c0h
 mov al,bl
 out dx,al
 mov al,bl
 out dx,al
 inc bl
 cmp bl,16
 jb c12_palette_map
 mov dx,3dah
 in al,dx
 mov dx,3c0h
 mov al,20h
 out dx,al
 mov dx,3c8h
 xor al,al
 out dx,al
 inc dx
 mov si,offset c12Palette
 mov cx,48
c12_palette_dac:
 lodsb
 out dx,al
 loop c12_palette_dac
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
 ret
c12_palette endp
