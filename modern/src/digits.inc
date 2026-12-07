; SI = split start, DI = end, DL = per-class count. CF on invalid split.
validate_split proc near
    xor bx,bx
clear_counts:
    mov digitCounts[bx],0
    inc bx
    cmp bx,10
    jb clear_counts
validate_record:
    mov ax,di
    sub ax,si
    jb split_bad
    cmp ax,36
    jb split_bad
    mov cx,35
    xor ah,ah
validate_pixel:
    lodsb
    cmp al,1
    ja split_bad
    or ah,al
    loop validate_pixel
    or ah,ah
    jz split_bad
    lodsb
    cmp al,9
    ja split_bad
    xor ah,ah
    mov bx,ax
    inc digitCounts[bx]
    cmp digitCounts[bx],dl
    ja split_bad
    cmp si,di
    jb validate_record
    xor bx,bx
check_counts:
    cmp digitCounts[bx],dl
    jne split_bad
    inc bx
    cmp bx,10
    jb check_counts
    clc
    ret
split_bad:
    stc
    ret
validate_split endp
digit_fixtures proc near
    mov si,offset trainDigits
    mov di,offset trainDigitEnd
    mov dl,20
    call validate_split
    jc digits_invalid
    mov si,offset testDigits
    mov di,offset testDigitEnd
    mov dl,5
    call validate_split
    jc digits_invalid
    mov dx,offset digitValidMsg
    call say
    clc
    ret
digits_invalid:
    mov dx,offset digitBadMsg
    call say
    stc
    ret
digit_fixtures endp
; Signed 32-bit binary-feature dot product. dRec -> 35 bytes, dBase -> neuron.
; DX:AX = signed score. DI,SI,BX,CX volatile. Bias resides after 35 weights.
digit_score proc near
    mov di,dBase
    mov si,dRec
    mov ax,[di+70]
    cwd
    mov cx,35
ds_pixel:
    cmp byte ptr [si],0
    je ds_next
    mov bx,[di]
    add ax,bx
    adc dx,0
    test bx,8000h
    jz ds_next
    dec dx
ds_next:
    inc si
    add di,2
    loop ds_pixel
    ret
digit_score endp
; Predict a validated binary pattern. CF indicates blank. Scores kept full width.
digit_predict proc near
    mov si,dRec
    mov cx,35
dp_blank:
    cmp byte ptr [si],1
    je dp_nonblank
    inc si
    loop dp_blank
    stc
    ret
dp_nonblank:
    mov dNeuron,0
    mov dBase,offset dWeights
    mov dBest,0
    mov dTie,0
dp_neuron:
    call digit_score
    mov bx,dNeuron
    shl bx,1
    shl bx,1
    mov word ptr dScores[bx],ax
    mov word ptr dScores[bx+2],dx
    or bx,bx
    jz dp_next
    mov di,dBest
    shl di,1
    shl di,1
    cmp dx,word ptr dScores[di+2]
    jg dp_new
    jl dp_next
    cmp ax,word ptr dScores[di]
    ja dp_new
    jb dp_next
    mov dTie,1
    jmp dp_next
dp_new:
    mov ax,dNeuron
    mov dBest,ax
    mov dTie,0
dp_next:
    add dBase,72
    inc dNeuron
    cmp dNeuron,10
    jb dp_neuron
    clc
    ret
digit_predict endp
; Print signed DX:AX decimal, including INT32_MIN; uses at most 20 stack bytes.
wide_num proc near
    test dx,8000h
    jz wide_mag
    push dx
    mov dl,'-'
    call putc
    pop dx
    neg ax
    adc dx,0
    neg dx
wide_mag:
    xor cx,cx
    mov bx,10
wide_div:
    mov si,ax
    mov ax,dx
    xor dx,dx
    div bx
    mov di,ax
    mov ax,si
    div bx
    push dx
    inc cx
    mov dx,di
    mov si,ax
    or si,dx
    jnz wide_div
wide_out:
    pop dx
    add dl,'0'
    call putc
    loop wide_out
    mov dl,' '
    call putc
    ret
wide_num endp

