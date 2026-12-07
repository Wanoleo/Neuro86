; Returns CF on failure, clobbers AX/BX/CX/DX/SI.
math_test proc near
    mov ax,8000h
    mov bx,ax
    mov cx,0ffffh
    mov si,cx
    call mac
    jo math_bad
    cmp dx,3fffh
    jne math_bad
    cmp ax,0ffffh
    jne math_bad
    mov ax,7fffh
    mov bx,ax
    mov cx,ax
    call mac
    jno math_bad
    xor dx,dx
    xor ax,ax
    call activate
    cmp ax,1
    jne math_bad
    dec dx
    call activate
    or ax,ax
    jnz math_bad
    mov ax,7fffh
    mov bx,1
    call checked_add
    jno math_bad
    mov ax,8000h
    mov bx,0ffffh
    call checked_add
    jno math_bad
    mov ax,1
    call checked_add
    jo math_bad
    jnz math_bad
    mov cx,1
    xor bx,bx
    call in_bounds
    jnc math_bad
    inc bx
    call in_bounds
    jc math_bad
    mov bx,0ffffh
    call in_bounds
    jc math_bad
    clc
    ret
math_bad:
    stc
    ret
math_test endp
