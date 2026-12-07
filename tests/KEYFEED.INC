; Test-only INT 16h stand-in for Mode 12h journeys (never packaged).
;
; The older harnesses stuffed every scripted key into the BIOS buffer
; before the program started, so the program never waited for a person:
; keys were consumed by whatever read the buffer first, including a
; trainer polling for Esc. This stand-in releases scripted keys the way a
; person types: one at a time, only when the program is idle in ui_wait
; (detected by the return address of its INT 16h AH=1 poll). Keys queued
; with kfBusyMode=n (n>=1) are "typed while the program is busy": they
; become visible to non-idle INT 16h reads (trainer Esc poll, buffer
; flush) after n-1 such polls, i.e. during the n-th epoch poll.
; With kfCapture=1 the framebuffer is saved at every idle point, just
; before the next key is released: Knnp.RAW (frame nn, plane p). These
; are the frames a person sees while the program waits for them.
;
; queue_key: CX = BIOS key word (AH scan, AL ASCII). CF on overflow.
; After the script is exhausted an idle poll sets kfOverrun and feeds
; Esc, Esc, Enter cyclically so a wrong journey still terminates (and
; fails its kfOverrun check). Any other INT 16h function also sets
; kfOverrun: Mode 12h code uses only functions 0 and 1.
kfOldOff dw 0
kfOldSeg dw 0
kfQueue dw 96 dup(0)
kfFlags db 96 dup(0)
kfHead dw 0
kfTail dw 0
kfReady db 0
kfOverrun db 0
kfBusyMode db 0
kfCycle dw 0
kfInstalled db 0
kfIdlePolls dw 0
kfCapture db 0
kfShotNo dw 0
kfShot db 'K000.RAW',0
kfGcIndex db 0
kfGc4 db 0
KFMAX equ 96

queue_key proc near
 push bx
 mov bx,cs:kfTail
 cmp bx,KFMAX
 jae queue_key_full
 mov al,cs:kfBusyMode
 mov cs:kfFlags[bx],al
 shl bx,1
 mov cs:kfQueue[bx],cx
 inc cs:kfTail
 pop bx
 clc
 ret
queue_key_full:
 pop bx
 stc
 ret
queue_key endp

kf_install proc near
 push ax
 push bx
 push dx
 push es
 push ds
 cmp cs:kfInstalled,0
 jne kf_install_done
 mov ax,3516h
 int 21h
 mov cs:kfOldOff,bx
 mov cs:kfOldSeg,es
 push cs
 pop ds
 mov dx,offset kfhook
 mov ax,2516h
 int 21h
 mov cs:kfInstalled,1
kf_install_done:
 pop ds
 pop es
 pop dx
 pop bx
 pop ax
 ret
kf_install endp

kf_remove proc near
 push ax
 push dx
 push ds
 cmp cs:kfInstalled,0
 je kf_remove_done
 mov dx,cs:kfOldOff
 mov ds,cs:kfOldSeg
 mov ax,2516h
 int 21h
 mov cs:kfInstalled,0
kf_remove_done:
 pop ds
 pop dx
 pop ax
 ret
kf_remove endp

; CF=1 when the head key can be read now.
kf_available proc near
 push bx
 mov bx,cs:kfHead
 cmp bx,cs:kfTail
 jae kf_avail_no
 cmp cs:kfReady,0
 jne kf_avail_yes
 cmp cs:kfFlags[bx],1
 je kf_avail_yes
kf_avail_no:
 pop bx
 clc
 ret
kf_avail_yes:
 pop bx
 stc
 ret
kf_available endp

; Idle point: release the head key, or start the overrun escape.
kf_idle proc near
 push bx
 push cx
 inc cs:kfIdlePolls
 mov bx,cs:kfHead
 cmp bx,cs:kfTail
 jb kf_idle_release
 mov cs:kfOverrun,1
 cmp cs:kfCycle,60
 jae kf_idle_done
 cmp bx,KFMAX
 jb kf_idle_room
 mov cs:kfHead,0
 mov cs:kfTail,0
 xor bx,bx
