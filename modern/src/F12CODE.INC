f12_draw proc near
 mov d12ShellTitle,offset f12Title
 mov d12ShellSubtitle,offset f12Sub
 mov d12ShellFooter,offset f12Footer
 mov d12ShellNav,7
 call d12_shell
 jc f12_bad
 mov cx,552
 xor dx,dx
 mov bx,88
 mov bp,38
 mov al,1
 call c12_rect
 jc f12_bad
 mov si,offset f12Back
 mov cx,560
 mov dx,12
 mov bx,1
 mov al,7
 call c12_text
 jc f12_bad
 mov cx,144
 mov dx,88
 mov bx,480
 mov bp,100
 mov ax,0108h
 call c12_panel
 jc f12_bad
 mov si,offset f12Head
 mov cx,160
 mov dx,102
 mov bx,2
 mov al,15
 call c12_text
 jc f12_bad
 cmp valid,1
 jne f12_empty
 mov bx,gate
 shl bx,1
 mov si,gateNames[bx]
 mov cx,160
 mov dx,132
 mov bx,2
 mov al,11
 call c12_text
 jc f12_bad
 mov si,offset f12Epoch
 mov cx,280
 mov dx,132
 mov bx,1
 mov al,7
 call c12_text
 jc f12_bad
 mov ax,epoch
 mov cx,336
 mov dx,132
 mov bx,0f02h
 call c12_number
 jc f12_bad
 mov si,offset f12Status
 mov cx,400
 mov dx,132
 mov bx,1
 mov al,7
 call c12_text
 jc f12_bad
 mov si,offset a12Converged
 cmp miss,0
 je f12_status
 mov si,offset a12Capped
 cmp loaded,0
 jne f12_status
 mov ax,epoch
 cmp ax,limit
 jae f12_status
 mov si,offset a12Paused
f12_status:
 mov cx,464
 mov dx,132
 mov bx,1
 mov al,10
 call c12_text
 jc f12_bad
 jmp f12_info
f12_empty:
 mov si,offset f12None
 mov cx,160
 mov dx,132
 mov bx,2
 mov al,14
 call c12_text
 jc f12_bad
f12_info:
 mov cx,144
 mov dx,196
 mov bx,480
 mov bp,100
 mov ax,0108h
 call c12_panel
 jc f12_bad
 mov si,offset f12Path
 mov cx,160
 mov dx,212
 mov bx,1
 mov al,7
 call c12_text
 jc f12_bad
 mov si,offset f12Format
 mov cx,160
 mov dx,236
 call c12_text
 jc f12_bad
 mov cx,144
 mov dx,312
 mov bx,160
 mov bp,32
 mov al,0
 mov si,offset f12Save
 mov di,offset f12S
 call c12_button
 jc f12_bad
 mov cx,320
 mov dx,312
 mov bx,160
 mov bp,32
 mov al,0
 mov si,offset f12Load
 mov di,offset f12L
 call c12_button
 jc f12_bad
 mov si,f12Notice
 or si,si
 jz f12_done
 mov cx,160
 mov dx,376
 mov bx,1
 mov al,14
 call c12_text
 jc f12_bad
f12_done:
 clc
 ret
f12_bad:
 stc
 ret
f12_draw endp
; Mouse target: AL S/L/E, CF if valid.
f12_hit proc near
 call a12_hit
 jnc f12_hit_buttons
 mov al,27
 stc
 ret
f12_hit_buttons:
 cmp dx,312
 jb f12_hit_none
 cmp dx,344
 jae f12_hit_none
 cmp cx,144
 jb f12_hit_none
 cmp cx,304
 jb f12_hit_save
 cmp cx,320
 jb f12_hit_none
 cmp cx,480
 jae f12_hit_none
 mov al,'l'
 stc
 ret
f12_hit_save:
 mov al,'s'
 stc
 ret
f12_hit_none:
 clc
 ret
f12_hit endp
f12_run proc near
 mov f12Notice,0
f12_redraw:
 call f12_draw
 jc f12_run_bad
 cmp d12Mouse,0
 je f12_poll
 mov ax,1
 int 33h
f12_poll:
 mov ah,1
 int 16h
 jnz f12_keyboard
 cmp d12Mouse,0
 je f12_poll
 mov ax,3
 int 33h
 test bx,1
 jz f12_poll
 call d12_nav_click
 jc f12_sidebar_return
 call f12_hit
 jnc f12_ignore_release
 push ax
