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
 mov uiCursor,0
 call ui_flush_mouse
d12_redraw:
 mov d12Repaint,0
 call ui_cursor_hide
 call d12_draw
 jc d12_run_bad
d12_wait_again:
 call ui_wait
 cmp uiType,2
 jne d12_key_event
 call d12_mouse_hit
 jnc d12_wait_again
 jmp d12_choice
d12_key_event:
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
 jmp d12_wait_again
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
d12_confirm_key:
 call ui_wait
 cmp uiType,2
 jne d12_confirm_event
 call d12_exit_hit
 jnc d12_confirm_key
d12_confirm_event:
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






; ---------------------------------------------------------------------
; Shared Mode 12h input layer. Every screen waits for input through
; ui_wait, so all screens get the same press/release, held-key, cursor
; and cancellation behaviour.
;
; Cursor: the INT 33h driver keeps a hide counter. ui_cursor_show and
; ui_cursor_hide only call the driver when the state changes, so the
; counter never drifts and the pointer cannot disappear. The pointer is
; shown only inside ui_wait; all drawing happens with it hidden.
;
; Mouse: presses are latched with INT 33h function 5 (press count and
; position since the last call), so a click shorter than one redraw is
; never lost and a held button produces exactly one click. The click is
; reported after the button is released.
;
; Held keys: a key that triggers an action arms uiHoldScan. Further
; copies of that key (BIOS typematic repeats) are discarded while the
; keyboard status port still reports the key down; the key's release
; (break code) clears the hold. Arrows, Backspace and +/- keep their
; repeat. Reading port 60h is a read-only status read.
; ---------------------------------------------------------------------
ui_cursor_show proc near
 cmp d12Mouse,0
 je ui_show_done
 cmp uiCursor,1
 je ui_show_done
 push ax
 mov ax,1
 int 33h
 pop ax
 mov uiCursor,1
ui_show_done:
 ret
ui_cursor_show endp

ui_cursor_hide proc near
 cmp d12Mouse,0
 je ui_hide_done
 cmp uiCursor,0
 je ui_hide_done
 push ax
 mov ax,2
 int 33h
 pop ax
 mov uiCursor,0
ui_hide_done:
 ret
ui_cursor_hide endp

; Discard latched mouse presses. Preserves all registers.
ui_flush_mouse proc near
 mov uiPending,0
 cmp d12Mouse,0
 je ui_flush_mouse_done
 push ax
 push bx
 push cx
 push dx
 mov ax,5
 xor bx,bx
 int 33h
 pop dx
 pop cx
 pop bx
 pop ax
ui_flush_mouse_done:
 ret
ui_flush_mouse endp

; Discard every buffered key and latched click after a long operation
; (training). Keys typed or repeated during the operation never replay.
; The key that started the operation stays
; held-suppressed until released (ui_wait armed it). Preserves all
; registers except flags.
ui_settle proc near
 push ax
ui_settle_keys:
 mov ah,1
 int 16h
 jz ui_settle_mouse
 xor ah,ah
 int 16h
 jmp ui_settle_keys
ui_settle_mouse:
 call ui_flush_mouse
 pop ax
 ret
ui_settle endp

; Clear the held-key state when the status port shows the key released.
ui_hold_poll proc near
 cmp uiHoldScan,0
 je ui_hold_poll_done
 push ax
 in al,60h
 test al,80h
 jz ui_hold_poll_keep
 and al,7fh
 cmp al,uiHoldScan
 jne ui_hold_poll_keep
 mov uiHoldScan,0
ui_hold_poll_keep:
 pop ax
ui_hold_poll_done:
 ret
ui_hold_poll endp

; Wait for the next event with the pointer visible.
; uiType=1: AX = BIOS key (AH scan, AL ASCII).
; uiType=2: CX,DX = position of a completed left click.
; Returns with the pointer hidden. Preserves BX, SI, DI, BP.
ui_wait proc near
 push bx
 call ui_cursor_show
ui_wait_loop:
 call ui_hold_poll
 cmp uiPending,0
 jne ui_wait_pending
 mov ah,1
 int 16h
ui_wait_peeked:
 jnz ui_wait_key
 cmp d12Mouse,0
 je ui_wait_loop
 mov ax,5
 xor bx,bx
 int 33h
ui_wait_mouse_polled:
 or bx,bx
 jz ui_wait_loop
 mov uiPending,bx
 mov uiClickX,cx
 mov uiClickY,dx
ui_wait_pending:
 dec uiPending
ui_wait_release:
 mov ax,3
 int 33h
 test bx,1
 jnz ui_wait_release
 call ui_cursor_hide
 mov uiType,2
 mov cx,uiClickX
 mov dx,uiClickY
 pop bx
 ret
ui_wait_key:
 xor ah,ah
 int 16h
 or ah,ah
 jz ui_wait_accept
 cmp ah,uiHoldScan
 jne ui_wait_new
 push ax
 in al,60h
 cmp al,uiHoldScan
 pop ax
 je ui_wait_loop
