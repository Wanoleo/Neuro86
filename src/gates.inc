; Fixed binary gate features use row bits. All gate procedures preserve DS/ES.
; Row 0..3 -> signed DX:AX score. Clobbers BX,CX,SI.
score proc near
    mov ax,bias
    cwd
    test row,2
    jz score_y
    mov si,ax
    mov cx,dx
    mov ax,w1
    mov bx,1
    call mac
score_y:
    mov scorePart,ax
    test row,1
    jz score_done
    mov si,ax
    mov cx,dx
    mov ax,w2
    mov bx,1
    call mac
score_done:
    ret
score endp

; Validate gate and limit before resetting model. CF on bad request/overflow.
train proc near
    cmp gate,4
    ja train_invalid
    cmp limit,1
    jb train_invalid
    cmp limit,100
    jbe train_init
train_invalid:
    stc
    ret
train_init:
    mov ax,offset tablesEnd
    sub ax,offset tables
    cmp ax,60
    jne train_invalid
    xor si,si
    xor cx,cx
validate_gate_row:
    mov ax,cx
    shr ax,1
    and al,1
    cmp tables[si],al
    jne train_invalid
    mov ax,cx
    and al,1
    cmp tables[si+1],al
    jne train_invalid
    cmp tables[si+2],1
    ja train_invalid
    inc cx
    add si,3
    cmp cx,20
    jb validate_gate_row
    cmp stepMode,0
    je train_reset_state
    cmp valid,1
    jne train_reset_state
    cmp loaded,0
    jne train_reset_state
    cmp epoch,0
    jne train_resume
    cmp manualStart,1
    jne train_reset_state
train_resume:
    cmp miss,0
    je train_done
    mov ax,epoch
    cmp ax,limit
    jae train_done
    jmp train_epoch
train_reset_state:
    mov manualStart,0
    mov lastUpdateValid,0
    mov valid,0
    mov histCount,0
    mov w1,0
    mov w2,0
    mov bias,0
    mov epoch,0
train_epoch:
    inc epoch
    mov miss,0
    mov row,0
train_row:
    call score
    mov word ptr lastScore,ax
    mov word ptr lastScore+2,dx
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
    xor dx,dx
    mov dl,tables[bx+2]
    sub dx,ax
    jz train_next
    mov lastPred,ax
    mov lastDelta,dx
    add ax,dx
    mov lastTarget,ax
    mov ax,row
    mov lastRow,ax
    mov ax,w1
    mov lastBefore,ax
    mov ax,w2
    mov lastBefore+2,ax
    mov ax,bias
    mov lastBefore+4,ax
    mov ax,scorePart
    mov lastPart,ax
    mov ax,word ptr lastScore
    mov word ptr updateScore,ax
    mov ax,word ptr lastScore+2
    mov word ptr updateScore+2,ax
    inc miss
    mov bx,dx
    test row,2
    jz update_y
    mov ax,w1
    call checked_add
    jo train_invalid
    mov w1,ax
update_y:
    test row,1
    jz update_bias
    mov ax,w2
    call checked_add
    jo train_invalid
    mov w2,ax
update_bias:
    mov ax,bias
    call checked_add
    jo train_invalid
    mov bias,ax
    mov lastAfter+4,ax
    mov ax,w1
    mov lastAfter,ax
    mov ax,w2
    mov lastAfter+2,ax
    mov lastUpdateValid,1
train_next:
    inc row
    cmp row,4
    jb train_row
    call trace_epoch
    mov bx,histCount
    mov ax,miss
    mov histMiss[bx],al
    mov ax,di
    mov cx,25
    mul cx
    mov histAcc[bx],al
    inc histCount
    cmp graphical,0
    je gate_progress_done
    mov ax,epoch
    call progress_count
    cmp uiCancel,1
    je train_done
gate_progress_done:
    cmp stepMode,0
    jne train_done
    cmp miss,0
    je train_done
    mov ax,epoch
    cmp ax,limit
    jae train_done
    jmp train_epoch
train_done:
    mov valid,1
    clc
    ret
train endp



