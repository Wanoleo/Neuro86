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
 mov dx,101
 mov bx,4
 mov al,15
 call c12_text
 jc f12_bad
 cmp valid,1
 jne f12_empty
 mov bx,gate
 shl bx,1
 mov si,gateNames[bx]
 mov cx,160
 mov dx,130
 mov bx,4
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
 mov bx,0f01h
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
 mov al,10
 cmp miss,0
 je f12_status
 mov al,14
 mov si,offset a12Capped
 cmp loaded,0
 jne f12_status
 mov dx,epoch
 cmp dx,limit
 jae f12_status
 mov si,offset a12Paused
f12_status:
 mov cx,464
 mov dx,132
 mov bx,1
 call c12_text
 jc f12_bad
 mov si,offset g12W1
 mov cx,160
 mov dx,158
 mov bx,1
 mov al,7
 call c12_text
 jc f12_bad
 mov ax,w1
 mov cx,192
 mov dx,158
 mov bx,0f01h
 call c12_number
 jc f12_bad
 mov si,offset g12W2
 mov cx,280
 mov dx,158
 mov bx,1
 mov al,7
 call c12_text
 jc f12_bad
 mov ax,w2
 mov cx,312
 mov dx,158
 mov bx,0f01h
 call c12_number
 jc f12_bad
 mov si,offset g12Bias
 mov cx,400
 mov dx,158
 mov bx,1
 mov al,7
 call c12_text
 jc f12_bad
 mov ax,bias
 mov cx,448
 mov dx,158
 mov bx,0f01h
 call c12_number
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
 mov si,offset f12StoreHead
 mov cx,160
 mov dx,205
 mov bx,4
 mov al,15
 call c12_text
 jc f12_bad
 mov si,offset f12FileLbl
 mov cx,160
 mov dx,232
 mov bx,1
 mov al,7
 call c12_text
 jc f12_bad
 mov si,offset f12Path
 mov cx,264
 mov dx,232
 mov bx,1
 mov al,15
 call c12_text
 jc f12_bad
 mov si,offset f12BakLbl
 mov cx,160
 mov dx,254
 mov bx,1
 mov al,7
 call c12_text
 jc f12_bad
 mov si,offset f12BakPath
 mov cx,264
 mov dx,254
 mov bx,1
 mov al,15
 call c12_text
 jc f12_bad
 mov si,offset f12FmtLbl
 mov cx,160
 mov dx,276
 mov bx,1
 mov al,7
 call c12_text
 jc f12_bad
 mov si,offset f12Format
 mov cx,264
 mov dx,276
 mov bx,1
 mov al,15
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
 mov al,10
 cmp si,offset f12Saved
 je f12_notice
 cmp si,offset f12Loaded
 je f12_notice
 mov al,12
 cmp si,offset f12Error
 je f12_notice
 mov al,14
f12_notice:
 mov cx,152
 mov dx,360
 mov bx,1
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
 mov d12Repaint,0
 call f12_draw
 jc f12_run_bad
f12_poll:
 call ui_wait
 cmp uiType,2
 jne f12_event
 call d12_nav_hit
 jc f12_sidebar_return
 call f12_hit
 jnc f12_poll
f12_event:
 cmp al,27
 je f12_exit
 or al,20h
 cmp al,'s'
 je f12_save
 cmp al,'l'
 je f12_load
 jmp f12_poll
f12_save:
 cmp valid,1
 jne f12_no_model
 cmp epoch,0
 jne f12_prepare
 ; Typed parameters with no trained epoch: the file format requires
 ; epoch 1..100, so ask for one Step first instead of writing a file
 ; that load would reject.
 mov f12Notice,offset f12NeedEpoch
 jmp f12_redraw
f12_no_model:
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
f12_confirm_wait:
 call ui_wait
 cmp uiType,2
 jne f12_confirm_event
 call f12_confirm_hit
 jnc f12_confirm_wait
f12_confirm_event:
 cmp al,13
 je f12_confirmed
 cmp al,27
 je f12_redraw
 or al,20h
 cmp al,'n'
 je f12_redraw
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
 mov dg12Stopped,0
 mov f12Notice,offset f12Loaded
 jmp f12_redraw
f12_problem:
 mov f12Notice,offset f12Error
 jmp f12_redraw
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