ui_wait_new:
 mov uiHoldScan,0
 cmp ah,48h
 je ui_wait_accept
 cmp ah,4bh
 je ui_wait_accept
 cmp ah,4dh
 je ui_wait_accept
 cmp ah,50h
 je ui_wait_accept
 cmp ah,0eh
 je ui_wait_accept
 cmp ah,0ch
 je ui_wait_accept
 cmp ah,0dh
 je ui_wait_accept
 cmp ah,4ah
 je ui_wait_accept
 cmp ah,4eh
 je ui_wait_accept
 mov uiHoldScan,ah
ui_wait_accept:
 call ui_cursor_hide
 mov uiType,1
 pop bx
 ret
ui_wait endp

; Called by the trainers between epochs. CF=1 and uiCancel=1 when Esc
; was pressed; any other key typed during training is discarded.
; Preserves all registers.
ui_poll_cancel proc near
 push ax
ui_poll_cancel_next:
 mov ah,1
 int 16h
 jz ui_poll_cancel_none
 xor ah,ah
 int 16h
 cmp al,27
 jne ui_poll_cancel_next
 mov uiCancel,1
 pop ax
 stc
 ret
ui_poll_cancel_none:
 pop ax
 clc
 ret
ui_poll_cancel endp

; Modal screens: return AL = key, or Esc for a click on the header Back
; control. Clicks elsewhere are ignored.
d12_modal_key proc near
 call ui_wait
 cmp uiType,2
 jne d12_modal_done
 call a12_hit
 jnc d12_modal_key
 mov ax,011bh
d12_modal_done:
 ret
d12_modal_key endp
; ---------------------------------------------------------------------
; Numeric field editor shared by every numeric input. One field is
; edited at a time in edBuf (optional '-', up to three digits).
; ed_load AX=value: show the current value; the first digit or '-'
; typed replaces it, Backspace edits it. edMin/edMax are signed bounds
; that the caller sets before ed_load.
; ---------------------------------------------------------------------
ed_load proc near
; AX = signed value -> edBuf (decimal, optional '-'), edLen, fresh draft.
; Digits come from a fixed divisor table (no data-dependent pushes, so the
; stack depth is statically provable).
 push ax
 push bx
 push dx
 push si
 push di
 mov di,offset edBuf
 or ax,ax
 jns ed_load_mag
 mov byte ptr [di],'-'
 inc di
 neg ax
ed_load_mag:
 mov si,offset edDivs
 xor bl,bl
ed_load_digit:
 xor dx,dx
 div word ptr [si]
 or bl,al
 cmp si,offset edDivs+8
 je ed_load_put
 or bl,bl
 jz ed_load_next
ed_load_put:
 add al,'0'
 mov [di],al
 inc di
ed_load_next:
 mov ax,dx
 add si,2
 cmp si,offset edDivs+10
 jb ed_load_digit
 mov byte ptr [di],0
 sub di,offset edBuf
 mov edLen,di
 mov edFresh,1
 mov edErr,0
 pop di
 pop si
 pop dx
 pop bx
 pop ax
 ret
ed_load endp

; AX = BIOS key. Returns AL: 0 handled or ignored (stay in the field),
; 1 next field (Tab, Down), 2 previous field (Shift+Tab, Up),
; 3 confirm (Enter), 4 cancel (Esc). Preserves other registers.
ed_key proc near
 push bx
 cmp al,27
 je ed_key_cancel
 cmp al,13
 je ed_key_enter
 cmp al,9
 je ed_key_next
 cmp ah,50h
 je ed_key_next
 cmp ah,48h
 je ed_key_prev
 cmp ah,0fh
 je ed_key_prev
 cmp al,8
 je ed_key_back
 cmp al,'-'
 je ed_key_minus
 cmp al,'0'
 jb ed_key_ignore
 cmp al,'9'
 ja ed_key_ignore
 call ed_fresh_clear
 mov bx,edLen
 cmp edLen,0
 je ed_key_digit_room
 cmp edBuf,'-'
 jne ed_key_digit_room
 dec bx
ed_key_digit_room:
 cmp bx,3
 jae ed_key_ignore
 mov bx,edLen
 mov edBuf[bx],al
 mov edBuf[bx+1],0
 inc edLen
 mov edErr,0
 jmp ed_key_ignore
ed_key_minus:
 cmp edMin,0
 jge ed_key_ignore
 call ed_fresh_clear
 mov edErr,0
 cmp edLen,0
 je ed_key_minus_add
 cmp edBuf,'-'
 je ed_key_minus_remove
 ; Insert the sign in front of the digits.
 mov bx,edLen
ed_key_minus_shift:
 mov al,edBuf[bx-1]
 mov edBuf[bx],al
 dec bx
 jnz ed_key_minus_shift
 mov edBuf,'-'
 inc edLen
 mov bx,edLen
 mov edBuf[bx],0
 jmp ed_key_ignore
