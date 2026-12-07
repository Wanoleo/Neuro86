.8086
jumps
.model small
.stack 100h
.data
include C12DATA.INC
include C12TDAT.INC
include C12RDAT.INC
oldMode db 0
savedSP dw 0
shot db 'P0.RAW',0
shotPlane db 0
shotHandle dw 0
rectStart dw 0
rectTicks dw 0
rectFile db 'RECT.BIN',0
.code
include C12CODE.INC
include C12TEXT.INC
include C12RECT.INC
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
 mov dx,3c4h
 mov ax,0502h
 out dx,ax
 mov al,4
 out dx,al
 mov ax,0a003h
 mov bx,608
 mov cx,16
 mov dx,8
 mov si,1234h
 mov di,5678h
 mov bp,56
 std
 call c12_fill
 jc test_bad
 cmp ax,0a003h
 jne test_bad
 cmp bx,608
 jne test_bad
 cmp cx,16
 jne test_bad
 cmp dx,8
 jne test_bad
 cmp si,1234h
 jne test_bad
 cmp di,5678h
 jne test_bad
 cmp bp,56
 jne test_bad
 cmp sp,savedSP
 jne test_bad
 pushf
 pop ax
 test ax,0400h
 cld
 jz test_bad
 mov dx,3c4h
 in al,dx
 cmp al,4
 jne test_bad
 mov al,2
 out dx,al
 inc dx
 in al,dx
 cmp al,5
 jne test_bad
 mov ax,es
 cmp ax,4321h
 jne test_bad
 mov ax,15
 mov bx,8
 mov cx,632
 mov dx,479
 mov bp,1
 call c12_fill
 jc test_bad
 ; Reject offscreen, unaligned, overflow, empty and out-of-range colour.
 mov ax,2
 mov bx,8
 mov cx,637
 mov dx,0
 mov bp,1
 call c12_fill
 jnc test_bad
 mov cx,640
 call c12_fill
 jnc test_bad
 xor cx,cx
 mov dx,479
 mov bp,2
 call c12_fill
 jnc test_bad
 xor dx,dx
 mov bx,0fff8h
 mov bp,1
 call c12_fill
 jnc test_bad
 xor bx,bx
 call c12_fill
 jnc test_bad
 mov bx,8
 mov ax,16
 call c12_fill
 jnc test_bad
 ; Arbitrary-position fallback, erase, fast path and bottom/right clipping.
 mov dx,3c4h
 mov ax,0502h
 out dx,ax
 mov al,4
 out dx,al
 mov dx,3ceh
 mov ax,0204h
 out dx,ax
 mov al,7
 out dx,al
 mov ax,5
 mov bx,13
 mov cx,3
 mov dx,3
 mov bp,7
 std
 call c12_rect
 jc test_bad
 cmp ax,5
 jne test_bad
 cmp bx,13
 jne test_bad
 cmp cx,3
 jne test_bad
 cmp dx,3
 jne test_bad
 cmp bp,7
 jne test_bad
 cmp sp,savedSP
 jne test_bad
 pushf
 pop ax
 test ax,0400h
 cld
 jz test_bad
 mov dx,3c4h
 in al,dx
 cmp al,4
 jne test_bad
 mov al,2
 out dx,al
 inc dx
 in al,dx
 cmp al,5
 jne test_bad
 mov dx,3ceh
 in al,dx
 cmp al,7
 jne test_bad
 mov al,4
 out dx,al
 inc dx
 in al,dx
 cmp al,2
 jne test_bad
 mov ax,0
 mov bx,3
 mov cx,20
 mov dx,10
 mov bp,2
 call c12_rect
 jc test_bad
 mov ax,10
 mov bx,64
 mov cx,32
 mov dx,80
 mov bp,10
 call c12_rect
 jc test_bad
 mov ax,14
 mov bx,0ffffh
 mov cx,637
 mov dx,478
 mov bp,0ffffh
 call c12_rect
 jc test_bad
 mov ax,15
 mov bx,8
 mov cx,640
 mov dx,0
 mov bp,1
 call c12_rect
 jnc test_bad
 xor cx,cx
 xor bx,bx
 call c12_rect
 jnc test_bad
 mov bx,8
 mov ax,16
 call c12_rect
 jnc test_bad
 ; rectBench: time a large unaligned fill with actual BIOS timer ticks.
 xor ah,ah
 int 1ah
 mov rectStart,dx
 mov ax,9
 mov bx,638
 mov cx,1
 mov dx,100
 mov bp,200
 call c12_rect
 jc test_bad
 xor ah,ah
 int 1ah
 sub dx,rectStart
 mov rectTicks,dx
 mov dx,offset rectFile
 xor cx,cx
 mov ah,3ch
 int 21h
 jc test_bad
 mov shotHandle,ax
 mov bx,ax
 mov dx,offset rectTicks
 mov cx,2
 mov ah,40h
 int 21h
 jc close_bad
 cmp ax,2
 jne close_bad
 mov bx,shotHandle
 mov ah,3eh
 int 21h
 jc test_bad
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
 mov al,oldMode
 xor ah,ah
 int 10h
fail_exit:
 mov ax,4c01h
 int 21h
main endp
end main





