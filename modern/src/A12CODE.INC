; Learning analytics (candidate 05). Two charts share the epoch axis and
; each has its own scale: accuracy 0..100 % (1 px per %, y 120..220) and
; mistakes 0..4 per epoch (25 px per mistake, y 252..352). Points come
; from the real gate history (histAcc, histMiss, histCount).
a12_draw proc near
 mov d12ShellTitle,offset a12Title
 mov d12ShellSubtitle,offset a12Sub
 mov d12ShellFooter,offset a12Footer
 mov d12ShellNav,4
 call d12_shell
 jc a12_bad
 call d12_header_back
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
 mov dx,140
 mov bx,1
 mov al,14
 call c12_text
 jc a12_bad
 mov si,offset a12EmptyHint
 mov cx,168
 mov dx,162
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 clc
 ret
a12_chart:
 mov cx,160
 mov dx,103
 mov bx,10
 mov bp,3
 mov al,10
 call c12_rect
 jc a12_bad
 mov si,offset a12AccHead
 mov cx,176
 mov dx,97
 mov bx,1
 mov al,15
 call c12_text
 jc a12_bad
 mov cx,160
 mov dx,235
 mov bx,10
 mov bp,3
 mov al,14
 call c12_rect
 jc a12_bad
 mov si,offset a12MissHead
 mov cx,176
 mov dx,229
 mov bx,1
 mov al,15
 call c12_text
 jc a12_bad
 mov c12LineX0,200
 mov c12LineY0,120
 mov c12LineX1,600
 mov c12LineY1,120
 mov al,8
 call c12_line
 jc a12_bad
 mov si,offset a12T100
 mov cx,168
 mov dx,115
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov c12LineX0,200
 mov c12LineY0,170
 mov c12LineX1,600
 mov c12LineY1,170
 mov al,8
 call c12_line
 jc a12_bad
 mov si,offset a12T50
 mov cx,176
 mov dx,165
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov c12LineX0,200
 mov c12LineY0,220
 mov c12LineX1,600
 mov c12LineY1,220
 mov al,7
 call c12_line
 jc a12_bad
 mov si,offset a12Y0
 mov cx,184
 mov dx,215
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov c12LineX0,200
 mov c12LineY0,252
 mov c12LineX1,600
 mov c12LineY1,252
 mov al,8
 call c12_line
 jc a12_bad
 mov si,offset a12M4
 mov cx,184
 mov dx,247
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov c12LineX0,200
 mov c12LineY0,277
 mov c12LineX1,600
 mov c12LineY1,277
 mov al,8
 call c12_line
 jc a12_bad
 mov si,offset a12M3
 mov cx,184
 mov dx,272
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov c12LineX0,200
 mov c12LineY0,302
 mov c12LineX1,600
 mov c12LineY1,302
 mov al,8
 call c12_line
 jc a12_bad
 mov si,offset a12M2
 mov cx,184
 mov dx,297
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov c12LineX0,200
 mov c12LineY0,327
 mov c12LineX1,600
 mov c12LineY1,327
 mov al,8
 call c12_line
 jc a12_bad
 mov si,offset a12M1
 mov cx,184
 mov dx,322
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov c12LineX0,200
 mov c12LineY0,352
 mov c12LineX1,600
 mov c12LineY1,352
 mov al,7
 call c12_line
 jc a12_bad
 mov si,offset a12M0
 mov cx,184
 mov dx,347
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov c12LineX0,200
 mov c12LineY0,120
 mov c12LineX1,200
 mov c12LineY1,220
 mov al,7
 call c12_line
 jc a12_bad
 mov c12LineX0,200
 mov c12LineY0,252
 mov c12LineX1,200
 mov c12LineY1,352
 mov al,7
 call c12_line
 jc a12_bad
 ; Epoch axis: first and last recorded epoch (loaded models have no history).
 mov ax,epoch
 sub ax,histCount
 inc ax
 mov a12StartEpoch,ax
 mov cx,196
 mov dx,362
 mov bx,0701h
 call c12_number
 jc a12_bad
 mov si,offset a12XAxis
 mov cx,380
 mov dx,362
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov ax,epoch
 mov cx,576
 mov dx,362
 mov bx,0701h
 call c12_number
 jc a12_bad
; Series 0 = accuracy, 1 = mistakes.
 mov a12Series,0
a12_next_series:
 mov a12Index,0
a12_point:
 mov ax,a12Index
 mov bx,400
 mul bx
 mov bx,histCount
 dec bx
 jz a12_x_first
 div bx
a12_x_first:
 add ax,200
 mov a12X,ax
 mov bx,a12Index
 xor ax,ax
 cmp a12Series,0
 jne a12_mistakes
 mov al,histAcc[bx]
 cmp ax,100
 jbe a12_acc_ok
 mov ax,100
a12_acc_ok:
 mov dx,220
 jmp a12_y_value
a12_mistakes:
 mov al,histMiss[bx]
 cmp ax,4
 jbe a12_miss_ok
 mov ax,4
a12_miss_ok:
 mov bx,25
 mul bx
 mov dx,352
a12_y_value:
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
 mov al,10
 cmp a12Series,0
 je a12_line
 mov al,14
a12_line:
 call c12_line
 jc a12_bad
a12_point_draw:
 mov ax,a12X
 mov a12PrevX,ax
 mov ax,a12Y
 mov a12PrevY,ax
 ; 3x3 markers while points are at least 10 px apart.
 cmp histCount,40
 ja a12_point_next
 mov cx,a12X
 dec cx
 mov dx,a12Y
 dec dx
 mov bx,3
 mov bp,3
 mov al,10
 cmp a12Series,0
 je a12_marker
 mov al,14
a12_marker:
 call c12_rect
 jc a12_bad
a12_point_next:
 inc a12Index
 mov ax,a12Index
 cmp ax,histCount
 jb a12_point
 inc a12Series
 cmp a12Series,2
 jb a12_next_series
 mov si,offset a12EpochLabel
 mov cx,152
 mov dx,404
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov ax,histCount
 mov cx,240
 mov dx,404
 mov bx,0F01h
 call c12_number
 jc a12_bad
 mov si,offset a12FinalLabel
 mov cx,296
 mov dx,404
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov bx,histCount
 dec bx
 xor ax,ax
 mov al,histAcc[bx]
 mov cx,400
 mov dx,404
 mov bx,0F01h
 call c12_number
 jc a12_bad
 mov si,offset a12StatusLabel
 mov cx,456
 mov dx,404
 mov bx,1
 mov al,7
 call c12_text
 jc a12_bad
 mov si,offset a12Converged
 mov al,10
 cmp miss,0
 je a12_status
 mov al,14
 mov si,offset a12Capped
 cmp loaded,0
 jne a12_status
 mov dx,epoch
 cmp dx,limit
 jae a12_status
 mov si,offset a12Paused
a12_status:
 mov cx,520
 mov dx,404
 mov bx,1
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
 mov d12Repaint,0
 call a12_draw
 jc a12_run_bad
a12_wait_entry:
 ; Shared by analytics, heatmap, inspector and help: Esc or the header
 ; Back control returns; a sidebar click returns its shortcut.
 call ui_wait
 cmp uiType,2
 jne a12_key
 call d12_nav_hit
 jc a12_sidebar_return
 call a12_hit
 jnc a12_wait_entry
 mov al,27
 clc
 ret
a12_key:
 cmp al,27
 jne a12_wait_entry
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