ed_key_minus_add:
 mov word ptr edBuf,'-'
 mov edLen,1
 jmp ed_key_ignore
ed_key_minus_remove:
 xor bx,bx
ed_key_minus_pull:
 mov al,edBuf[bx+1]
 mov edBuf[bx],al
 inc bx
 cmp bx,edLen
 jb ed_key_minus_pull
 dec edLen
 jmp ed_key_ignore
ed_key_back:
 mov edFresh,0
 mov edErr,0
 cmp edLen,0
 je ed_key_ignore
 dec edLen
 mov bx,edLen
 mov edBuf[bx],0
ed_key_ignore:
 xor al,al
 pop bx
 ret
ed_key_next:
 mov al,1
 pop bx
 ret
ed_key_prev:
 mov al,2
 pop bx
 ret
ed_key_enter:
 mov al,3
 pop bx
 ret
ed_key_cancel:
 mov al,4
 pop bx
 ret
ed_key endp

ed_fresh_clear proc near
 cmp edFresh,0
 je ed_fresh_done
 mov edFresh,0
 mov edLen,0
 mov edBuf,0
ed_fresh_done:
 ret
ed_fresh_clear endp

; Validate edBuf. CF=0 and AX=value when it is a number within
; [edMin,edMax]; otherwise CF=1 and edErr = 1 (no digits) or 2 (range).
ed_parse proc near
 push bx
 push cx
 push dx
 push si
 mov si,offset edBuf
 xor cx,cx
 cmp byte ptr [si],'-'
 jne ed_parse_digits
 inc cx
 inc si
ed_parse_digits:
 cmp byte ptr [si],0
 je ed_parse_empty
 xor ax,ax
ed_parse_loop:
 mov bl,[si]
 or bl,bl
 jz ed_parse_sign
 sub bl,'0'
 xor bh,bh
 mov dx,10
 mul dx
 add ax,bx
 inc si
 jmp ed_parse_loop
ed_parse_sign:
 jcxz ed_parse_range
 neg ax
ed_parse_range:
 cmp ax,edMin
 jl ed_parse_out
 cmp ax,edMax
 jg ed_parse_out
 mov edErr,0
 pop si
 pop dx
 pop cx
 pop bx
 clc
 ret
ed_parse_empty:
 mov edErr,1
 jmp ed_parse_bad
ed_parse_out:
 mov edErr,2
ed_parse_bad:
 pop si
 pop dx
 pop cx
 pop bx
 stc
 ret
ed_parse endp

; Draw a field box at CX,DX (BX width, BP height). AL=1 for the field
; being edited: cyan border, edBuf text and a caret; AL=0 for another
; field: the caller draws its value. Text is placed at CX+3, DX+TY where
; edTextY gives the offset and edStyle the font style. CF on failure.
ed_draw_box proc near
 push ax
 push bx
 push cx
 push dx
 push si
 push bp
 mov ah,1
 or al,al
 jz ed_box_plain
 mov al,11
 mov ah,3
 jmp ed_box_fill
ed_box_plain:
 mov al,8
ed_box_fill:
 call c12_panel
 pop bp
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 ret
ed_draw_box endp

; Draw edBuf followed by a caret at CX,DX with style BL, colour 15.
; CF on failure.
ed_draw_text proc near
 push ax
 push cx
 push si
 mov si,offset edBuf
 mov al,15
 cmp edLen,0
 je ed_text_caret
 call c12_text
 jc ed_text_done
 add cx,c12TextWidth
ed_text_caret:
 mov si,offset edCaret
 mov al,11
 call c12_text
ed_text_done:
 pop si
 pop cx
 pop ax
 ret
ed_draw_text endp

; Draw the current validation error at CX,DX (style 0, red), including the
; allowed range. Nothing is drawn when edErr=0. CF on failure.
ed_draw_error proc near
 push ax
 push bx
 push cx
 push si
 cmp edErr,0
 je ed_err_ok
 mov si,offset edErrEmpty
 cmp edErr,1
 je ed_err_text_only
 mov si,offset edErrRange
 xor bx,bx
 mov al,12
 call c12_text
 jc ed_err_done
 add cx,c12TextWidth
 add cx,6
 mov ax,edMin
 mov bx,0c00h
 call c12_number
 jc ed_err_done
 add cx,c12TextWidth
 mov si,offset edDots
 xor bx,bx
 mov al,12
 call c12_text
 jc ed_err_done
 add cx,c12TextWidth
 mov ax,edMax
 mov bx,0c00h
 call c12_number
 jmp ed_err_done
ed_err_text_only:
 xor bx,bx
 mov al,12
 call c12_text
 jmp ed_err_done
ed_err_ok:
 clc
ed_err_done:
 pop si
 pop cx
 pop bx
 pop ax
 ret
ed_draw_error endp
