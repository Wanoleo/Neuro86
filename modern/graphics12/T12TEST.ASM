.8086
jumps
.model small
.stack 100h
.data
include C12TDAT.INC
oldMode db 0
savedSP dw 0
shot db 'P0.RAW',0
shotPlane db 0
shotHandle dw 0
asciiAll db 32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,0
asciiFirst db 32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,0
asciiSecond db 80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,0
sample db 'Bold 86',0
edgeText db 'B',0
badText db 'A',1,0
longText db 128 dup (41h),0
maxText db 127 dup (41h),0
.code
include C12TEXT.INC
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
 mov dx,3ceh
 mov ax,0204h
 out dx,ax
 mov al,7
 out dx,al
 mov ax,0a00fh
 mov bx,0
 mov cx,16
 mov dx,16
 mov si,offset asciiAll
 mov di,5678h
 mov bp,4444h
 std
 call c12_text
 jc test_bad
 cmp ax,0a00fh
 jne test_bad
 cmp bx,0
 jne test_bad
 cmp cx,16
 jne test_bad
 cmp dx,16
 jne test_bad
 cmp si,offset asciiAll
 jne test_bad
 cmp di,5678h
 jne test_bad
 cmp bp,4444h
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
 mov ax,es
 cmp ax,4321h
 jne test_bad
 cmp c12TextWidth,570
 jne test_bad
 ; Native 6x8 and 8x8: split 95 glyphs across two rows each.
 mov ax,15
 mov bx,1
 mov cx,16
 mov dx,32
 mov si,offset asciiFirst
 call c12_text
 jc test_bad
 cmp c12TextWidth,336
 jne test_bad
 mov ax,15
 mov bx,1
 mov cx,16
 mov dx,40
 mov si,offset asciiSecond
 call c12_text
 jc test_bad
 mov ax,15
 mov bx,2
 mov cx,16
 mov dx,56
 mov si,offset asciiFirst
 call c12_text
 jc test_bad
 cmp c12TextWidth,432
 jne test_bad
 mov ax,15
 mov bx,2
 mov cx,16
 mov dx,64
 mov si,offset asciiSecond
 call c12_text
 jc test_bad
 mov ax,15
 mov bx,3
 mov cx,16
 mov dx,80
 mov si,offset sample
 call c12_text
 jc test_bad
 cmp c12TextWidth,84
 jne test_bad
 mov ax,15
 mov bx,3
 mov cx,638
 mov dx,479
 mov si,offset edgeText
 call c12_text
 jc test_bad
 ; Exact 127-character limit is accepted and measured before edge clipping.
 mov ax,15
 mov bx,2
 mov cx,639
 mov dx,120
 mov si,offset maxText
 call c12_text
 jc test_bad
 cmp c12TextWidth,1143
 jne test_bad
 ; Invalid string must be rejected before drawing its initial printable A.
 mov c12TextWidth,1234h
 mov ax,15
 mov bx,2
 mov cx,16
 mov dx,112
 mov si,offset badText
 call c12_text
 jnc test_bad
 cmp c12TextWidth,1234h
 jne test_bad
 mov si,offset longText
 call c12_text
 jnc test_bad
 mov si,0ffffh
 call c12_text
 jnc test_bad
 mov si,offset sample
 mov ax,16
 call c12_text
 jnc test_bad
 mov ax,15
 mov bx,4
 call c12_text
 jnc test_bad
 mov bx,2
 mov cx,640
 call c12_text
 jnc test_bad
 mov cx,0
 mov dx,480
 call c12_text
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



