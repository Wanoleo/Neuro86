.8086
jumps
.model small
.stack 100h
.data
oldMode db 0
fillColor db 0
plane db 0
rectOffset dw 0
rectWidth dw 0
rectHeight dw 0
startTick dw 0
elapsed dw 0
mousePresent dw 0
mouseX dw 0
mouseY dw 0
fontTicks dw 0
textTicks dw 0
fontRepeats dw 0
clipX dw 0
clipY dw 0
clipEndX dw 0
clipEndY dw 0
textPtr dw 0
textX dw 0
textY dw 0
textScale dw 1
fontBase dw 0
fontWidth dw 5
fontRows dw 7
fontAdvance dw 6
textRow dw 0
textCol dw 0
textCount dw 0
longText db 128 dup (41h),0
maxText db 127 dup (41h),0
badText db 1,0
glyphPtr dw 0
glyphBits db 0
textColor db 15
btnState db 0
btnOffset dw 0
btnWidth dw 0
btnHeight dw 0
buttonNormal db 'Normal',0
buttonFocus db 'Focus',0
buttonPressed db 'Pressed',0
buttonDisabled db 'Disabled',0
demoTitle db 'Demo chart',0
demoZero db '0',0
demoOne db '1',0
demoTwo db '2',0
sampleText db 'Gate lab 2D digit studio',0
edgeText db 'B',0
asciiFirst db 32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,0
asciiSecond db 80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,0
include FONT.INC
attrName db 'ATTR.BIN',0
attrRead db 16 dup (0)
boundsName db 'BOUNDS.BIN',0
mouseBounds dw 4 dup (0)
paletteName db 'PALETTE.BIN',0
paletteRead db 48 dup (0)
paletteData db 2,5,8, 4,9,13, 14,48,29, 6,14,18
 db 48,16,19, 29,20,40, 43,32,15, 36,41,45
 db 10,16,20, 6,15,19, 15,51,32, 8,49,54
 db 55,23,23, 40,28,49, 59,46,22, 55,58,60
filename db 'P0.RAW',0
metricName db 'METRIC.BIN',0
handle dw 0
fontCol dw 0
; Seven rows, five high-order bits per glyph: N E U R O 8 6.
glyphs db 88h,0c8h,0a8h,98h,88h,88h,88h
 db 0f8h,80h,80h,0f0h,80h,80h,0f8h
 db 88h,88h,88h,88h,88h,88h,70h
 db 0f0h,88h,88h,0f0h,0a0h,90h,88h
 db 70h,88h,88h,88h,88h,88h,70h
 db 70h,88h,88h,70h,88h,88h,70h
 db 30h,40h,80h,0f0h,88h,88h,70h
.code
; Map logical colours 0..15 to the corresponding DAC entries, then set DAC.
set_palette proc near
 xor bx,bx
palette_map:
 mov dx,3dah
 in al,dx
 mov dx,3c0h
 mov al,bl
 out dx,al
 mov al,bl
 out dx,al
 inc bl
 cmp bl,16
 jb palette_map
 mov dx,3dah
 in al,dx
 mov dx,3c0h
 mov al,20h
 out dx,al
 mov dx,3c8h
 xor al,al
 out dx,al
 inc dx
 mov si,offset paletteData
 mov cx,48
palette_set:
 lodsb
 out dx,al
 loop palette_set
 ; Verify the attribute-controller logical palette indices as well.
 xor bx,bx
 mov di,offset attrRead
attr_read:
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
 jb attr_read
 ; Read back the DAC from VGA, rather than assuming host colour conversion.
 mov dx,3c7h
 xor al,al
 out dx,al
 mov dx,3c9h
 mov di,offset paletteRead
 mov cx,48
palette_read:
 in al,dx
 mov [di],al
 inc di
 loop palette_read
 ret
set_palette endp
; Test whether CX,DX is inside the half-open prototype card rectangle.
hit_test proc near
 cmp cx,144
 jb hit_out
 cmp cx,372
 jae hit_out
 cmp dx,160
 jb hit_out
 cmp dx,236
 jae hit_out
 stc
 ret
hit_out:
 clc
 ret
hit_test endp
; Draw a zero-terminated printable ASCII with the original compact 5x7 glyphs.
; DS:SI string, CX:DX origin, BX scale (1 or 2). Unlisted chars are blank.
custom_text proc near
 mov textPtr,si
 mov textX,cx
 mov textY,dx
 mov textScale,bx
 mov textCount,0
 cmp cx,640
 jae text_done
 cmp dx,480
 jae text_done
