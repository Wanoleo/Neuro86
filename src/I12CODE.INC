i12_draw proc near
 mov d12ShellTitle,offset i12Title
 mov d12ShellSubtitle,offset i12Sub
 mov d12ShellFooter,offset i12Footer
 mov d12ShellNav,6
 call d12_shell
 jc i12_bad
 mov cx,552
 xor dx,dx
 mov bx,88
 mov bp,38
 mov al,1
 call c12_rect
 jc i12_bad
 mov si,offset i12Back
 mov cx,560
 mov dx,12
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov cx,144
 mov dx,88
 mov bx,232
 mov bp,208
 mov ax,0108h
 call c12_panel
 jc i12_bad
 mov cx,384
 mov dx,88
 mov bx,240
 mov bp,208
 mov ax,0108h
 call c12_panel
 jc i12_bad
 mov cx,144
 mov dx,304
 mov bx,480
 mov bp,120
 mov ax,0108h
 call c12_panel
 jc i12_bad
 ; Panel headings are shown in both states.
 mov si,offset i12InputHead
 mov cx,156
 mov dx,100
 mov bx,4
 mov al,15
 call c12_text
 jc i12_bad
 mov si,offset i12SumHead
 mov cx,396
 mov dx,100
 mov bx,4
 mov al,15
 call c12_text
 jc i12_bad
 mov si,offset i12UpdateHead
 mov cx,156
 mov dx,316
 mov bx,4
 mov al,15
 call c12_text
 jc i12_bad
 cmp lastUpdateValid,0
 jne i12_values
 mov si,offset i12Empty
 mov cx,160
 mov dx,140
 mov bx,1
 mov al,14
 call c12_text
 jc i12_bad
 mov si,offset i12EmptyHint
 mov cx,160
 mov dx,162
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov si,offset i12EmptySum
 mov cx,400
 mov dx,140
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov si,offset i12EmptyUpd
 mov cx,160
 mov dx,350
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 clc
 ret
i12_values:
 mov ax,lastRow
 shr ax,1
 mov i12Values,ax
 mov ax,lastRow
 and ax,1
 mov i12Values+2,ax
 mov ax,lastTarget
 mov i12Values+4,ax
 mov ax,lastPred
 mov i12Values+6,ax
 mov ax,lastDelta
 mov i12Values+8,ax
 mov i12Index,0
i12_input_loop:
 mov bx,i12Index
 shl bx,1
 mov si,i12Labels[bx]
 mov ax,i12Index
 mov bx,28
 mul bx
 add ax,132
 mov dx,ax
 mov cx,160
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov bx,i12Index
 shl bx,1
 mov ax,i12Values[bx]
 mov cx,290
 mov bx,0f02h
 call c12_number
 jc i12_bad
 inc i12Index
 cmp i12Index,5
 jb i12_input_loop
 mov ax,lastBefore+4
 mov i12Parts,ax
 mov ax,lastPart
 sub ax,lastBefore+4
 mov i12Parts+2,ax
 mov ax,word ptr updateScore
 sub ax,lastPart
 mov i12Parts+4,ax
 mov ax,word ptr updateScore
 mov i12Parts+6,ax
 mov si,offset i12Bias
 mov cx,400
 mov dx,132
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov si,offset i12Product1
 mov cx,400
 mov dx,166
 call c12_text
 jc i12_bad
 mov si,offset i12Product2
 mov cx,400
 mov dx,200
 call c12_text
 jc i12_bad
 mov si,offset i12Sum
 mov cx,400
 mov dx,234
 call c12_text
 jc i12_bad
 mov i12Index,0
i12_sum_loop:
 mov ax,i12Index
 mov bx,34
 mul bx
 add ax,132
 mov dx,ax
 mov bx,i12Index
 shl bx,1
 mov ax,i12Parts[bx]
 mov cx,520
 mov di,word ptr updateScore+2
 cmp i12Index,3
 je i12_sum_wide
 mov bx,0f02h
 call c12_number
 jc i12_bad
 jmp i12_sum_next
i12_sum_wide:
 mov bx,0f02h
 call c12_wide
 jc i12_bad
i12_sum_next:
 inc i12Index
 cmp i12Index,4
 jb i12_sum_loop
 ; Aligned table: columns W1, W2, Bias; rows before, after and change.
 mov si,offset i12X1W
 mov cx,280
 mov dx,338
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov si,offset i12X2W
 mov cx,360
 mov dx,338
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov si,offset i12Bias
 mov cx,440
 mov dx,338
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov si,offset i12BeforeLbl
 mov cx,160
 mov dx,360
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov si,offset i12AfterLbl
 mov cx,160
 mov dx,382
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov si,offset i12DeltaLbl
 mov cx,160
 mov dx,404
 mov bx,1
 mov al,7
 call c12_text
 jc i12_bad
 mov i12Index,0
i12_param_loop:
 mov ax,i12Index
 mov bx,80
 mul bx
 add ax,280
 mov cx,ax
 mov bx,i12Index
 shl bx,1
 mov ax,lastBefore[bx]
 mov dx,360
 push bx
 mov bx,0f01h
 call c12_number
 pop bx
 jc i12_bad
 mov ax,lastAfter[bx]
 mov dx,382
 push bx
 cmp ax,lastBefore[bx]
 mov bx,0f01h
 je i12_after_col
 mov bh,0ah
i12_after_col:
 call c12_number
 pop bx
 jc i12_bad
 mov ax,lastAfter[bx]
 sub ax,lastBefore[bx]
 mov dx,404
 mov bx,0701h
 or ax,ax
 jz i12_delta_col
 mov bh,0bh
i12_delta_col:
 call c12_number
 jc i12_bad
 inc i12Index
 cmp i12Index,3
 jb i12_param_loop
 clc
 ret
i12_bad:
 stc
 ret
i12_draw endp
i12_run proc near
 mov d12Repaint,0
 call i12_draw
 jc i12_run_bad
 ; Reuse the tested shared modal input and mouse-release loop.
 jmp a12_wait_entry
i12_run_bad:
 stc
 ret
i12_run endp
