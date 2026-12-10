; DS:SI printable NUL string (max 127), CX=x, DX=y of the capital-letter
; top, BL=style, AL=colour 0..15. Styles use the VGA BIOS ROM typefaces,
; copied once into DGROUP by c12_font_load (INT 10h AX=1130h):
;   0, 1  body       8x14 ROM font, advance 8 (descenders to y+10)
;   2     value      8x16 ROM font, advance 8 (descenders to y+12)
;   3     metric     8x16 at uniform scale 2, advance 16 (caps 20 px)
;   4     heading    8x16 smear-bold, advance 9
; Glyph cells start 2 rows (scale 2: 4 rows) above y, so y stays the top of
; the capitals as with the former 7/8-row fonts.
; On success c12TextWidth is the unclipped pixel advance.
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
 cmp bl,4
 ja c12_text_exit
 cmp cx,640
 jae c12_text_exit
 cmp dx,480
 jae c12_text_exit
 cmp c12FontLoaded,1
 je c12_text_fonts
 call c12_font_load
c12_text_fonts:
 mov c12TextColor,al
 mov c12TextX,cx
 mov c12TextStart,si
 mov c12TextScale,1
 mov c12TextBold,0
 mov c12TextMask,0ffh
 mov c12FontWidth,8
 mov c12FontAdvance,8
 mov c12FontBase,offset c12Vga14
 mov c12FontRows,14
 sub dx,2
 cmp bl,2
 jb c12_text_style_set
 mov c12FontBase,offset c12Vga16
 mov c12FontRows,16
 je c12_text_style_set
 cmp bl,3
 jne c12_text_style4
 mov c12TextScale,2
 sub dx,2
 jmp c12_text_style_set
c12_text_style4:
 mov c12TextBold,1
 mov c12FontAdvance,9
c12_text_style_set:
 mov c12TextY,dx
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
 mov al,c12TextColor
 call c12_planar_setup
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
 ; One glyph row at a time: the row's lit columns become a 16-bit
 ; left-aligned pattern (each column doubled at scale 2) and are written
 ; with one bit-mask per VGA byte. Pixels are identical to per-pixel output.
 mov si,c12GlyphPtr
 mov al,[si]
 inc c12GlyphPtr
 and al,c12TextMask
 jz c12_text_row_next
 cmp c12TextScale,2
 je c12_text_double
 mov ah,al
 xor al,al
 cmp c12TextBold,1
 jne c12_text_draw_row
 mov bx,ax
 shr bx,1
 or ax,bx
 jmp c12_text_draw_row
c12_text_double:
 mov bl,al
 xor ax,ax
 mov cx,8
c12_text_dbl:
 shl ax,1
 shl ax,1
 test bl,80h
 jz c12_text_dbl_next
 or ax,3
c12_text_dbl_next:
 shl bl,1
 loop c12_text_dbl
c12_text_draw_row:
 mov bx,ax
 mov ax,c12TextRow
 mul c12TextScale
 add ax,c12TextY
 mov dx,ax
 mov cx,c12TextX
 mov ax,bx
 call c12_text_span
 cmp c12TextScale,2
 jne c12_text_row_next
 inc dx
 call c12_text_span
c12_text_row_next:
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
; Pixel plotting changes sequencer and graphics-controller registers.
; Copy the printable range (32..126) of the VGA BIOS 8x14 and 8x16 ROM
; fonts into DGROUP. The ROM is read through ES as returned by INT 10h;
; only DS (DGROUP) is written. Preserves all registers, DS, ES and DF.
c12_font_load proc near
 push ax
 push bx
 push cx
 push dx
 push si
 push di
 push bp
 push es
 mov ax,1130h
 mov bh,2
 int 10h
 add bp,32*14
 mov di,offset c12Vga14
 mov cx,95*14
c12_font_copy14:
 mov al,es:[bp]
 mov [di],al
 inc bp
 inc di
 loop c12_font_copy14
 mov ax,1130h
 mov bh,6
 int 10h
 add bp,32*16
 mov di,offset c12Vga16
 mov cx,95*16