next_char:
 cmp textX,640
 jae text_done
 mov si,textPtr
 cmp si,0ffffh
 je text_done
 lodsb
 mov textPtr,si
 or al,al
 jz text_done
 cmp textCount,127
 jae text_done
 inc textCount

 cmp al,32
 jb next_char
 cmp al,126
 ja next_char
 sub al,32
 xor ah,ah
 mov bx,fontRows
 mul bx
 add ax,fontBase
 mov glyphPtr,ax
 mov textRow,0
text_row:
 mov si,glyphPtr
 mov al,[si]
 mov glyphBits,al
 inc glyphPtr
 mov textCol,0
text_col:
 mov ah,80h
 mov cx,textCol
 shr ah,cl
 test glyphBits,ah
 jz text_skip
 mov ax,textCol
 mul textScale
 add ax,textX
 mov cx,ax
 mov ax,textRow
 mul textScale
 add ax,textY
 mov dx,ax
 cmp cx,640
 jae text_skip
 cmp dx,480
 jae text_skip
 call text_pixel
 cmp textScale,2
 jne text_skip
 inc cx
 cmp cx,640
 jae text_right_done
 call text_pixel
text_right_done:
 dec cx
 inc dx
 cmp dx,480
 jae text_skip
 call text_pixel
 inc cx
 cmp cx,640
 jae text_skip
 call text_pixel
text_skip:
 inc textCol
 mov ax,fontWidth
 cmp textCol,ax
 jb text_col
 inc textRow
 mov ax,fontRows
 cmp textRow,ax
 jb text_row
 mov ax,textScale
 mov bx,fontAdvance
 mul bx
 add textX,ax
 jmp next_char
text_done:
 ret
custom_text endp
text_pixel proc near
 mov al,textColor
 mov ah,0ch
 xor bh,bh
 push cx
 push dx
 int 10h
 pop dx
 pop cx
 ret
text_pixel endp
; Test-only BIOS keyboard queue: extended arrow, Enter, and G shortcut.
keyboard_test proc near
 mov cx,4d00h
 mov ah,5
 int 16h
 or al,al
 jnz keys_bad
 mov cx,1c0dh
 mov ah,5
 int 16h
 or al,al
 jnz keys_bad
 mov cx,2267h
 mov ah,5
 int 16h
 or al,al
 jnz keys_bad
 xor ah,ah
 int 16h
 cmp ax,4d00h
 jne keys_bad
 xor ah,ah
 int 16h
 cmp ax,1c0dh
 jne keys_bad
 xor ah,ah
 int 16h
 cmp ax,2267h
 jne keys_bad
 clc
 ret
keys_bad:
 stc
 ret
keyboard_test endp
; Measure at most 127 bytes. DS:SI string, selected font metrics; CF on failure.
measure_text proc near
 xor di,di
measure_next:
 cmp si,0ffffh
 je measure_bad
 mov al,[si]
 or al,al
 jz measure_done
 cmp al,32
 jb measure_bad
 cmp al,126
 ja measure_bad
 cmp di,127
 jae measure_bad
 inc di
 inc si
 jmp measure_next
measure_done:
 mov ax,di
 mul fontAdvance
 or dx,dx
 jnz measure_bad
 mul textScale
 or dx,dx
 jnz measure_bad
 clc
 ret
measure_bad:
 stc
 ret
measure_text endp
; Demonstration component: byte-aligned rectangular button with explicit state.
; DI offset, BX width in bytes, BP height; btnState 0 normal, 1 focus,
; 2 pressed, 3 disabled. Static in-bounds geometry is required in prototype.
draw_button proc near
 mov btnOffset,di
 mov btnWidth,bx
 mov btnHeight,bp
 mov fillColor,8
 cmp btnState,1
 je button_focus_border
 cmp btnState,2
 jne button_border
button_focus_border:
 mov fillColor,11
button_border:
 call rect
 mov di,btnOffset
 add di,4*80+1
 mov bx,btnWidth
 sub bx,2
 mov bp,btnHeight
 sub bp,8
 mov fillColor,1
 cmp btnState,1
 jne button_not_focus
 mov fillColor,3
button_not_focus:
 cmp btnState,2
 jne button_not_pressed
 mov fillColor,9
button_not_pressed:
 cmp btnState,3
 jne button_interior
 mov fillColor,0
button_interior:
 call rect
 ret
draw_button endp
; DI = byte offset, BX = byte width, BP = height, fillColor = VGA colour.
rect proc near
 mov rectOffset,di
 mov rectWidth,bx
 mov rectHeight,bp
 mov plane,0
