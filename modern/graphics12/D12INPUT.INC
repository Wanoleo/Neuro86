; CX,DX native coordinates -> CF=1 and AL real module shortcut on hit.
; Card rectangles are half-open and match d12_draw exactly.
d12_mouse_hit proc near
 xor bx,bx
 cmp cx,144
 jb d12_miss
 cmp cx,376
 jb d12_mouse_column
 cmp cx,392
 jb d12_miss
 cmp cx,624
 jae d12_miss
 inc bx
d12_mouse_column:
 cmp dx,160
 jb d12_miss
 cmp dx,236
 jb d12_mouse_accept
 cmp dx,248
 jb d12_miss
 cmp dx,324
 jb d12_mouse_row1
 cmp dx,336
 jb d12_miss
 cmp dx,412
 jae d12_miss
 add bx,4
 jmp d12_mouse_accept
d12_mouse_row1:
 add bx,2
d12_mouse_accept:
 mov d12Focus,bx
 mov al,d12Keys[bx]
 stc
 ret
d12_miss:
 clc
 ret
d12_mouse_hit endp
; Draw the Mode 12 dashboard and return a selected real shortcut or Esc.
; CF indicates failure. This intermediate route hands modules to the
; existing Mode 13h dispatcher until their Mode 12h screens are migrated.
d12_run proc near
 mov ah,0fh
 int 10h
 and al,7fh
 mov d12SavedMode,al
 mov ax,12h
 int 10h
 mov ah,0fh
 int 10h
 cmp al,12h
 jne d12_run_bad
 call c12_palette
 mov d12Focus,0
 mov d12Mouse,0
 mov d12Held,0
 push es
 mov ax,3533h
 int 21h
 mov ax,es
 or ax,bx
 pop es
 jz d12_redraw
 xor ax,ax
 int 33h
 or ax,ax
 jz d12_redraw
 mov d12Mouse,1
 mov ax,7
 xor cx,cx
 mov dx,639
 int 33h
 mov ax,8
 xor cx,cx
 mov dx,479
 int 33h
d12_redraw:
 call d12_draw
 jc d12_run_bad
 cmp d12Mouse,0
 je d12_bios_read
 mov ax,1
 int 33h
d12_poll:
 mov ah,1
 int 16h
 jnz d12_keyboard
 mov ax,3
 int 33h
 test bx,1
 jnz d12_mouse_press
 mov d12Held,0
 jmp d12_poll
d12_mouse_press:
 cmp d12Held,0
 jne d12_poll
 mov d12Held,1
 call d12_mouse_hit
 jnc d12_poll
 push ax
d12_wait_release:
 mov ax,3
 int 33h
 test bx,1
 jnz d12_wait_release
 mov d12Held,0
 mov ax,2
 int 33h
 pop ax
 jmp d12_choice
d12_keyboard:
 mov ax,2
 int 33h
d12_bios_read:
 xor ah,ah
 int 16h
 mov bx,d12Focus
 mov d12OldFocus,bx
 call d12_key
 jc d12_choice
 mov ax,d12Focus
 cmp ax,d12OldFocus
 je d12_wait_again
 mov bx,d12OldFocus
 mov d12Card,bx
 call d12_draw_card
 jc d12_run_bad
 mov bx,d12Focus
 mov d12Card,bx
 call d12_draw_card
 jc d12_run_bad
d12_wait_again:
 cmp d12Mouse,0
 je d12_bios_read
 mov ax,1
 int 33h
 jmp d12_poll
d12_choice:
 cmp al,27
 jne d12_return
 ; Explicit exit confirmation; N or Esc cancels.
 mov ax,11
 mov bx,320
 mov cx,200
 mov dx,184
 mov bp,96
 call c12_rect
 jc d12_run_bad
 mov ax,1
 mov bx,318
 mov cx,201
 mov dx,185
 mov bp,94
 call c12_rect
 jc d12_run_bad
 mov si,offset d12Confirm
 mov cx,216
 mov dx,216
 mov bx,2
 mov al,15
 call c12_text
 jc d12_run_bad
d12_confirm_key:
 xor ah,ah
 int 16h
 cmp al,13
 je d12_confirm_exit
 cmp al,27
 je d12_redraw
 or al,20h
 cmp al,'n'
 je d12_redraw
 jmp d12_confirm_key
d12_confirm_exit:
 mov al,27
d12_return:
 push ax
 mov al,d12SavedMode
 xor ah,ah
 int 10h
 mov ah,0fh
 int 10h
 and al,7fh
 cmp al,d12SavedMode
 jne d12_restore_bad
 pop ax
 clc
 ret
d12_restore_bad:
 pop ax
d12_run_bad:
 mov al,d12SavedMode
 xor ah,ah
 int 10h
 stc
 ret
d12_run endp

