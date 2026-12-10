q12_draw proc near
 mov d12ShellTitle,offset q12Title
 mov d12ShellSubtitle,offset q12Sub
 mov d12ShellFooter,offset q12Footer
 mov d12ShellNav,0
 call d12_shell
 jc q12_bad
 mov cx,552
 xor dx,dx
 mov bx,88
 mov bp,38
 mov al,1
 call c12_rect
 jc q12_bad
 mov si,offset q12Back
 mov cx,560
 mov dx,12
 mov bx,1
 mov al,7
 call c12_text
 jc q12_bad
 mov q12Panel,0
q12_panel_loop:
 mov ax,q12Panel
 and ax,1
 mov bx,240
 mul bx
 add ax,144
 mov q12X,ax
 mov ax,q12Panel
 shr ax,1
 mov bx,156
 mul bx
 add ax,88
 mov q12Y,ax
 mov cx,q12X
 mov dx,q12Y
 mov bx,232
 mov bp,148
 mov ax,0108h
 call c12_panel
 jc q12_bad
 mov bx,q12Panel
 shl bx,1
 mov si,q12Headings[bx]
 mov cx,q12X
 add cx,10
 mov dx,q12Y
 add dx,10
 mov bx,2
 mov al,11
 call c12_text
 jc q12_bad
 mov q12Line,0
q12_line_loop:
 mov ax,q12Panel
 shl ax,1
 shl ax,1
 add ax,q12Line
 cmp ax,14
 jae q12_panel_next
 mov bx,ax
 shl bx,1
 mov si,q12Lines[bx]
 mov cx,q12X
 add cx,10
 mov ax,q12Line
 mov bx,22
 mul bx
 add ax,q12Y
 add ax,38
 mov dx,ax
 xor bx,bx
 mov al,7
 call c12_text
 jc q12_bad
 inc q12Line
 cmp q12Line,4
 jb q12_line_loop
q12_panel_next:
 inc q12Panel
 cmp q12Panel,4
 jb q12_panel_loop
 clc
 ret
q12_bad:
 stc
 ret
q12_draw endp
q12_run proc near
 mov d12Repaint,0
 call q12_draw
 jc q12_run_bad
 jmp a12_wait_entry
q12_run_bad:
 stc
 ret
q12_run endp