c12_font_copy16:
 mov al,es:[bp]
 mov [di],al
 inc bp
 inc di
 loop c12_font_copy16
 mov c12FontLoaded,1
 pop es
 pop bp
 pop di
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 ret
c12_font_load endp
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
; Internal pixel helper: CX=x (0..639), DX=y (0..479), colour c12TextColor.
; Writes one pixel directly to planar VGA memory with the set/reset unit
; (write mode 0, all planes, bit mask = the pixel). The result is identical
; to BIOS INT 10h AH=0Ch without XOR. Every caller saves the VGA registers
; with c12_text_save_vga first and restores them afterwards.
; Preserves all registers, DS and ES.
c12_text_pixel proc near
 push ax
 push bx
 push cx
 push dx
 push di
 push es
 mov ax,dx
 mov bx,80
 mul bx
 mov di,cx
 shr di,1
 shr di,1
 shr di,1
 add di,ax
 and cl,7
 mov bl,80h
 shr bl,cl
 mov dx,3c4h
 mov ax,0f02h
 out dx,ax
 mov dx,3ceh
 mov ah,c12TextColor
 xor al,al
 out dx,ax
 mov ax,0f01h
 out dx,ax
 mov ax,0003h
 out dx,ax
 mov ax,0005h
 out dx,ax
 mov ah,bl
 mov al,8
 out dx,ax
 mov ax,0a000h
 mov es,ax
 mov al,es:[di]
 mov es:[di],al
 pop es
 pop di
 pop dx
 pop cx
 pop bx
 pop ax
 ret
c12_text_pixel endp
; AL=colour. Prepares planar writes after c12_text_save_vga: all planes
; enabled, write mode 0, no rotate/logic, set/reset = colour on all planes.
; Preserves all registers.
c12_planar_setup proc near
 push ax
 push dx
 mov ah,al
 mov dx,3c4h
 mov al,2
 push ax
 mov ax,0f02h
 out dx,ax
 pop ax
 mov dx,3ceh
 xor al,al
 out dx,ax
 mov ax,0f01h
 out dx,ax
 mov ax,0003h
 out dx,ax
 mov ax,0005h
 out dx,ax
 pop dx
 pop ax
 ret
c12_planar_setup endp
; AX=16-pixel pattern (bit 15 = leftmost pixel), CX=x, DX=y. Writes the
; set pixels in the colour prepared by c12_planar_setup. Rows y>=480 and
; bytes at x>=640 are skipped. Preserves all registers, DS and ES.
c12_text_span proc near
 push ax
 push bx
 push cx
 push dx
 push di
 push es
 cmp dx,480
 jae c12_span_done
 cmp cx,640
 jae c12_span_done
 mov c12SpanBits,ax
 mov ax,dx
 mov bx,80
 mul bx
 mov di,cx
 shr di,1
 shr di,1
 shr di,1
 add di,ax
 mov bx,cx
 shr bx,1
 shr bx,1
 shr bx,1
 mov ax,c12SpanBits
 xor dl,dl
 and cl,7
 jz c12_span_ready
c12_span_shift:
 shr ax,1
 rcr dl,1
 dec cl
 jnz c12_span_shift
c12_span_ready:
 mov c12SpanBits,ax
 mov c12SpanLast,dl
 mov ax,0a000h
 mov es,ax
 mov dx,3ceh
 mov ah,byte ptr c12SpanBits+1
 or ah,ah
 jz c12_span_second
 mov al,8
 out dx,ax
 mov al,es:[di]
 mov es:[di],al
c12_span_second:
 inc di
 inc bx
 cmp bx,80
 jae c12_span_done
 mov ah,byte ptr c12SpanBits
 or ah,ah
 jz c12_span_third
 mov al,8
 mov dx,3ceh
 out dx,ax
 mov al,es:[di]
 mov es:[di],al
c12_span_third:
 inc di
 inc bx
 cmp bx,80
 jae c12_span_done
 mov ah,c12SpanLast
 or ah,ah
 jz c12_span_done
 mov al,8
 mov dx,3ceh
 out dx,ax
 mov al,es:[di]
 mov es:[di],al
c12_span_done:
 pop es
 pop di
 pop dx
 pop cx
 pop bx
 pop ax
 ret
c12_text_span endp
