.8086
jumps
.model small
.stack 100h
.data
include C12TDAT.INC
include C12NDAT.INC
oldMode db 0
savedSP dw 0
shot db 'P0.RAW',0
shotPlane db 0
shotHandle dw 0
.code
include C12TEXT.INC
include C12NUM.INC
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
 mov ax,0
 mov bx,0f02h
 mov cx,16
 mov dx,16
 call c12_number
 jc test_bad
 mov ax,1
 mov dx,32
 call c12_number
 jc test_bad
 mov ax,-1
 mov dx,48
 call c12_number
 jc test_bad
 mov ax,32767
 mov dx,64
 call c12_number
 jc test_bad
 mov ax,8000h
 mov dx,80
 mov si,1357h
 mov di,2468h
 mov bp,3456h
 std
 call c12_number
 jc test_bad
 cmp ax,8000h
 jne test_bad
 cmp bx,0f02h
 jne test_bad
 cmp cx,16
 jne test_bad
 cmp dx,80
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
 ; Invalid colour, style and origin must not draw.
 mov ax,123
 mov bx,1002h
 mov cx,16
 mov dx,112
 call c12_number
 jnc test_bad
 mov bx,0f04h
 call c12_number
 jnc test_bad
 mov bx,0f02h
 mov cx,640
 call c12_number
 jnc test_bad
 mov shotPlane,0
capture_plane:
 mov dx,3ceh
 mov al,4
 mov ah,shotPlane
 out dx,ax
 mov al,shotPlane
 add al,'0'
 mov shot+1,al
 mov dx,offset shot
 xor cx,cx
 mov ah,3ch
 int 21h
 jc test_bad
 mov shotHandle,ax
 mov bx,ax
 push ds
 mov ax,0a000h
 mov ds,ax
 xor dx,dx
 mov cx,38400
 mov ah,40h
 int 21h
 pop ds
 jc close_bad
 cmp ax,38400
 jne close_bad
 mov bx,shotHandle
 mov ah,3eh
 int 21h
 jc test_bad
 inc shotPlane
 cmp shotPlane,4
 jb capture_plane
 mov al,oldMode
 xor ah,ah
 int 10h
 mov ah,0fh
 int 10h
 cmp al,oldMode
 jne fail_exit
 mov ax,4c00h
 int 21h
close_bad:
 mov bx,shotHandle
 mov ah,3eh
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
end main




