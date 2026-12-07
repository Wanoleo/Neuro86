.8086
.model tiny
.code
org 100h
start:
 mov cx,2267h
 mov ah,5
 int 16h
 or al,al
 jnz fail
 mov ax,4c00h
 int 21h
fail:
 mov ax,4c01h
 int 21h
end start
