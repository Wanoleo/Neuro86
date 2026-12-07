a12_draw proc near
 mov d12ShellTitle,offset a12Title
 mov d12ShellSubtitle,offset a12Sub
 mov d12ShellFooter,offset a12Footer
 mov d12ShellNav,4
 call d12_shell
 jc a12_bad
 mov cx,552
 xor dx,dx
 mov bx,88
 mov bp,38
 mov al,1
 call c12_rect
 jc a12_bad
 mov si,offset a12Back
 mov cx,560
 mov dx,12
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov cx,144
 mov dx,88
 mov bx,480
 mov bp,300
 mov ax,0108h
 call c12_panel
 jc a12_bad
 cmp histCount,0
 jne a12_chart
 mov si,offset a12Empty
 mov cx,168
 mov dx,144
 mov bx,2
 mov al,14
 call c12_text
 jc a12_bad
 clc
 ret
a12_chart:
 mov si,offset a12Legend
 mov cx,168
 mov dx,104
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov si,offset a12Y4
 mov cx,150
 mov dx,130
 xor bx,bx
 mov al,7
 call c12_text
 jc a12_bad
 mov si,offset a12Y0
 mov cx,166
 mov dx,336
 xor bx,bx
 mov al,7
 call c12_text
 jc a12_bad
 mov c12LineX0,192
 mov c12LineX1,192
 mov c12LineY0,136
 mov c12LineY1,336
 mov al,7
 call c12_line
 jc a12_bad
 mov c12LineX0,192
 mov c12LineX1,584
 mov c12LineY0,336
 mov c12LineY1,336
 call c12_line
 jc a12_bad
 ; Loaded models do not contain previous history; label actual epoch bounds.
 mov ax,epoch
 sub ax,histCount
 inc ax
 mov a12StartEpoch,ax
 mov cx,192
 mov dx,350
 mov bx,0700h
 call c12_number
 jc a12_bad
 mov si,offset a12XAxis
 mov cx,372
 mov dx,350
 xor bx,bx
 mov al,7
 call c12_text
 jc a12_bad
 mov ax,epoch
 mov cx,568
 mov dx,350
 mov bx,0700h
 call c12_number
 jc a12_bad
 mov a12Series,0
a12_next_series:
 mov a12Index,0
a12_point:
 mov ax,a12Index
 mov bx,384
 mul bx
 mov bx,histCount
 dec bx
 jz a12_x_first
 div bx
a12_x_first:
 add ax,196
 mov a12X,ax
 mov bx,a12Index
 xor ax,ax
 cmp a12Series,0
 jne a12_accuracy
 mov al,histMiss[bx]
 mov bx,50
 mul bx
 jmp a12_y_value
a12_accuracy:
 mov al,histAcc[bx]
 shl ax,1
a12_y_value:
 mov dx,336
 sub dx,ax
 mov a12Y,dx
 cmp a12Index,0
 je a12_point_draw
 mov ax,a12PrevX
 mov c12LineX0,ax
 mov ax,a12PrevY
 mov c12LineY0,ax
 mov ax,a12X
 mov c12LineX1,ax
 mov ax,a12Y
 mov c12LineY1,ax
 mov al,14
 cmp a12Series,0
 je a12_line
 mov al,10
a12_line:
 call c12_line
 jc a12_bad
a12_point_draw:
 mov ax,a12X
 mov a12PrevX,ax
 mov c12LineX0,ax
 mov c12LineX1,ax
 mov ax,a12Y
 mov a12PrevY,ax
 mov c12LineY0,ax
 mov c12LineY1,ax
 mov al,14
 cmp a12Series,0
 je a12_dot
 mov al,10
a12_dot:
 call c12_line
 jc a12_bad
 inc a12Index
 mov ax,a12Index
 cmp ax,histCount
 jb a12_point
 inc a12Series
 cmp a12Series,2
 jb a12_next_series
 mov si,offset a12EpochLabel
 mov cx,168
 mov dx,408
 mov bx,2
 mov al,7
 call c12_text
 jc a12_bad
 mov ax,histCount
 mov cx,264
 mov dx,408
 mov bx,0f02h
 call c12_number
 jc a12_bad
 mov si,offset a12StatusLabel
 mov cx,344
 mov dx,408
 mov bx,2
 mov al,7
 call c12_text
 jc a12_bad
 mov si,offset a12Converged
 cmp miss,0
 je a12_status
 mov si,offset a12Capped
 cmp loaded,0
 jne a12_status
 mov ax,epoch
 cmp ax,limit
 jae a12_status
 mov si,offset a12Paused
a12_status:
 mov cx,420
 mov dx,408
 mov bx,2
 mov al,10
 call c12_text
 jc a12_bad
 clc
 ret
a12_bad:
 stc
 ret
a12_draw endp
; Return CF for a click in the header back control.
a12_hit proc near
 cmp cx,560
 jb a12_miss
 cmp cx,640
 jae a12_miss
 cmp dx,38
 jae a12_miss
 stc
 ret
a12_miss:
 clc
 ret
a12_hit endp
a12_run proc near
 call a12_draw
 jc a12_run_bad
a12_wait_entry:
 cmp d12Mouse,0
 je a12_wait
 mov ax,1
 int 33h
a12_wait:
 mov ah,1
 int 16h
 jnz a12_key
 cmp d12Mouse,0
 je a12_wait
 mov ax,3
 int 33h
 test bx,1
 jz a12_wait
 call d12_nav_click
 jc a12_sidebar_return
 call a12_hit
 jnc a12_release_ignored
a12_release_exit:
 mov ax,3
 int 33h
 test bx,1
 jnz a12_release_exit
 mov ax,2
 int 33h
 mov al,27
 clc
 ret
a12_release_ignored:
 mov ax,3
 int 33h
 test bx,1
 jnz a12_release_ignored
 jmp a12_wait
a12_key:
 cmp d12Mouse,0
 je a12_key_read
 mov ax,2
 int 33h
a12_key_read:
 xor ah,ah
 int 16h
 cmp al,27
 je a12_exit
 cmp d12Mouse,0
 je a12_wait
 mov ax,1
 int 33h
 jmp a12_wait
a12_exit:
 clc
 ret
a12_sidebar_return:
 clc
 ret
a12_run_bad:
 stc
 ret
a12_run endp

