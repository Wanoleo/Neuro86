; Rectangle caller supplies screen coordinates and positive dimensions.
; Use the shared clipped plot primitive for every write.
fill_rect proc near
    push cx
    push di
fill_span:
    call pixel
    inc cx
    dec di
    jnz fill_span
    pop di
    pop cx
    inc dx
    dec si
    jnz fill_rect
    ret
fill_rect endp

; At each x solve w1*x + w2*y + bias=0 in the axes' pixel scale.
; Fixture coordinates and converged weights bound these products to a word.
boundary proc near
    mov gx,-88
bound_step:
    cmp pointW+2,0
    je bound_vertical
    mov ax,gx
    imul pointW
    mov cx,ax
    mov ax,bias2scale
    imul pointW+4
    add ax,cx
    mov bx,7
    imul bx
    push ax
    push dx
    mov ax,11
    imul pointW+2
    mov bx,ax
    pop dx
    pop ax
    idiv bx
    add ax,108
    cmp ax,52
    jb bound_next
    cmp ax,164
    ja bound_next
    mov dx,ax
    mov cx,gx
    add cx,155
    mov al,11
    call pixel
bound_next:
    inc gx
    cmp gx,88
    jle bound_step
    ret
bound_vertical:
    cmp pointW,0
    je bound_done
    mov ax,-11
    imul pointW+4
    idiv pointW
    add ax,155
    mov cx,ax
    mov dx,52
    mov al,11
bound_line:
    call pixel
    inc dx
    cmp dx,165
    jb bound_line
bound_done:
    ret
boundary endp
