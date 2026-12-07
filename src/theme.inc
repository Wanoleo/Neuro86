set_theme proc near
    mov dx,3c8h
    xor al,al
    out dx,al
    inc dx
    mov si,offset themePalette
    mov cx,48
palette_byte:
    lodsb
    out dx,al
    loop palette_byte
    ret
set_theme endp
themed_clear proc near
    push es
    push ax
    push cx
    push di
    mov ax,0a000h
    mov es,ax
    xor ax,ax
    xor di,di
    mov cx,32000
    cld
    rep stosw
    pop di
    pop cx
    pop ax
    pop es
    ret
themed_clear endp
themed_dashboard proc near
    call themed_clear
    mov vScreen,0
    mov cx,0
    mov dx,0
    mov di,320
    mov si,28
    mov al,1
    call fill_rect
    mov si,offset themeTitle
    mov dx,0101h
    mov bl,15
    call vtext
    mov si,offset themeSubtitle
    mov dx,0201h
    mov bl,7
    call vtext
    mov si,offset themeReady
    mov dx,011fh
    mov bl,10
    call vtext
    mov themeCard,0
theme_card_loop:
    mov ax,themeCard
    and ax,1
    mov bx,156
    mul bx
    add ax,8
    mov themeX,ax
    mov ax,themeCard
    shr ax,1
    mov bx,44
    mul bx
    add ax,36
    mov themeY,ax
    mov dx,ax
    mov cx,themeX
    mov di,148
    mov si,38
    mov al,8
    mov bx,themeCard
    cmp bx,focusCard
    jne theme_border
    mov al,11
theme_border:
    call fill_rect
    mov cx,themeX
    inc cx
    mov dx,themeY
    inc dx
    mov di,146
    mov si,36
    mov al,1
    cmp bx,focusCard
    jne theme_surface
    mov al,3
theme_surface:
    call fill_rect
    mov cx,themeX
    add cx,4
    mov dx,themeY
    add dx,9
    mov di,16
    mov si,16
    mov al,9
    call fill_rect
    mov ax,themeX
    add ax,24
    mov cl,3
    shr ax,cl
    mov dl,al
    mov ax,themeY
    add ax,8
    shr ax,cl
    mov dh,al
    mov bx,themeCard
    shl bx,1
    mov si,themeHeads[bx]
    mov bl,15
    call vtext
    add dh,2
    mov bx,themeCard
    shl bx,1
    mov si,themeSubs[bx]
    mov bl,7
    call vtext
    mov ax,themeX
    add ax,8
    mov cl,3
    shr ax,cl
    mov dl,al
    mov ax,themeY
    add ax,12
    shr ax,cl
    mov dh,al
    mov bx,themeCard
    mov al,themeKeys[bx]
    and al,0dfh
    mov themeKeyText,al
    mov si,offset themeKeyText
    mov bl,11
    call vtext
    inc themeCard
    cmp themeCard,6
    jb theme_card_loop
    mov cx,8
    mov dx,176
    mov di,304
    mov si,24
    mov al,1
    call fill_rect
    mov si,offset themeFooter
    mov dx,1602h
    mov bl,7
    call vtext
    mov si,offset themeFooter2
    mov dx,1802h
    call vtext
    ret
themed_dashboard endp
