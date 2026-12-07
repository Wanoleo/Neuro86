; DS:SI printable NUL string (max 127), CX=x, DX=y, BL=style 0..3,
; AL=colour 0..15. On success c12TextWidth is the unclipped pixel advance.
; Preserves general registers, DS, ES and DF; CF reports invalid input.
; Static DGROUP scratch makes this routine non-reentrant.
c12_text proc near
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
 mov c12TextStatus,1
 cmp al,15
 ja c12_text_exit
 cmp bl,3
 ja c12_text_exit
 cmp cx,640
 jae c12_text_exit
 cmp dx,480
 jae c12_text_exit
 mov c12TextColor,al
 mov c12TextX,cx
 mov c12TextY,dx
 mov c12TextStart,si
 mov c12TextScale,1
 mov c12FontBase,offset c12Font5
 mov c12FontWidth,5
 mov c12FontRows,7
 mov c12FontAdvance,6
 cmp bl,0
 je c12_text_validate
 cmp bl,1
 jne c12_text_style2
 mov c12FontBase,offset c12Font6
 mov c12FontWidth,6
 mov c12FontRows,8
 mov c12FontAdvance,7
 jmp c12_text_validate
c12_text_style2:
 cmp bl,2
 jne c12_text_style3
 mov c12FontBase,offset c12Font8
 mov c12FontWidth,8
 mov c12FontRows,8
 mov c12FontAdvance,9
 jmp c12_text_validate
c12_text_style3:
 mov c12TextScale,2
c12_text_validate:
 xor di,di
c12_validate_byte:
 cmp si,0ffffh
 je c12_text_exit
 mov al,[si]
 or al,al
 jz c12_text_valid
 cmp al,32
 jb c12_text_exit
 cmp al,126
 ja c12_text_exit
 cmp di,127
 jae c12_text_exit
 inc di
 inc si
 jmp c12_validate_byte
c12_text_valid:
 mov c12TextCount,di
 mov ax,di
 mul c12FontAdvance
 or dx,dx
 jnz c12_text_exit
 mul c12TextScale
 or dx,dx
 jnz c12_text_exit
 mov c12TextWidth,ax
 call c12_text_save_vga
 mov si,c12TextStart
c12_text_char:
 cmp c12TextCount,0
 je c12_text_success
 cmp c12TextX,640
 jae c12_text_success
 mov al,[si]
 inc si
 mov c12TextStart,si
 sub al,32
 xor ah,ah
 mul c12FontRows
 add ax,c12FontBase
 mov c12GlyphPtr,ax
 mov c12TextRow,0
c12_text_row:
 mov si,c12GlyphPtr
 mov al,[si]
 mov c12GlyphBits,al
 inc c12GlyphPtr
 mov c12TextCol,0
c12_text_col:
 mov ah,80h
 mov cx,c12TextCol
 shr ah,cl
 test c12GlyphBits,ah
 jz c12_text_skip
 mov ax,c12TextCol
 mul c12TextScale
 add ax,c12TextX
 mov cx,ax
 mov ax,c12TextRow
 mul c12TextScale
 add ax,c12TextY
 mov dx,ax
 cmp cx,640
 jae c12_text_skip
 cmp dx,480
 jae c12_text_skip
 call c12_text_pixel
 cmp c12TextScale,2
 jne c12_text_skip
 inc cx
 cmp cx,640
 jae c12_text_right_done
 call c12_text_pixel
c12_text_right_done:
 dec cx
 inc dx
 cmp dx,480
 jae c12_text_skip
 call c12_text_pixel
 inc cx
 cmp cx,640
 jae c12_text_skip
 call c12_text_pixel
c12_text_skip:
 inc c12TextCol
 mov ax,c12FontWidth
 cmp c12TextCol,ax
 jb c12_text_col
 inc c12TextRow
 mov ax,c12FontRows
 cmp c12TextRow,ax
 jb c12_text_row
 mov ax,c12TextScale
 mul c12FontAdvance
 add c12TextX,ax
 dec c12TextCount
 mov si,c12TextStart
 jmp c12_text_char
c12_text_success:
 call c12_text_restore_vga
 mov c12TextStatus,0
c12_text_exit:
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
 cmp c12TextStatus,0
 jne c12_text_bad
 clc
 ret
c12_text_bad:
 stc
 ret
c12_text endp
; BIOS pixel plotting can alter sequencer and graphics-controller registers.
c12_text_save_vga proc near
 mov dx,3c4h
 in al,dx
 mov c12TextSeqIndex,al
 mov al,2
 out dx,al
 inc dx
 in al,dx
 mov c12TextSeqMask,al
 mov dx,3ceh
 in al,dx
 mov c12TextGcIndex,al
 mov al,0
 out dx,al
 inc dx
 in al,dx
 mov c12TextGc0,al
 dec dx
 mov al,1
 out dx,al
 inc dx
 in al,dx
 mov c12TextGc1,al
 dec dx
 mov al,3
 out dx,al
 inc dx
 in al,dx
 mov c12TextGc3,al
 dec dx
 mov al,4
 out dx,al
 inc dx
 in al,dx
 mov c12TextGc4,al
 dec dx
 mov al,5
 out dx,al
 inc dx
 in al,dx
 mov c12TextGc5,al
 dec dx
 mov al,8
 out dx,al
 inc dx
 in al,dx
 mov c12TextGc8,al
 ret
c12_text_save_vga endp
c12_text_restore_vga proc near
 mov dx,3ceh
 mov al,0
 mov ah,c12TextGc0
 out dx,ax
 mov al,1
 mov ah,c12TextGc1
 out dx,ax
 mov al,3
 mov ah,c12TextGc3
 out dx,ax
 mov al,4
 mov ah,c12TextGc4
 out dx,ax
 mov al,5
 mov ah,c12TextGc5
 out dx,ax
 mov al,8
 mov ah,c12TextGc8
 out dx,ax
 mov al,c12TextGcIndex
 out dx,al
 mov dx,3c4h
 mov al,2
 mov ah,c12TextSeqMask
 out dx,ax
 mov al,c12TextSeqIndex
 out dx,al
 ret
c12_text_restore_vga endp
; Internal BIOS pixel helper: preserve all renderer state, DS and ES.
c12_text_pixel proc near
 push ax
 push bx
 push cx
 push dx
 push si
 push di
 push bp
 push ds
 push es
 mov al,c12TextColor
 mov ah,0ch
 xor bh,bh
 int 10h
 pop es
 pop ds
 pop bp
 pop di
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 ret
c12_text_pixel endp