rect_plane:
 mov dx,3c4h
 mov al,2
 mov ah,1
 mov cl,plane
 shl ah,cl
 out dx,ax
 mov al,1
 shl al,cl
 test al,fillColor
 mov al,0
 jz rect_value
 mov al,0ffh
rect_value:
 mov di,rectOffset
 mov bp,rectHeight
rect_row:
 mov cx,rectWidth
 rep stosb
 add di,80
 sub di,rectWidth
 dec bp
 jnz rect_row
 inc plane
 cmp plane,4
 jb rect_plane
 ret
rect endp
; Unsigned CX,DX origin and BX,BP dimensions. Clip to 640x480;
; BIOS-pixel fallback is deliberately slow, used here for boundary proof.
cliprect proc near
 cmp cx,640
 jae clip_done
 cmp dx,480
 jae clip_done
 or bx,bx
 jz clip_done
 or bp,bp
 jz clip_done
 mov clipX,cx
 mov clipY,dx
 add bx,cx
 jc clip_max_x
 cmp bx,640
 jbe clip_end_x
clip_max_x:
 mov bx,640
clip_end_x:
 mov clipEndX,bx
 add bp,dx
 jc clip_max_y
 cmp bp,480
 jbe clip_end_y
clip_max_y:
 mov bp,480
clip_end_y:
 mov clipEndY,bp
clip_row:
 mov cx,clipX
 mov dx,clipY
clip_pixel:
 mov ah,0ch
 mov al,fillColor
 xor bh,bh
 push cx
 push dx
 int 10h
 pop dx
 pop cx
 inc cx
 cmp cx,clipEndX
 jb clip_pixel
 inc clipY
 mov ax,clipY
 cmp ax,clipEndY
 jb clip_row
clip_done:
 ret
cliprect endp
; BIOS plotting keeps the font portable; seven 5x7 glyphs, doubled pixels.
wordmark proc near
 mov si,offset glyphs
 xor bp,bp
font_char:
 xor di,di
font_row:
 mov bl,[si]
 inc si
 xor bh,bh
font_bit:
 test bl,80h
 jz font_skip
 mov cx,bp
 mov ax,12
 mul cx
 mov cx,ax
 add cx,48
 mov ax,bx
 and ax,00ffh
 ; bit index stored in fontCol instead of BX, which contains glyph bits.
 push bx
 mov bx,fontCol
 shl bx,1
 add cx,bx
 pop bx
 mov dx,di
 shl dx,1
 add dx,48
 mov al,11
 mov ah,0ch
 push bp
 xor bh,bh
 int 10h
 inc cx
 int 10h
 inc dx
 int 10h
 dec cx
 int 10h
 pop bp
font_skip:
 shl bl,1
 inc fontCol
 cmp fontCol,5
 jb font_bit
 mov fontCol,0
 inc di
 cmp di,7
 jb font_row
 inc bp
 cmp bp,7
 jb font_char
 ret
wordmark endp
main proc
 mov ax,@data
 mov ds,ax
 mov ah,0fh
 int 10h
 mov oldMode,al
 mov ax,12h
 int 10h
 mov ah,0fh
 int 10h
 cmp al,12h
 jne fail
 call set_palette
 mov ax,0a000h
 mov es,ax
 cld
 xor ah,ah
 int 1ah
 mov startTick,dx
 ; 40 full-screen planar fills: 40 * 153,600 plane bytes.
 mov si,40
bench:
 mov fillColor,1
 xor di,di
 mov bx,80
 mov bp,480
 call rect
 dec si
 jnz bench
 xor ah,ah
 int 1ah
 sub dx,startTick
 mov elapsed,dx
 ; Header, panel, focus accent, three chart bars.
 mov fillColor,3
 mov di,8*80+2
 mov bx,76
 mov bp,56
 call rect
 mov fillColor,8
 mov di,88*80+4
 mov bx,72
 mov bp,280
 call rect
 mov fillColor,11
 mov di,88*80+4
 mov bx,72
 mov bp,4
 call rect
 mov fillColor,10
 mov di,300*80+20
 mov bx,4
 mov bp,40
 call rect
 mov di,250*80+30
 mov bx,4
 mov bp,90
 call rect
 mov di,200*80+40
 mov bx,4
 mov bp,140
 call rect
 mov fontBase,offset font5
 mov fontWidth,5
 mov fontRows,7
 mov fontAdvance,6
 mov si,offset sampleText
 mov cx,48
 mov dx,112
 mov bx,1
 call custom_text
 mov fontBase,offset font6
 mov fontWidth,6
 mov fontRows,8
 mov fontAdvance,7
 mov si,offset sampleText
 mov cx,48
 mov dx,126
 mov bx,1
 call custom_text
 mov fontBase,offset font8
 mov fontWidth,8
 mov fontRows,8
 mov fontAdvance,9
 mov si,offset sampleText
 mov cx,48
 mov dx,142
 mov bx,1
 call custom_text
 ; Benchmark ten redraws of the 24-character native 8x8 sample.
 xor ah,ah
 int 1ah
 mov startTick,dx
 mov fontRepeats,10
