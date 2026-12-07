; Output DL, preserving AX. DOS standard output.
putc proc near
    cmp graphical,0
    je putc_enabled
    ret
putc_enabled:
    push ax
    mov ah,2
    int 21h
    pop ax
    ret
putc endp
; Print signed AX, clobbers AX,BX,CX,DX. At most five digits on stack.
number proc near
    test ax,8000h
    jz magnitude
    mov dl,'-'
    call putc
    neg ax
magnitude:
    mov bx,10
    xor cx,cx
digits_loop:
    xor dx,dx
    div bx
    push dx
    inc cx
    or ax,ax
    jnz digits_loop
write_digits:
    pop dx
    add dl,'0'
    call putc
    loop write_digits
    mov dl,' '
    call putc
    ret
number endp
trace_epoch proc near
    mov ax,gate
    call number
    mov ax,epoch
    call number
    mov ax,miss
    call number
    mov ax,w1
    call number
    mov ax,w2
    call number
    mov ax,bias
    call number
    xor di,di
    mov row,0
trace_row:
    call score
    call activate
    mov bx,gate
    shl bx,1
    shl bx,1
    add bx,row
    push ax
    mov ax,bx
    shl bx,1
    add bx,ax
    pop ax
    cmp al,tables[bx+2]
    jne count_done
    inc di
count_done:
    mov dl,al
    add dl,'0'
    call putc
    inc row
    cmp row,4
    jb trace_row
    cmp testing,1
    je trace_end
    mov dl,' '
    call putc
    mov ax,di
    mov bx,100
    mul bx
    mov bx,4
    div bx
    call number
trace_end:
    mov dl,13
    call putc
    mov dl,10
    call putc
    ret
trace_epoch endp

