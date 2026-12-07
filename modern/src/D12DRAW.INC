; Internal dashboard render. All geometry is in 640x480 pixels.
; CF=1 if a graphics component rejects an internal request.
d12_draw proc near
 mov d12ShellTitle,offset d12Title
 mov d12ShellSubtitle,offset d12Subtitle
 mov d12ShellFooter,offset d12Footer
 mov d12ShellNav,0
 call d12_shell
 jc d12_draw_bad
 ; Three architecture descriptors.
 mov d12Card,0
d12_meta_loop:
 mov ax,d12Card
 mov bx,160
 mul bx
 add ax,144
 mov d12X,ax
 mov cx,ax
 mov dx,96
 mov bx,144
 mov bp,48
 mov al,8
 call c12_rect
 jc d12_draw_bad
 mov cx,d12X
 add cx,1
 mov dx,97
 mov bx,142
 mov bp,46
 mov al,1
 call c12_rect
 jc d12_draw_bad
 mov bx,d12Card
 shl bx,1
 mov si,d12MetaHeads[bx]
 mov cx,d12X
 add cx,8
 mov dx,104
 mov bx,1
 mov al,7
 call c12_text
 jc d12_draw_bad
 mov bx,d12Card
 shl bx,1
 mov si,d12MetaValues[bx]
 mov cx,d12X
 add cx,8
 mov dx,120
 mov bx,2
 mov al,15
 call c12_text
 jc d12_draw_bad
 inc d12Card
 cmp d12Card,3
 jb d12_meta_loop
 mov d12Card,0
d12_card_loop:
 call d12_draw_card
 jc d12_draw_bad
 inc d12Card
 cmp d12Card,6
 jb d12_card_loop
 clc
 ret
d12_draw_bad:
 stc
 ret
d12_draw endp
; Render exactly the selected card index stored in d12Card.
d12_draw_card proc near
mov ax,d12Card
 and ax,1
 mov bx,248
 mul bx
 add ax,144
 mov d12X,ax
 mov ax,d12Card
 shr ax,1
 mov bx,88
 mul bx
 add ax,160
 mov d12Y,ax
 mov cx,d12X
 mov dx,d12Y
 mov bx,232
 mov bp,76
 mov al,8
 mov si,d12Card
 cmp si,d12Focus
 jne d12_card_border
 mov al,11
d12_card_border:
 call c12_rect
 jc d12_card_bad
 mov cx,d12X
 inc cx
 mov dx,d12Y
 inc dx
 mov bx,230
 mov bp,74
 mov al,1
 mov si,d12Card
 cmp si,d12Focus
 jne d12_card_inside
 mov al,3
d12_card_inside:
 call c12_rect
 jc d12_card_bad
 mov cx,d12X
 add cx,12
 mov dx,d12Y
 add dx,12
 mov bx,24
 mov bp,24
 mov al,9
 call c12_rect
 jc d12_card_bad
 call d12_icon
 jc d12_card_bad
 mov bx,d12Card
 shl bx,1
 mov si,d12Heads[bx]
 mov cx,d12X
 add cx,46
 mov dx,d12Y
 add dx,12
 mov bx,2
 mov al,15
 call c12_text
 jc d12_card_bad
 mov bx,d12Card
 shl bx,1
 mov si,d12Subs[bx]
 mov cx,d12X
 add cx,46
 mov dx,d12Y
 add dx,30
 mov bx,1
 mov al,7
 call c12_text
 jc d12_card_bad
 mov si,offset d12Open
 mov cx,d12X
 add cx,46
 mov dx,d12Y
 add dx,55
 mov bx,1
 mov al,11
 call c12_text
 jc d12_card_bad
 mov cx,d12X
 add cx,208
 mov dx,d12Y
 add dx,52
 mov bx,16
 mov bp,16
 mov al,8
 call c12_rect
 jc d12_card_bad
 inc cx
 inc dx
 mov bx,14
 mov bp,14
 mov al,0
 call c12_rect
 jc d12_card_bad
 mov bx,d12Card
 mov al,d12Keys[bx]
 and al,0dfh
 mov d12KeyText,al
 mov si,offset d12KeyText
 mov cx,d12X
 add cx,213
 mov dx,d12Y
 add dx,56
 mov bx,1
 mov al,7
 call c12_text
 jc d12_card_bad
 clc
 ret
d12_card_bad:
 stc
 ret
d12_draw_card endp
 ; Shared shell for dashboard and migrated module screens.
d12_shell proc near
; d12Repaint=1: an interaction on the same screen. The shell (header,
; rail, footer, titles) is unchanged, so it is not cleared or redrawn;
; the caller repaints only its own panels. Modals set d12Repaint=0.
 cmp d12Repaint,1
 jne d12_shell_full
 clc
 ret