f12_wait_release:
 mov ax,3
 int 33h
 test bx,1
 jnz f12_wait_release
 mov ax,2
 int 33h
 pop ax
 jmp f12_event
f12_ignore_release:
 mov ax,3
 int 33h
 test bx,1
 jnz f12_ignore_release
 jmp f12_poll
f12_keyboard:
 cmp d12Mouse,0
 je f12_read
 mov ax,2
 int 33h
f12_read:
 xor ah,ah
 int 16h
f12_event:
 cmp al,27
 je f12_exit
 or al,20h
 cmp al,'s'
 je f12_save
 cmp al,'l'
 je f12_load
 jmp f12_show_mouse
f12_save:
 cmp valid,1
 je f12_prepare
 mov f12Notice,offset f12NoSave
 jmp f12_redraw
f12_load:
f12_prepare:
 mov f12Action,al
 mov cx,184
 mov dx,144
 mov bx,400
 mov bp,160
 mov ax,010bh
 call c12_panel
 jc f12_run_bad
 mov si,offset f12AskSave
 cmp f12Action,'s'
 je f12_ask
 mov si,offset f12AskLoad
f12_ask:
 mov cx,200
 mov dx,176
 mov bx,2
 mov al,15
 call c12_text
 jc f12_run_bad
 mov si,offset f12Confirm
 mov cx,200
 mov dx,232
 mov bx,1
 mov al,7
 call c12_text
 jc f12_run_bad
 mov cx,200
 mov dx,256
 mov bx,160
 mov bp,32
 mov al,1
 mov si,offset f12Yes
 mov di,offset f12Enter
 call c12_button
 jc f12_run_bad
 mov cx,376
 mov dx,256
 mov bx,160
 mov bp,32
 mov al,0
 mov si,offset f12Cancel
 mov di,offset f12N
 call c12_button
 jc f12_run_bad
 cmp d12Mouse,0
 je f12_confirm_wait
 mov ax,1
 int 33h
f12_confirm_wait:
 mov ah,1
 int 16h
 jnz f12_confirm_key
 cmp d12Mouse,0
 je f12_confirm_wait
 mov ax,3
 int 33h
 test bx,1
 jz f12_confirm_wait
 call f12_confirm_hit
 jnc f12_confirm_ignore
 push ax
f12_confirm_release:
 mov ax,3
 int 33h
 test bx,1
 jnz f12_confirm_release
 mov ax,2
 int 33h
 pop ax
 jmp f12_confirm_event
f12_confirm_ignore:
 mov ax,3
 int 33h
 test bx,1
 jnz f12_confirm_ignore
 jmp f12_confirm_wait
f12_confirm_key:
 cmp d12Mouse,0
 je f12_confirm_read
 mov ax,2
 int 33h
f12_confirm_read:
 xor ah,ah
 int 16h
f12_confirm_event:
 cmp al,13
 je f12_confirmed
 cmp al,27
 je f12_redraw
 or al,20h
 cmp al,'n'
 je f12_redraw
 cmp d12Mouse,0
 je f12_confirm_wait
 mov ax,1
 int 33h
 jmp f12_confirm_wait
f12_confirmed:
 cmp f12Action,'l'
 je f12_do_load
 call save_model
 jc f12_problem
 mov f12Notice,offset f12Saved
 jmp f12_redraw
f12_do_load:
 call load_model
 jc f12_problem
 mov f12Notice,offset f12Loaded
 jmp f12_redraw
f12_problem:
 mov f12Notice,offset f12Error
 jmp f12_redraw
f12_show_mouse:
 cmp d12Mouse,0
 je f12_poll
 mov ax,1
 int 33h
 jmp f12_poll
f12_exit:
 clc
 ret
f12_sidebar_return:
 clc
 ret
f12_run_bad:
 stc
 ret
f12_run endp
; Confirmation-dialog buttons use the same half-open coordinates as drawing.
f12_confirm_hit proc near
 cmp dx,256
 jb f12_confirm_miss
 cmp dx,288
 jae f12_confirm_miss
 cmp cx,200
 jb f12_confirm_miss
 cmp cx,360
 jb f12_confirm_yes
 cmp cx,376
 jb f12_confirm_miss
 cmp cx,536
 jae f12_confirm_miss
 mov al,'n'
 stc
 ret
f12_confirm_yes:
 mov al,13
 stc
 ret
f12_confirm_miss:
 clc
 ret
f12_confirm_hit endp
