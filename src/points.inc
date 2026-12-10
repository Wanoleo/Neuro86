; SI record pointer inside validated table; signed DX:AX output.
point_score proc near
    mov di,si
    mov ax,pointW+4
    cwd
    mov cx,dx
    mov si,ax
    mov al,[di]
    cbw
    mov bx,pointW
    call mac
    mov cx,dx
    mov si,ax
    mov al,[di+1]
    cbw
    mov bx,pointW+2
    call mac
    ret
point_score endp
points proc near
    mov ax,offset trainEnd
    sub ax,offset trainPts
    cmp ax,8*3
    jne pt_bad
    mov ax,offset testEnd
    sub ax,offset testPts
    cmp ax,6*3
    jne pt_bad
    mov si,offset trainPts
validate_pt:
    cmp byte ptr [si],-8
    jl pt_bad
    cmp byte ptr [si],8
    jg pt_bad
    cmp byte ptr [si+1],-8
    jl pt_bad
    cmp byte ptr [si+1],8
    jg pt_bad
    cmp byte ptr [si+2],1
    ja pt_bad
    add si,3
    cmp si,offset testEnd
    jb validate_pt
    mov pointW,0
    mov pointW+2,0
    mov pointW+4,0
    mov pointEpoch,0
pt_epoch:
    inc pointEpoch
    mov pointMiss,0
    mov pointCursor,offset trainPts
pt_sample:
    mov si,pointCursor
    call point_score
    call activate
    xor bx,bx
    mov bl,[di+2]
    sub bx,ax
    jz pt_next
    inc pointMiss
    mov cx,pointW+4
    add cx,bx
    jo pt_bad
    mov pointW+4,cx
    mov al,[di]
    cbw
    imul bx
    mov cx,pointW
    add cx,ax
    jo pt_bad
    mov pointW,cx
    mov al,[di+1]
    cbw
    imul bx
    mov cx,pointW+2
    add cx,ax
    jo pt_bad
    mov pointW+2,cx
pt_next:
    add pointCursor,3
    cmp pointCursor,offset trainEnd
    jb pt_sample
    cmp c12Active,1
    jne pt_no_cancel
    call ui_poll_cancel
    jc pt_eval
pt_no_cancel:
    cmp pointMiss,0
    je pt_eval
    cmp pointEpoch,100
    jb pt_epoch
pt_eval:
    mov dx,offset pointHdr
    call say
    mov pointCursor,offset testPts
pt_eval_row:
    mov si,pointCursor
    call point_score
    mov pointScore,ax ; fixed fixtures and bounded epochs fit for display
    call activate
    mov pointGuess,ax
    mov al,[di]
    cbw
    call number
    mov al,[di+1]
    cbw
    call number
    mov al,[di+2]
    cbw
    call number
    mov ax,pointScore
    call number
    mov ax,pointGuess
    call number
    mov dx,offset newline
    call say
    add pointCursor,3
    cmp pointCursor,offset testEnd
    jb pt_eval_row
    clc
    ret
pt_bad:
    mov dx,offset pointFail
    call say
    stc
    ret
points endp

