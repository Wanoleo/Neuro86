; DS:DX dollar-terminated message. Clobbers AX.
say proc near
    cmp graphical,0
    je say_enabled
    ret
say_enabled:
    mov ah,9
    int 21h
    ret
say endp
; Read unsigned decimal, maximum 3 characters, draining rejected lines.
; CF if invalid/cancel/EOF. EOF and Esc distinguished by flags in data.
; Clobbers AX,BX,CX,DX. Handles CR/LF and DOS console cooked input.
readnum proc near
    mov inputlen,0
    mov inputval,0
    mov cancel,0
    mov badline,0
read_char:
    cmp consoleIn,0
    je file_char
    mov ah,08h
    int 21h
    cmp al,27
    jne console_echo
    mov cancel,1
    mov dx,offset newline
    call say
    jmp read_fail
console_echo:
    mov keybyte,al
    mov dl,al
    call putc
    cmp al,13
    jne classify_char
    mov dl,10
    call putc
    jmp read_done
file_char:
    mov ah,3fh
    xor bx,bx
    mov cx,1
    mov dx,offset keybyte
    int 21h
    jc read_end
    or ax,ax
    jz read_end
classify_char:
    mov al,keybyte
    cmp al,10
    jne no_lf
    cmp skipLF,0
    mov skipLF,0
    jne read_char
    jmp read_done
no_lf:
    mov skipLF,0
    cmp al,13
    jne normal_char
    mov skipLF,1
    jmp read_done
normal_char:
    cmp al,27
    jne check_digit
    mov cancel,1
    jmp read_char
check_digit:
    cmp al,'0'
    jb reject_char
    cmp al,'9'
    ja reject_char
    cmp inputlen,3
    jae reject_char
    inc inputlen
    sub al,'0'
    xor ah,ah
    mov cx,ax
    mov ax,inputval
    mov bx,10
    mul bx
    add ax,cx
    mov inputval,ax
    jmp read_char
reject_char:
    mov badline,1
    jmp read_char
read_done:
    cmp cancel,0
    jne read_fail
    cmp badline,0
    jne read_fail
    mov ax,inputval
    clc
    ret
read_end:
    mov eof,1
read_fail:
    stc
    ret
readnum endp

; Menu loops until exit/EOF. Validates all fields before applying them.
menu proc near
    mov ax,4400h
    xor bx,bx
    int 21h
    jc home
    and dl,81h
    cmp dl,81h
    jne home
    mov consoleIn,1
home:
    mov dx,offset menuMsg
    call say
    call readnum
    jc invalid_line
    cmp inputlen,0
    je invalid_line
    or ax,ax
    jz close_menu
    cmp ax,1
    je choose_gate
    cmp ax,2
    je predict
    cmp ax,4
    je save_choice
    cmp ax,5
    je load_choice
    cmp ax,9
    je video_choice
    cmp ax,8
    je digit_choice
    cmp ax,6
    je point_choice
    cmp ax,3
    je inspect
invalid_line:
    cmp eof,0
    jne close_menu
    cmp cancel,0
    jne home
    mov dx,offset invalidMsg
    call say
    jmp home
close_menu:
    ret
choose_gate:
    mov dx,offset gateMsg
    call say
    call readnum
    jc invalid_line
    cmp inputlen,0
    je invalid_line
    cmp ax,4
    ja invalid_line
    mov candidate,ax
    mov dx,offset limitMsg
    call say
    call readnum
    jc invalid_line
    cmp inputlen,0
    jne explicit_limit
    mov ax,100
explicit_limit:
    cmp ax,1
    jb invalid_line
    cmp ax,100
    ja invalid_line
    mov limit,ax
    mov ax,candidate
    mov gate,ax
    mov dx,offset headerMsg
    call say
    mov loaded,0
    call train
    jc invalid_line
    call status
    jmp home
missing_model:
    mov dx,offset noneMsg
    call say
    jmp home
digit_choice:
    call digit_train
    jmp home
video_choice:
    call vga
    jmp home
point_choice:
    call points
    jmp home
save_choice:
    cmp valid,1
    jne missing_model
    call save_model
    jc io_error
    mov dx,offset savedMsg
    jmp io_report
load_choice:
    call load_model
    jc io_error
    mov dx,offset loadedMsg
    jmp io_report
io_error:
    mov dx,offset ioBadMsg
io_report:
    call say
    jmp home
inspect:
    cmp valid,1
    jne missing_model
    call status
    cmp loaded,0
    je trained_info
    mov dx,offset loadedInfo
    call say
    mov ax,gate
    call number
    mov ax,epoch
    call number
    mov ax,w1
    call number
    mov ax,w2
    call number
    mov ax,bias
    call number
    mov dx,offset newline
    call say
    jmp home
trained_info:
    mov dx,offset inspectMsg
    call say
    call trace_epoch
    jmp home
predict:
    cmp valid,1
    jne missing_model
    mov dx,offset xMsg
    call say
    call bit_input
    jc invalid_line
    shl ax,1
    mov firstbit,ax
    mov dx,offset yMsg
    call say
    call bit_input
    jc invalid_line
    add ax,firstbit
    mov row,ax
    call status
    mov dx,offset predictionMsg
    call say
    call score
    call activate
    call number
    mov dx,offset newline
    call say
    jmp home
menu endp
bit_input proc near
    call readnum
    jc bit_bad
    cmp inputlen,1
    jne bit_bad
    cmp ax,1
    ja bit_bad
    clc
    ret
bit_bad:
    stc
    ret
bit_input endp
status proc near
    mov dx,offset capMsg
    cmp miss,0
    jne print_status
    mov dx,offset convMsg
print_status:
    call say
    ret
status endp







