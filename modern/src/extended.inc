; Reset invalidates the gate and all live history.
reset_gate proc near
    mov valid,0
    mov loaded,0
    mov histCount,0
    mov epoch,0
    mov miss,0
    mov w1,0
    mov w2,0
    mov bias,0
    ret
reset_gate endp
truth_page proc near
    call vclear
    mov vScreen,14
    mov si,offset truthTitle
    mov dx,0102h
    mov bl,11
    call vtext
    cmp valid,1
    jne truth_empty
    mov si,offset truthHead
    mov dx,0402h
    call vtext
    mov row,0
truth_row:
    mov ax,row
    mov dh,al
    shl dh,1
    add dh,7
    mov dl,2
    shr ax,1
    call vnum
    mov ax,row
    and ax,1
    mov dl,8
    call vnum
    push dx
    mov ax,gate
    mov bx,12
    mul bx
    mov bx,ax
    mov ax,row
    mov cx,3
    mul cx
    add bx,ax
    xor ax,ax
    mov al,tables[bx+2]
    pop dx
    mov dl,14
    mov bl,15
    call vnum
    push dx
    call score
    call activate
    pop dx
    mov dl,25
    mov bl,15
    call vnum
    inc row
    cmp row,4
    jb truth_row
    cmp gate,4
    jne truth_end
    mov dx,1202h
    mov si,offset xorNote
    mov bl,14
    call vtext
    jmp truth_end
truth_empty:
    mov si,offset noGateText
    mov dx,0802h
    call vtext
truth_end:
    call vback
    ret
truth_page endp
help_page proc near
    call vclear
    mov vScreen,15
    mov si,offset helpTitle
    mov dx,0102h
    mov bl,11
    call vtext
    xor di,di
    mov dx,0402h
help_line:
    mov si,helpLines[di]
    mov bl,7
    call vtext
    add dh,2
    add di,2
    cmp di,16
    jb help_line
    call vback
    ret
help_page endp
coordinate_page proc near
    call vclear
    mov vScreen,13
    mov si,offset coordTitle
    mov dx,0102h
    mov bl,11
    call vtext
    mov si,offset coordHelp
    mov dx,0402h
    mov bl,7
    call vtext
    mov si,offset coordCommit
    mov dx,0602h
    call vtext
    mov si,offset coordX
    mov dx,0902h
    call vtext
    mov al,coordPair
    cbw
    mov dl,6
    call vnum
    mov si,offset coordY
    mov dl,15
    call vtext
    mov al,coordPair+1
    cbw
    mov dl,19
    call vnum
    mov si,offset coordEdit
    mov dx,0c02h
    call vtext
    mov ax,coordField
    mov dl,11
    call vnum
    mov ax,coordValue
    cmp coordMinus,0
    je coord_magnitude
    neg ax
coord_magnitude:
    mov dl,16
    call vnum
    mov si,offset coordPair
    call point_score
    mov coordScore,ax
    call activate
    mov coordGuess,ax
    mov si,offset coordResult
    mov dx,0f02h
    mov bl,7
    call vtext
    mov ax,coordScore
    mov dx,1102h
    call vnum
    mov ax,coordGuess
    mov dl,16
    call vnum
    cmp coordError,0
    je coord_ok
    mov si,offset coordInvalid
    mov dx,1402h
    mov bl,12
    call vtext
coord_ok:
    call vback
    ret
coordinate_page endp
; No buffer; a single signed digit is the entire supported domain.
edit_coordinate proc near
    cmp al,9
    je coord_tab
    cmp al,8
    je coord_clear
    cmp al,'-'
    je coord_sign
    cmp al,13
    je coord_apply
    cmp al,'0'
    jb coord_bad
    cmp al,'8'
    ja coord_bad
    cmp coordCount,0
    jne coord_bad
    sub al,'0'
    xor ah,ah
    mov coordValue,ax
    mov coordCount,1
    mov coordError,0
    jmp coord_redraw
coord_tab:
    xor coordField,1
coord_clear:
    mov coordValue,0
    mov coordCount,0
    mov coordMinus,0
    mov coordError,0
    jmp coord_redraw
coord_sign:
    xor coordMinus,1
    jmp coord_redraw
coord_apply:
    cmp coordCount,1
    jne coord_bad
    cmp coordError,0
    jne coord_redraw
    mov ax,coordValue
    cmp coordMinus,0
    je coord_store
    neg ax
coord_store:
    mov bx,coordField
    mov coordPair[bx],al
    jmp coord_clear
coord_bad:
    mov coordError,1
coord_redraw:
    call coordinate_page
    ret
edit_coordinate endp

; Same training entry, bounded to a single epoch. Emit every intermediate state.
step_test proc near
    mov testing,1
    mov gate,0
    mov limit,100
    call reset_gate
    mov stepMode,1
step_test_loop:
    call train
    jc step_test_end
    cmp epoch,6
    jb step_test_loop
    call reset_gate
    cmp valid,0
    jne step_test_bad
    cmp epoch,0
    jne step_test_bad
    cmp histCount,0
    jne step_test_bad
    clc
step_test_end:
    ret
step_test_bad:
    stc
    ret
step_test endp