kf_idle_room:
 mov cx,011bh
 mov ax,cs:kfCycle
 inc cs:kfCycle
 push dx
 xor dx,dx
 push bx
 mov bx,3
 div bx
 pop bx
 pop dx
 cmp dx,2
 jne kf_idle_put
 mov cx,1c0dh
kf_idle_put:
 mov byte ptr cs:kfFlags[bx],0
 shl bx,1
 mov cs:kfQueue[bx],cx
 inc cs:kfTail
kf_idle_release:
 mov cs:kfReady,1
 cmp cs:kfCapture,0
 je kf_idle_done
 cmp cs:kfOverrun,0
 jne kf_idle_done
 call kf_save_frame
kf_idle_done:
 pop cx
 pop bx
 ret
kf_idle endp

kfhook proc far
 cmp ah,1
 je kf_peek
 cmp ah,0
 je kf_read
 ; Any other function is unexpected in Mode 12h: fail the journey.
 mov cs:kfOverrun,1
 iret
kf_peek:
 push bp
 mov bp,sp
 push bx
 cmp word ptr [bp+2],offset ui_wait_peeked
 jne kf_peek_check
 push ax
 call kf_idle
 pop ax
kf_peek_check:
 call kf_available
 jc kf_peek_key
 ; Not visible yet: a non-idle poll counts down a busy key at the head.
 cmp word ptr [bp+2],offset ui_wait_peeked
 je kf_peek_empty
 mov bx,cs:kfHead
 cmp bx,cs:kfTail
 jae kf_peek_empty
 cmp cs:kfFlags[bx],1
 jbe kf_peek_empty
 dec cs:kfFlags[bx]
 jmp kf_peek_empty
kf_peek_key:
 mov bx,cs:kfHead
 shl bx,1
 mov ax,cs:kfQueue[bx]
 and word ptr [bp+6],0ffbfh
 pop bx
 pop bp
 iret
kf_peek_empty:
 or word ptr [bp+6],40h
 pop bx
 pop bp
 iret
kf_read:
 push bx
 call kf_available
 jc kf_read_go
 call kf_idle
 mov bx,cs:kfHead
 cmp bx,cs:kfTail
 jb kf_read_go
 ; Overrun limit reached: report Esc without consuming.
 mov ax,011bh
 pop bx
 iret
kf_read_go:
 mov bx,cs:kfHead
 shl bx,1
 mov ax,cs:kfQueue[bx]
 inc cs:kfHead
 mov cs:kfReady,0
 pop bx
 iret
kfhook endp

; Save the four planes of the current Mode 12h frame (test only).
kf_save_frame proc near
 push ax
 push bx
 push cx
 push dx
 push ds
 mov dx,3ceh
 in al,dx
 mov cs:kfGcIndex,al
 mov al,4
 out dx,al
 inc dx
 in al,dx
 mov cs:kfGc4,al
 mov ax,cs:kfShotNo
 mov bl,10
 div bl
 add ax,3030h
 mov byte ptr cs:kfShot+1,al
 mov byte ptr cs:kfShot+2,ah
 mov byte ptr cs:kfShot+3,'0'
kf_save_plane:
 mov dx,3ceh
 mov al,4
 mov ah,byte ptr cs:kfShot+3
 sub ah,'0'
 out dx,ax
 push cs
 pop ds
 mov dx,offset kfShot
 xor cx,cx
 mov ah,3ch
 int 21h
 jc kf_save_done
 mov bx,ax
 mov ax,0a000h
 mov ds,ax
 xor dx,dx
 mov cx,38400
 mov ah,40h
 int 21h
 mov ah,3eh
 int 21h
 inc byte ptr cs:kfShot+3
 cmp byte ptr cs:kfShot+3,'4'
 jb kf_save_plane
kf_save_done:
 inc cs:kfShotNo
 mov dx,3ceh
 mov al,4
 mov ah,cs:kfGc4
 out dx,ax
 mov al,cs:kfGcIndex
 out dx,al
 pop ds
 pop dx
 pop cx
 pop bx
 pop ax
 ret
kf_save_frame endp
