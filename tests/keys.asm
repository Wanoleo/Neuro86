.8086
.model tiny
.code
org 100h
start:
    mov si,offset keys
    mov di,5
inject:
    lodsb
    mov cl,al
    xor ch,ch
    mov ah,05h
    int 16h
    or al,al
    jnz failed
    dec di
    jnz inject
    mov ax,4c00h
    int 21h
failed:
    mov ax,4c01h
    int 21h
keys db '1',13,27,'0',13
end start
