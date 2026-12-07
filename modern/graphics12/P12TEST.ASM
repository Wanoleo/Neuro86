.8086
jumps
.model small
.stack 100h
.data
include C12PDAT.INC
oldMode db 0
savedSP dw 0
attr db 16 dup (0)
dac db 48 dup (0)
attrName db 'ATTR.BIN',0
dacName db 'PALETTE.BIN',0
handle dw 0
.code
include C12PAL.INC
main proc
 mov ax,@data
 mov ds,ax
 mov ah,0fh
 int 10h
 mov oldMode,al
 mov ax,12h
 int 10h
 mov ax,4321h
 mov es,ax
 mov savedSP,sp
 mov ax,1234h
 mov bx,5678h
 mov cx,2345h
 mov dx,6789h
 mov si,1357h
 mov di,2468h
 mov bp,3456h
 std
 call c12_palette
 cmp ax,1234h
 jne test_bad
 cmp bx,5678h
 jne test_bad
 cmp cx,2345h
 jne test_bad
 cmp dx,6789h
 jne test_bad
 cmp si,1357h
 jne test_bad
 cmp di,2468h
 jne test_bad
 cmp bp,3456h
 jne test_bad
 cmp sp,savedSP
 jne test_bad
 pushf
 pop ax
 test ax,0400h
 cld
 jz test_bad
 mov ax,es
 cmp ax,4321h
 jne test_bad
 xor bx,bx
 mov di,offset attr
read_attr:
 mov dx,3dah
 in al,dx
 mov dx,3c0h
 mov al,bl
 or al,20h
 out dx,al
 mov dx,3c1h
 in al,dx
 mov [di],al
 inc di
 inc bl
 cmp bl,16
 jb read_attr
 mov dx,3c7h
 xor al,al
 out dx,al
 mov dx,3c9h
 mov di,offset dac
 mov cx,48
read_dac:
 in al,dx
 mov [di],al
 inc di
 loop read_dac
 mov dx,offset attrName
 mov si,offset attr
 mov cx,16
 call save_bytes
 jc test_bad
 mov dx,offset dacName
 mov si,offset dac
 mov cx,48
 call save_bytes
 jc test_bad
 mov al,oldMode
 xor ah,ah
 int 10h
 mov ah,0fh
 int 10h
 cmp al,oldMode
 jne fail_exit
 mov ax,4c00h
 int 21h
test_bad:
 cld
 mov al,oldMode
 xor ah,ah
 int 10h
fail_exit:
 mov ax,4c01h
 int 21h
main endp
save_bytes proc near
 push cx
 xor cx,cx
 mov ah,3ch
 int 21h
 pop cx
 jc save_bad
 mov handle,ax
 mov bx,ax
 mov dx,si
 mov ah,40h
 int 21h
 pushf
 push ax
 mov bx,handle
 mov ah,3eh
 int 21h
 jc save_close_bad
 pop ax
 popf
 jc save_bad
 cmp ax,cx
 jne save_bad
 clc
 ret
save_close_bad:
 pop ax
 popf
save_bad:
 stc
 ret
save_bytes endp
end main