text_benchmark:
 mov si,offset sampleText
 mov cx,48
 mov dx,142
 mov bx,1
 call custom_text
 dec fontRepeats
 jnz text_benchmark
 xor ah,ah
 int 1ah
 sub dx,startTick
 mov textTicks,dx
 mov fontBase,offset font5
 mov fontWidth,5
 mov fontRows,7
 mov fontAdvance,6
 mov si,offset sampleText
 mov cx,48
 mov dx,158
 mov bx,2
 call custom_text
 ; Bordered prototype icon: 64x48, with an 8x8 centre marker.
 mov fillColor,11
 mov di,120*80+62
 mov bx,8
 mov bp,4
 call rect
 mov di,164*80+62
 mov bx,8
 mov bp,4
 call rect
 mov di,124*80+62
 mov bx,1
 mov bp,40
 call rect
 mov di,124*80+69
 mov bx,1
 mov bp,40
 call rect
 mov fillColor,10
 mov di,140*80+65
 mov bx,1
 mov bp,8
 call rect
 ; Diagonal chart line and a small outlined icon, plotted through BIOS.
 mov cx,80
 mov dx,330
chart_line:
 mov ax,0c0fh
 xor bh,bh
 int 10h
 test cx,1
 jnz chart_step
 dec dx
chart_step:
 inc cx
 cmp cx,321
 jb chart_line
 xor ah,ah
 int 1ah
 mov startTick,dx
 mov fontRepeats,10
font_benchmark:
 call wordmark
 dec fontRepeats
 jnz font_benchmark
 xor ah,ah
 int 1ah
 sub dx,startTick
 mov fontTicks,dx
 mov fillColor,14
 mov cx,637
 mov dx,478
 mov bx,12
 mov bp,10
 call cliprect
 mov cx,700
 mov dx,0
 call cliprect
 mov fontBase,offset font5
 mov fontWidth,5
 mov fontRows,7
 mov fontAdvance,6
 mov si,offset edgeText
 mov cx,638
 mov dx,479
 mov bx,2
 call custom_text
 ; Native 8x8 printable-ASCII specimen, two rows of independently checked glyphs.
 mov fontBase,offset font8
 mov fontWidth,8
 mov fontRows,8
 mov fontAdvance,9
 mov textScale,1
 mov si,offset sampleText
 call measure_text
 jc fail
 cmp ax,216
 jne fail
 mov si,offset maxText
 call measure_text
 jc fail
 cmp ax,1143
 jne fail
 mov si,offset longText
 call measure_text
 jnc fail
 mov si,offset badText
 call measure_text
 jnc fail
 mov si,offset asciiFirst
 mov cx,32
 mov dx,392
 mov bx,1
 call custom_text
 mov si,offset asciiSecond
 mov cx,32
 mov dx,408
 mov bx,1
 call custom_text
 ; Labelled device-test chart. Values are illustrative, not model results.
 mov fillColor,7
 mov di,360*80+10
 mov bx,40
 mov bp,1
 call rect
 mov cx,80
 mov dx,200