d12_shell_full:
 mov ax,0
 mov bx,640
 xor cx,cx
 xor dx,dx
 mov bp,480
 call c12_rect
 jc d12_shell_bad
 ; Shared header, navigation rail and footer.
 mov ax,1
 mov bx,640
 xor cx,cx
 xor dx,dx
 mov bp,38
 call c12_rect
 jc d12_shell_bad
 mov ax,1
 mov bx,128
 xor cx,cx
 mov dx,38
 mov bp,418
 call c12_rect
 jc d12_shell_bad
 mov ax,1
 mov bx,640
 xor cx,cx
 mov dx,456
 mov bp,24
 call c12_rect
 jc d12_shell_bad
 mov si,offset d12Brand
 mov cx,12
 mov dx,12
 mov bx,2
 mov al,11
 call c12_text
 jc d12_shell_bad
 mov si,offset d12Ready
 mov cx,560
 mov dx,12
 mov bx,2
 mov al,10
 call c12_text
 jc d12_shell_bad
 mov si,d12ShellTitle
 mov cx,144
 mov dx,48
 mov bx,3
 mov al,15
 call c12_text
 jc d12_shell_bad
 mov si,d12ShellSubtitle
 mov cx,144
 mov dx,72
 mov bx,1
 mov al,7
 call c12_text
 jc d12_shell_bad
 mov si,d12ShellFooter
 mov cx,144
 mov dx,464
 mov bx,1
 mov al,7
 call c12_text
 jc d12_shell_bad
 ; Sidebar overview selection and module names.
 mov ax,3
 mov bx,112
 mov cx,8
 mov ax,d12ShellNav
 mov bx,28
 mul bx
 add ax,56
 mov dx,ax
 mov ax,3
 mov bx,112
 mov bp,24
 call c12_rect
 jc d12_shell_bad
 mov d12Card,0
d12_side_loop:
 mov bx,d12Card
 shl bx,1
 mov si,d12Side[bx]
 mov ax,d12Card
 mov bx,28
 mul bx
 add ax,64
 mov dx,ax
 mov cx,12
 mov bx,1
 mov al,7
 call c12_text
 jc d12_shell_bad
 inc d12Card
 cmp d12Card,8
 jb d12_side_loop
 mov si,offset d12HelpNav
 mov cx,12
 mov dx,400
 mov bx,0
 mov al,7
 call c12_text
 jc d12_shell_bad
 mov si,offset d12ExitNav
 mov cx,12
 mov dx,424
 mov bx,0
 mov al,7
 call c12_text
 jc d12_shell_bad
 clc
 ret
d12_shell_bad:
 stc
 ret
d12_shell endp
; AX=BIOS key. CF=1 and AL is a selected real module shortcut or Esc.
; CF=0 means no selection; arrow keys update the focused card.
d12_key proc near
 cmp al,27
 je d12_selected
 cmp al,13
 je d12_open_focus
 cmp ah,4bh
 je d12_left
 cmp ah,4dh
 je d12_right
 cmp ah,48h
 je d12_up
 cmp ah,50h
 je d12_down
 or al,20h
 cmp al,'g'
 je d12_selected
 cmp al,'p'
 je d12_selected
 cmp al,'d'
 je d12_selected
 cmp al,'t'
 je d12_selected
 cmp al,'i'
 je d12_selected
 cmp al,'f'
 je d12_selected
 cmp al,'h'
 je d12_selected
 cmp al,'?'
 je d12_selected
 clc
 ret
d12_open_focus:
 mov bx,d12Focus
 mov al,d12Keys[bx]
d12_selected:
 stc
 ret
d12_left:
 test d12Focus,1
 jz d12_no_selection
 dec d12Focus
 jmp d12_no_selection
d12_right:
 test d12Focus,1
 jnz d12_no_selection
 inc d12Focus
 jmp d12_no_selection
d12_up:
 cmp d12Focus,2
 jb d12_no_selection
 sub d12Focus,2
 jmp d12_no_selection
d12_down:
 cmp d12Focus,4
 jae d12_no_selection
 add d12Focus,2
d12_no_selection:
 clc
 ret
d12_key endp



; Replace the dashboard's READY indicator on interactive module screens.
d12_header_back proc near
 mov cx,552
 xor dx,dx
 mov bx,88
 mov bp,38
 mov al,1
 call c12_rect
 jc d12_header_bad
 mov si,offset d12HeaderBack
 mov cx,560
 mov dx,12
 mov bx,1
 mov al,7
 call c12_text
 ret
d12_header_bad:
 stc
 ret
d12_header_back endp
