; Isolated Mode 12h diagnostic for integrated components; CF on failure.
c12_diagnostic proc near
 mov ah,0fh
 int 10h
 and al,7fh
 mov c12SavedMode,al
 mov ax,12h
 int 10h
 mov ah,0fh
 int 10h
 cmp al,12h
 jne c12_diagnostic_bad
 call c12_palette
 mov ax,3
 mov bx,608
 mov cx,16
 mov dx,8
 mov bp,56
 call c12_fill
 jc c12_diagnostic_bad
 mov ax,15
 mov bx,2
 mov cx,24
 mov dx,16
 mov si,offset c12DiagText
 call c12_text
 jc c12_diagnostic_bad
 cmp c12TextWidth,63
 jne c12_diagnostic_bad
 mov ax,8000h
 mov bx,0f02h
 mov cx,24
 mov dx,32
 call c12_number
 jc c12_diagnostic_bad
 cmp c12TextWidth,54
 jne c12_diagnostic_bad
 mov ax,5
 mov bx,13
 mov cx,3
 mov dx,3
 mov bp,7
 call c12_rect
 jc c12_diagnostic_bad
 mov ax,5
 mov bx,8
 mov cx,640
 mov dx,3
 mov bp,7
 call c12_rect
 jnc c12_diagnostic_bad
 mov ax,15
 mov bx,8
 mov cx,632
 mov dx,479
 mov bp,1
 call c12_fill
 jc c12_diagnostic_bad
 mov ax,2
 mov bx,8
 mov cx,637
 mov dx,0
 mov bp,1
 call c12_fill
 jnc c12_diagnostic_bad
 mov al,c12SavedMode
 xor ah,ah
 int 10h
 mov ah,0fh
 int 10h
 and al,7fh
 cmp al,c12SavedMode
 jne c12_diagnostic_bad
 clc
 ret
c12_diagnostic_bad:
 mov al,c12SavedMode
 xor ah,ah
 int 10h
 stc
 ret
c12_diagnostic endp