chart_axis:
 mov ax,0c07h
 xor bh,bh
 int 10h
 inc dx
 cmp dx,361
 jb chart_axis
 mov fontBase,offset font8
 mov fontWidth,8
 mov fontRows,8
 mov fontAdvance,9
 mov textColor,15
 mov si,offset demoTitle
 mov cx,48
 mov dx,184
 mov bx,1
 call custom_text
 mov si,offset demoZero
 mov cx,160
 mov dx,368
 mov bx,1
 call custom_text
 mov si,offset demoOne
 mov cx,240
 mov dx,368
 mov bx,1
 call custom_text
 mov si,offset demoTwo
 mov cx,320
 mov dx,368
 mov bx,1
 call custom_text
 ; Four actual component-state samples, not application controls.
 mov btnState,0
 mov di,432*80+4
 mov bx,12
 mov bp,32
 call draw_button
 mov btnState,1
 mov di,432*80+20
 mov bx,12
 mov bp,32
 call draw_button
 mov btnState,2
 mov di,432*80+36
 mov bx,12
 mov bp,32
 call draw_button
 mov btnState,3
 mov di,432*80+52
 mov bx,12
 mov bp,32
 call draw_button
 mov fontBase,offset font8
 mov fontWidth,8
 mov fontRows,8
 mov fontAdvance,9
 mov textColor,15
 mov si,offset buttonNormal
 mov cx,48
 mov dx,445
 mov bx,1
 call custom_text
 mov si,offset buttonFocus
 mov cx,176
 mov dx,445
 mov bx,1
 call custom_text
 mov si,offset buttonPressed
 mov cx,304
 mov dx,445
 mov bx,1
 call custom_text
 mov textColor,7
 mov si,offset buttonDisabled
 mov cx,432
 mov dx,445
 mov bx,1
 call custom_text
 mov textColor,15
 ; Actual mouse API coordinate range test; no claim about physical clicks.
 xor ax,ax
 int 33h
 mov mousePresent,ax
 or ax,ax
 jz no_mouse
 mov ax,7
 xor cx,cx
 mov dx,639
 int 33h
 mov ax,8
 xor cx,cx
 mov dx,479
 int 33h
 mov ax,4
 mov cx,160
 mov dx,300
 int 33h
 mov ax,3
 int 33h
 mov mouseX,cx
 mov mouseY,dx
 mov ax,4
 xor cx,cx
 xor dx,dx
 int 33h
 mov ax,3
 int 33h
 mov mouseBounds,cx
 mov mouseBounds+2,dx
 mov ax,4
 mov cx,639
 mov dx,479
 int 33h
 mov ax,3
 int 33h
 mov mouseBounds+4,cx
 mov mouseBounds+6,dx
no_mouse:
 call keyboard_test
 jc fail
 mov cx,144
 mov dx,160
 call hit_test
 jnc fail
 mov cx,371
 mov dx,235
 call hit_test
 jnc fail
 mov cx,143
 call hit_test
 jc fail
 mov cx,372
 call hit_test
 jc fail
 mov cx,371
 mov dx,236
 call hit_test
 jc fail
 mov plane,0
capture_plane:
 mov dx,3ceh
 mov al,4
 mov ah,plane
 out dx,ax
 mov al,plane
 add al,'0'
 mov filename+1,al
 mov dx,offset filename
 xor cx,cx
 mov ah,3ch
 int 21h
 jc fail
 mov handle,ax
 mov bx,ax
 push ds
 mov ax,0a000h
 mov ds,ax
 xor dx,dx
 mov cx,38400
 mov ah,40h
 int 21h
 pop ds
 jc close_fail
 cmp ax,38400
 jne close_fail
 mov bx,handle
 mov ah,3eh
 int 21h
 jc fail
 inc plane
 cmp plane,4
 jb capture_plane
 mov dx,offset attrName
 xor cx,cx
 mov ah,3ch
 int 21h
 jc fail
 mov handle,ax
 mov bx,ax
 mov dx,offset attrRead
 mov cx,16
 mov ah,40h
 int 21h
 jc close_fail
 cmp ax,16
 jne close_fail
 mov bx,handle
 mov ah,3eh
 int 21h
 jc fail
 mov dx,offset boundsName
 xor cx,cx
 mov ah,3ch
 int 21h
 jc fail
 mov handle,ax
 mov bx,ax
 mov dx,offset mouseBounds
 mov cx,8
 mov ah,40h
 int 21h
 jc close_fail
 cmp ax,8
 jne close_fail
 mov bx,handle
 mov ah,3eh
 int 21h
 jc fail
 mov dx,offset paletteName
 xor cx,cx
 mov ah,3ch
 int 21h
 jc fail
 mov handle,ax
 mov bx,ax
 mov dx,offset paletteRead
 mov cx,48
 mov ah,40h
 int 21h
 jc close_fail
 cmp ax,48
 jne close_fail
 mov bx,handle
 mov ah,3eh
 int 21h
 jc fail
 mov dx,offset metricName
 xor cx,cx
 mov ah,3ch
 int 21h
 jc fail
 mov bx,ax
 mov dx,offset elapsed
 mov cx,12
 mov ah,40h
 int 21h
 jc close_fail
 cmp ax,12
 jne close_fail
 mov ah,3eh
 int 21h
 jc fail
 mov al,oldMode
 xor ah,ah
 int 10h
 mov ah,0fh
 int 10h
 cmp al,oldMode
 jne fail_exit
 mov ax,4c00h
 int 21h
close_fail:
 mov bx,handle
 mov ah,3eh
 int 21h
fail:
 mov al,oldMode
 xor ah,ah
 int 10h
fail_exit:
 mov ax,4c01h
 int 21h
main endp
end main





















