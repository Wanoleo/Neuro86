; CX,DX native coordinates -> CF=1 and AL real module shortcut on hit.
; Card rectangles are half-open and match d12_draw exactly.
d12_mouse_hit proc near
 xor bx,bx
 cmp cx,8
 jb d12_miss
 cmp cx,120
 jae d12_card_hit
 cmp dx,400
 jb d12_nav_rows
 cmp dx,416
 jb d12_nav_help
 cmp dx,424
 jb d12_miss
 cmp dx,440
 jae d12_miss
 mov al,27
 stc
 ret
d12_nav_help:
 mov al,'?'
 stc
 ret
d12_nav_rows:
 cmp dx,56
 jb d12_miss
 cmp dx,276
 jae d12_miss
 mov ax,dx
 sub ax,56
 xor dx,dx
 mov bx,28
 div bx
 cmp dx,24
 jae d12_miss
 mov bx,ax
 mov al,d12NavKeys[bx]
 or al,al
 jz d12_miss
 stc
 ret
d12_card_hit:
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
; Sidebar hit on a module screen. Preserve coordinates and BX on a miss.
; Return o for overview and x for the explicit exit confirmation.
d12_nav_hit proc near
 push bx
 push cx
 push dx
 cmp cx,8
 jb d12_nav_no
 cmp cx,120
 jae d12_nav_no
 cmp dx,56
 jb d12_nav_regular
 cmp dx,80
 jae d12_nav_regular
 mov al,'o'
 stc
 jmp d12_nav_done
d12_nav_regular:
 call d12_mouse_hit
 jnc d12_nav_done
 cmp al,27
 jne d12_nav_accept
 mov al,'x'
d12_nav_accept:
 stc
 jmp d12_nav_done
d12_nav_no:
 clc
d12_nav_done:
 pop dx
 pop cx
 pop bx
 ret
d12_nav_hit endp
; If the sidebar was clicked, wait for release, hide the cursor, and
; return its shortcut with CF set. Otherwise preserve the input coordinates.
d12_nav_click proc near
 call d12_nav_hit
 jnc d12_nav_click_miss
 push ax
d12_nav_click_release:
 mov ax,3
 int 33h
 test bx,1
 jnz d12_nav_click_release
 mov ax,2
 int 33h
 pop ax
 stc
 ret
d12_nav_click_miss:
 clc
 ret
d12_nav_click endp
; Modal screen input: return a BIOS key, or Esc for a released Back click.
d12_modal_key proc near
 cmp d12Mouse,0
 je d12_modal_poll
 mov ax,1
 int 33h
d12_modal_poll:
 mov ah,1
 int 16h
 jnz d12_modal_read
 cmp d12Mouse,0
 je d12_modal_poll
 mov ax,3
 int 33h
 test bx,1
 jz d12_modal_poll
 call a12_hit
 pushf
d12_modal_release:
 mov ax,3
 int 33h
 test bx,1
 jnz d12_modal_release
 popf
 jnc d12_modal_poll
 mov ax,2
 int 33h
 mov al,27
 ret
d12_modal_read:
 cmp d12Mouse,0
 je d12_modal_bios
 mov ax,2
 int 33h
d12_modal_bios:
 xor ah,ah
 int 16h
 ret
d12_modal_key endp
; Hit-test the visible exit confirmation buttons.
d12_exit_hit proc near
 cmp dx,244
 jb d12_exit_hit_no
 cmp dx,272
 jae d12_exit_hit_no
 cmp cx,216
 jb d12_exit_hit_no
 cmp cx,344
 jb d12_exit_hit_yes
 cmp cx,368
 jb d12_exit_hit_no
 cmp cx,496
 jae d12_exit_hit_no
 mov al,'n'
 stc
 ret
d12_exit_hit_yes:
 mov al,13
 stc
 ret
d12_exit_hit_no:
 clc
 ret
d12_exit_hit endp
; Draw the Mode 12 dashboard and return a selected real shortcut or Esc.
; CF indicates failure. This intermediate route hands modules to the
; existing Mode 13h dispatcher until their Mode 12h screens are migrated.
d12_run proc near
 mov graphical,1
 mov c12Active,1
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
 je d12_exit_prompt
 cmp al,'x'
 je d12_exit_prompt
 cmp al,'g'
 je d12_handle_gate
 cmp al,'p'
 je d12_handle_plot
 cmp al,'?'
 je d12_handle_help
 cmp al,'f'
 je d12_handle_files
 cmp al,'i'
 je d12_handle_inspector
 cmp al,'h'
 je d12_handle_heat
 cmp al,'t'
 je d12_handle_analytics
 cmp al,'d'
 jne d12_return
 call dg12_run
 jc d12_run_bad
 jmp d12_module_return
d12_handle_help:
 call q12_run
 jc d12_run_bad
 jmp d12_module_return
d12_handle_files:
 call f12_run
 jc d12_run_bad
 jmp d12_module_return
d12_handle_inspector:
 call i12_run
 jc d12_run_bad
 jmp d12_module_return
d12_handle_heat:
 call h12_run
 jc d12_run_bad
 jmp d12_module_return
d12_handle_analytics:
 call a12_run
 jc d12_run_bad
 jmp d12_module_return
d12_handle_plot:
 call p12_run
 jc d12_run_bad
 jmp d12_module_return
d12_handle_gate:
 cmp d12AutoExit,0
 je d12_open_gate
 mov cx,011bh
 mov ah,5
 int 16h
 or al,al
 jnz d12_run_bad
d12_open_gate:
 call g12_run
 jc d12_run_bad
 cmp d12AutoExit,0
 jne d12_confirm_exit
d12_module_return:
 cmp al,27
 je d12_redraw
 cmp al,'o'
 je d12_redraw
 jmp d12_choice
d12_exit_prompt:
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
 mov cx,216
 mov dx,244
 mov bx,128
 mov bp,28
 mov al,1
 mov si,offset d12ExitYes
 mov di,offset d12ExitEnter
 call c12_button
 jc d12_run_bad
 mov cx,368
 mov dx,244
 mov bx,128
 mov bp,28
 xor al,al
 mov si,offset d12ExitNo
 mov di,offset d12ExitCancel
 call c12_button
 jc d12_run_bad
 cmp d12Mouse,0
 je d12_confirm_key
 mov ax,1
 int 33h
d12_confirm_key:
 mov ah,1
 int 16h
 jnz d12_confirm_read
 cmp d12Mouse,0
 je d12_confirm_key
 mov ax,3
 int 33h
 test bx,1
 jz d12_confirm_key
 call d12_exit_hit
 pushf
 push ax
d12_confirm_release:
 mov ax,3
 int 33h
 test bx,1
 jnz d12_confirm_release
 pop ax
 popf
 jnc d12_confirm_key
 push ax
 mov ax,2
 int 33h
 pop ax
 jmp d12_confirm_event
d12_confirm_read:
 cmp d12Mouse,0
 je d12_confirm_bios
 mov ax,2
 int 33h
d12_confirm_bios:
 xor ah,ah
 int 16h
d12_confirm_event:
 cmp al,13
 je d12_confirm_exit
 cmp al,27
 je d12_redraw
 or al,20h
 cmp al,'n'
 je d12_redraw
 cmp d12Mouse,0
 je d12_confirm_key
 mov ax,1
 int 33h
 jmp d12_confirm_key
d12_confirm_exit:
 mov al,27
d12_return:
 push ax
 mov graphical,0
 mov c12Active,0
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
 mov graphical,0
 mov c12Active,0
 mov al,d12SavedMode
 xor ah,ah
 int 10h
 stc
 ret
d12_run endp






