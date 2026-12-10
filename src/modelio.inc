; D08 version 1 is 20 bytes. D09 paused version 2 is 22 bytes.
; File routines preserve DS/ES; AX,BX,CX,DX,SI,DI
; volatile. CF reports failure. DOS handles are closed on every opened path.
sum_bytes proc near
    xor ax,ax
    xor dx,dx
    xor si,si
sum_loop:
    mov dl,filebuf[si]
    add ax,dx
    inc si
    mov cx,18
    cmp byte ptr filebuf+4,2
    jne sum_limit
    mov cx,20
sum_limit:
    cmp si,cx
    jb sum_loop
    ret
sum_bytes endp
; DS:DX filename -> validated staged bytes; AX=2 only on missing file.
read_model proc near
    mov ax,3d00h
    int 21h
    jc read_return
    mov bx,ax
    mov ah,3fh
    mov cx,23
    mov dx,offset filebuf
    int 21h
    pushf
    push ax
    mov ah,3eh
    int 21h
    jc close_failed
    pop ax
    popf
    jc file_invalid
    mov fileLength,ax
    cmp ax,20
    je length_valid
    cmp ax,22
    jne file_invalid
length_valid:
    cmp word ptr filebuf,384eh
    jne file_invalid
    cmp word ptr filebuf+2,4d36h
    jne file_invalid
    cmp word ptr filebuf+4,0101h
    je check_v1_length
    cmp word ptr filebuf+4,0102h
    jne file_invalid
    cmp fileLength,22
    jne file_invalid
    cmp byte ptr filebuf+7,3
    jne file_invalid
    mov ax,word ptr filebuf+18
    cmp ax,1
    jb file_invalid
    cmp ax,100
    ja file_invalid
    cmp ax,word ptr filebuf+10
    jbe file_invalid
    jmp check_gate_id
check_v1_length:
    cmp fileLength,20
    jne file_invalid
check_gate_id:
    cmp filebuf+6,4
    ja file_invalid
    cmp byte ptr filebuf+4,2
    je check_shape
    cmp filebuf+7,2
    je check_shape
    cmp filebuf+7,1
    jne file_invalid
    cmp filebuf+6,4
    je file_invalid
check_shape:
    cmp word ptr filebuf+8,0102h
    jne file_invalid
    cmp word ptr filebuf+10,1
    jb file_invalid
    cmp word ptr filebuf+10,100
    ja file_invalid
    call sum_bytes
    cmp byte ptr filebuf+4,2
    je check_v2_sum
    cmp ax,word ptr filebuf+18
    jne file_invalid
    jmp file_valid
check_v2_sum:
    cmp ax,word ptr filebuf+20
    jne file_invalid
file_valid:
    clc
read_return:
    ret
close_failed:
    pop ax
    popf
file_invalid:
    xor ax,ax
    stc
    ret
read_model endp
load_model proc near
    mov dx,offset datName
    call read_model
    jc load_return
    xor ax,ax
    mov al,filebuf+6
    mov gate,ax
    mov choiceGate,ax
    mov ax,word ptr filebuf+10
    mov epoch,ax
    mov ax,word ptr filebuf+12
    mov w1,ax
    mov ax,word ptr filebuf+14
    mov w2,ax
    mov ax,word ptr filebuf+16
    mov bias,ax
    xor ax,ax
    mov al,filebuf+7
    dec ax
    mov miss,ax ; only the zero/nonzero status is available after loading
    mov valid,1
    mov loaded,1
    mov lastUpdateValid,0
    mov histCount,0
    cmp byte ptr filebuf+4,2
    jne loaded_done
    mov loaded,0
    mov miss,1
    mov ax,word ptr filebuf+18
    mov limit,ax
    mov choiceLimit,ax
loaded_done:
    clc
load_return:
    ret
load_model endp
; Rename DS:DX to DS:DI. Preserve caller's ES.
rename_file proc near
    push es
    push ds
    pop es
    mov ah,56h
    int 21h
    pop es
    ret
rename_file endp
save_model proc near
    mov haveDat,0
    mov dx,offset datName
    call read_model
    jnc existing_dat
    cmp ax,2
    jne save_bad
    jmp create_tmp
existing_dat:
    mov haveDat,1
    mov dx,offset bakName
    call read_model
    jnc create_tmp
    cmp ax,2
    jne save_bad
create_tmp:
    mov dx,offset tmpName
    xor cx,cx
    mov ah,5bh
    int 21h
    jc save_bad
    mov filehandle,ax
    mov word ptr filebuf,384eh
    mov word ptr filebuf+2,4d36h
    mov word ptr filebuf+4,0101h
    mov ax,gate
    mov filebuf+6,al
    mov filebuf+7,1
    cmp miss,0
    je pack_shape
    inc filebuf+7
pack_shape:
    mov word ptr filebuf+8,0102h
    mov ax,epoch
    mov word ptr filebuf+10,ax
    mov ax,w1
    mov word ptr filebuf+12,ax
    mov ax,w2
    mov word ptr filebuf+14,ax
    mov ax,bias
    mov word ptr filebuf+16,ax
    mov fileLength,20
    cmp loaded,0
    jne pack_checksum
    cmp miss,0
    je pack_checksum
    mov ax,epoch
    cmp ax,limit
    jae pack_checksum
    mov byte ptr filebuf+4,2
    mov byte ptr filebuf+7,3
    mov ax,limit
    mov word ptr filebuf+18,ax
    mov fileLength,22
pack_checksum:
    call sum_bytes
    cmp fileLength,22
    je pack_v2_sum
    mov word ptr filebuf+18,ax
    jmp write_packed
pack_v2_sum:
    mov word ptr filebuf+20,ax
write_packed:
    mov bx,filehandle
    mov ah,40h
    mov cx,fileLength
    mov dx,offset filebuf
    int 21h
    pushf
    push ax
    mov bx,filehandle
    mov ah,3eh
    int 21h
    jc write_close_bad
    pop ax
    popf
    jc discard_tmp
    cmp ax,fileLength
    jne discard_tmp
    cmp haveDat,0
    je install_dat
    mov dx,offset bakName
    mov ah,41h
    int 21h
    jnc backup_dat
    cmp ax,2
    jne discard_tmp
backup_dat:
    mov dx,offset datName
    mov di,offset bakName
    call rename_file
    jc discard_tmp
install_dat:
    mov dx,offset tmpName
    mov di,offset datName
    call rename_file
    jnc save_return
    cmp haveDat,0
    je discard_tmp
    mov dx,offset bakName
    mov di,offset datName
    call rename_file
    jc save_bad
discard_tmp:
    mov dx,offset tmpName
    mov ah,41h
    int 21h
save_bad:
    stc
save_return:
    ret
write_close_bad:
    pop ax
    popf
    jmp discard_tmp
save_model endp

