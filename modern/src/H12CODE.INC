h12_draw proc near
 mov d12ShellTitle,offset h12Title
 mov d12ShellSubtitle,offset h12Sub
 mov d12ShellFooter,offset h12Footer
 mov d12ShellNav,5
 call d12_shell
 jc h12_bad
 mov cx,552
 xor dx,dx
 mov bx,88
 mov bp,38
 mov al,1
 call c12_rect
 jc h12_bad
 mov si,offset h12Back
 mov cx,560
 mov dx,12
 mov bx,1
 mov al,7
 call c12_text
 jc h12_bad
 mov cx,144
 mov dx,88
 mov bx,480
 mov bp,300
 mov ax,0108h
 call c12_panel
 jc h12_bad
 cmp dModel,1
 je h12_matrix
 mov si,offset h12Empty
 mov cx,168
 mov dx,144
 mov bx,2
 mov al,14
 call c12_text
 jc h12_bad
 clc
 ret
h12_matrix:
 mov si,offset h12Axes
 mov cx,168
 mov dx,100
 mov bx,1
 mov al,7
 call c12_text
 jc h12_bad
 mov h12Row,0
 mov h12Total,0
h12_row:
 mov ax,h12Row
 mov bx,22
 mul bx
 add ax,140
 mov h12Y,ax
 mov dx,ax
 mov cx,174
 mov ax,h12Row
 mov bx,0b01h
 call c12_number
 jc h12_bad
 mov h12Col,0
h12_col:
 mov ax,h12Col
 mov bx,24
 mul bx
 add ax,208
 mov h12X,ax
 cmp h12Row,0
 jne h12_skip_heading
 mov cx,ax
 mov dx,120
 mov ax,h12Col
 mov bx,0b01h
 call c12_number
 jc h12_bad
h12_skip_heading:
 mov ax,h12Row
 mov bx,10
 mul bx
 add ax,h12Col
 shl ax,1
 mov bx,ax
 mov ax,dMatrix[bx]
 mov h12Value,ax
 add h12Total,ax
 cmp ax,5
 jbe h12_colour
 mov ax,5
h12_colour:
 mov bx,ax
 mov al,h12Colors[bx]
 mov cx,h12X
 mov dx,h12Y
 mov bx,22
 mov bp,20
 call c12_rect
 jc h12_bad
 mov ax,h12Value
 mov cx,h12X
 add cx,7
 mov dx,h12Y
 add dx,6
 mov bx,0f01h
 call c12_number
 jc h12_bad
 inc h12Col
 cmp h12Col,10
 jb h12_col
 inc h12Row
 cmp h12Row,10
 jb h12_row
 mov si,offset h12Samples
 mov cx,464
 mov dx,154
 mov bx,1
 mov al,7
 call c12_text
 jc h12_bad
 mov ax,h12Total
 mov cx,536
 mov dx,154
 mov bx,0f02h
 call c12_number
 jc h12_bad
 mov ax,dCorrect
 mov bx,100
 mul bx
 cmp h12Total,0
 je h12_zero
 div h12Total
 jmp h12_rate
h12_zero:
 xor ax,ax
h12_rate:
 mov h12Rate,ax
 mov si,offset h12Accuracy
 mov cx,464
 mov dx,184
 mov bx,1
 mov al,7
 call c12_text
 jc h12_bad
 mov ax,h12Rate
 mov cx,554
 mov dx,184
 mov bx,0a02h
 call c12_number
 jc h12_bad
 mov si,offset h12Synthetic
 mov cx,168
 mov dx,364
 mov bx,1
 mov al,14
 call c12_text
 jc h12_bad
 clc
 ret
h12_bad:
 stc
 ret
h12_draw endp
h12_run proc near
 call h12_draw
 jc h12_run_bad
 ; Same back-control geometry and release behavior as analytics.
 cmp d12Mouse,0
 je h12_wait
 mov ax,1
 int 33h
h12_wait:
 mov ah,1
 int 16h
 jnz h12_key
 cmp d12Mouse,0
 je h12_wait
 mov ax,3
 int 33h
 test bx,1
 jz h12_wait
 call d12_nav_click
 jc h12_sidebar_return
 call a12_hit
 jnc h12_release_ignore
h12_release_exit:
 mov ax,3
 int 33h
 test bx,1
 jnz h12_release_exit
 mov ax,2
 int 33h
 mov al,27
 clc
 ret
h12_release_ignore:
 mov ax,3
 int 33h
 test bx,1
 jnz h12_release_ignore
 jmp h12_wait
h12_key:
 cmp d12Mouse,0
 je h12_key_read
 mov ax,2
 int 33h
h12_key_read:
 xor ah,ah
 int 16h
 cmp al,27
 je h12_exit
 cmp d12Mouse,0
 je h12_wait
 mov ax,1
 int 33h
 jmp h12_wait
h12_exit:
 clc
 ret
h12_sidebar_return:
 clc
 ret
h12_run_bad:
 stc
 ret
h12_run endp