digit_train proc near
    mov dModel,0
    call digit_fixtures
    jc dt_fail
    mov si,offset dWeights
    mov cx,360
dt_clear:
    mov word ptr [si],0
    add si,2
    loop dt_clear
    mov dRec,offset dBlank
    call digit_predict
    jnc dt_fail
    mov dRec,offset trainDigits
    call digit_predict
    jc dt_fail
    cmp dTie,1
    jne dt_fail
    cmp dBest,0
    jne dt_fail
    mov dx,offset dTieMsg
    call say
    mov dEpoch,0
dt_epoch:
    inc dEpoch
    cmp graphical,0
    je digit_progress_done
    mov ax,dEpoch
    call progress_count
    ; Mode 12h: Esc stops before this epoch; the model is the result of
    ; the epochs already completed (none: no model).
    cmp uiCancel,1
    je dt_cancel
digit_progress_done:
    mov dMist,0
    mov dRec,offset trainDigits
dt_sample:
    mov dBase,offset dWeights
    mov dNeuron,0
dt_neuron:
    call digit_score
    call activate
    mov si,dRec
    mov bl,[si+35]
    xor bh,bh
    cmp bx,dNeuron
    mov bx,0
    jne dt_target
    inc bx
dt_target:
    sub bx,ax
    jz dt_next
    inc dMist
    mov di,dBase
    mov cx,35
dt_update:
    cmp byte ptr [si],0
    je dt_skip
    mov ax,[di]
    add ax,bx
    jo dt_fail
    mov [di],ax
dt_skip:
    inc si
    add di,2
    loop dt_update
    mov ax,[di]
    add ax,bx
    jo dt_fail
    mov [di],ax
dt_next:
    add dBase,72
    inc dNeuron
    cmp dNeuron,10
    jb dt_neuron
    add dRec,36
    cmp dRec,offset trainDigitEnd
    jb dt_sample
    cmp dMist,0
    je dt_ready
    cmp dEpoch,100
    jb dt_epoch
    mov dx,offset capMsg
    jmp dt_status
dt_cancel:
    dec dEpoch
    jz dt_cancel_empty
    mov dx,offset capMsg
    jmp dt_status
dt_cancel_empty:
    clc
    ret
dt_ready:
    mov dx,offset convMsg
dt_status:
    call say
    mov dModel,1
    mov dx,offset dTitle
    call say
    mov ax,dEpoch
    call number
    mov ax,dMist
    call number
    mov dx,offset newline
    call say
    call digit_eval
    ret
dt_fail:
    mov dx,offset dOverflow
    call say
    stc
    ret
digit_train endp

digit_eval proc near
    mov dx,offset dStatus
    call say
    mov cx,100
    mov si,offset dMatrix
de_zero:
    mov word ptr [si],0
    add si,2
    loop de_zero
    mov dCorrect,0
    mov dRec,offset testDigits
de_record:
    call digit_predict
    mov si,dRec
    xor ax,ax
    mov al,[si+35]
    cmp ax,dBest
    jne de_count
    inc dCorrect
de_count:
    push ax
    mov bx,10
    mul bx
    add ax,dBest
    shl ax,1
    mov bx,ax
    inc dMatrix[bx]
    pop ax
    call number
    mov ax,dBest
    call number
    mov ax,dTie
    call number
    xor bx,bx
de_scores:
    push bx
    mov ax,word ptr dScores[bx]
    mov dx,word ptr dScores[bx+2]
    call wide_num
    pop bx
    add bx,4
    cmp bx,40
    jb de_scores
    mov dx,offset newline
    call say
    add dRec,36
    cmp dRec,offset testDigitEnd
    jb de_record
    mov dx,offset dConf
    call say
    xor si,si
de_rows:
    mov di,10
de_cols:
    mov ax,dMatrix[si]
    call number
    add si,2
    dec di
    jnz de_cols
    mov dx,offset newline
    call say
    cmp si,200
    jb de_rows
    mov dx,offset dAcc
    call say
    mov ax,dCorrect
    mov bx,100
    mul bx
    mov bx,50
    div bx
    call number
    mov dx,offset newline
    call say
    ret
digit_eval endp
