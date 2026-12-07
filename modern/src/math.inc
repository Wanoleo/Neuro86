; All routines preserve DS, ES, SP and unlisted registers. Flags volatile.
; AX * BX (signed words) + CX:SI (signed dword) -> DX:AX, OF on overflow.
mac proc near
    imul bx
    add ax,si
    adc dx,cx
    ret
mac endp

; DX:AX signed score -> AX binary prediction. Zero activates.
activate proc near
    mov ax,1
    test dx,8000h
    jz active_done
    dec ax
active_done:
    ret
activate endp

; AX signed parameter + BX signed delta -> AX; OF means discard result.
checked_add proc near
    add ax,bx
    ret
checked_add endp

; BX unsigned index, CX length -> CF set iff index is in bounds.
in_bounds proc near
    cmp bx,cx
    ret
in_bounds endp
