; Digit Studio interactive Mode 12h loop.
dg12_do_train proc near
 mov dg12Error,0
 mov dg12Msg,0
 mov uiCancel,0
 mov progressKind,2
 call digit_train
 cmp dModel,1
 je dg12_tr_ok
 mov dg12Error,1
 ret
dg12_tr_ok:
 ; Completion is always reported: trained (converged or epoch limit) or
 ; stopped by Esc, with the epoch count shown in the prediction panel.
 mov dg12Msg,3
 mov dg12Stopped,0
 cmp uiCancel,1
 jne dg12_tr_done
 mov dg12Msg,4
 mov dg12Stopped,1
dg12_tr_done:
 ret
dg12_do_train endp

dg12_do_clear proc near
 xor bx,bx
dg12_clr_loop:
 mov vGrid[bx],0
 inc bx
 cmp bx,35
 jb dg12_clr_loop
 mov dg12Msg,0
 mov dg12Error,0
 ret
dg12_do_clear endp

dg12_do_recognize proc near
 cmp dModel,1
 jne dg12_rec_done
 mov dRec,offset vGrid
 call digit_predict
 mov dg12Msg,1
 jc dg12_rec_done
 mov dg12Msg,2
dg12_rec_done:
 ret
dg12_do_recognize endp

dg12_weights_modal proc near
 mov d12Repaint,0
dg12_wm_draw:
 call dg12_weights_draw
 jc dg12_wm_err
dg12_wm_wait:
 call d12_modal_key
 cmp al,27
 je dg12_wm_done
 cmp al,'0'
 jb dg12_wm_wait
 cmp al,'9'
 ja dg12_wm_wait
 sub al,'0'
 xor ah,ah
 mov dg12Neuron,ax
 jmp dg12_wm_draw
dg12_wm_done:
 clc
 ret
dg12_wm_err:
 stc
 ret
dg12_weights_modal endp

dg12_hit_test proc near
 mov dg12Y,dx
 cmp dx,38
 jae dg12_hit_grid
 cmp cx,560
 jb dg12_hit_grid
 mov al,'E'
 stc
 ret
dg12_hit_grid:
 ; Grid origin (162,118), 5x7 cells, stride 34, size 30
 cmp cx,162
 jb dg12_hit_btns
 cmp cx,328
 jae dg12_hit_btns
 cmp dx,118
 jb dg12_hit_btns
 cmp dx,352
 jae dg12_hit_btns
 mov ax,cx
 sub ax,162
 xor dx,dx
 mov bx,34
 div bx
 cmp dx,30
 jae dg12_hit_none
 mov dg12Col,ax
 mov ax,dg12Y
 sub ax,118
 xor dx,dx
 div bx
 cmp dx,30
 jae dg12_hit_none
 mov bx,5
 mul bx
 add ax,dg12Col
 mov bx,ax
 mov al,'C'
 stc
 ret
dg12_hit_btns:
 cmp dx,388
 jb dg12_hit_none
 cmp dx,420
 jae dg12_hit_none
 xor bx,bx
 mov ax,144
dg12_btn_hit_loop:
 cmp cx,ax
 jb dg12_hit_none
 add ax,112
 cmp cx,ax
 jb dg12_btn_found
 add ax,8
 inc bx
 cmp bx,4
 jb dg12_btn_hit_loop
 jmp dg12_hit_none
dg12_btn_found:
 mov al,'B'
 stc
 ret
dg12_hit_none:
 clc
 ret
dg12_hit_test endp

dg12_run proc near
 mov al,d12Mouse
 mov dg12Mouse,al
 mov dg12Held,0
 mov dg12Error,0
 mov dg12Focus,0
 mov d12Repaint,0
dg12_redraw:
 call dg12_draw
 jc dg12_run_bad
 mov d12Repaint,1
dg12_poll:
 call ui_wait
 cmp uiType,2
 jne dg12_keyboard
 call d12_nav_hit
 jc dg12_ret_key
 call dg12_hit_test
 jnc dg12_poll
 cmp al,'E'
 je dg12_exit_dash
 cmp al,'C'
 je dg12_click_cell
 cmp al,'B'
 je dg12_pick_btn
 jmp dg12_poll
dg12_click_cell:
 mov ax,dg12Cursor
 mov dg12Cursor,bx
 xor vGrid[bx],1
 jmp dg12_cells_changed
dg12_pick_btn:
 mov dg12Focus,bx
 cmp bx,0
 je dg12_act_rec
 cmp bx,1
 je dg12_act_clr
 cmp bx,2
 je dg12_act_trn
 jmp dg12_act_wgt
dg12_keyboard:
 cmp al,27
 je dg12_exit_dash
 cmp al,13
 je dg12_act_rec
 cmp al,' '
 je dg12_toggle_cur
 cmp ah,4bh
 je dg12_cur_left
 cmp ah,4dh
 je dg12_cur_right
 cmp ah,48h
 je dg12_cur_up
 cmp ah,50h
 je dg12_cur_down
 or al,20h
 cmp al,'c'
 je dg12_act_clr
 cmp al,'t'
 je dg12_act_trn
 cmp al,'w'
 je dg12_act_wgt
 cmp al,'?'
 je dg12_ret_key
 jmp dg12_poll
dg12_cur_left:
 mov ax,dg12Cursor
 cmp ax,0
 je dg12_poll
 dec dg12Cursor
 jmp dg12_cursor_moved
dg12_cur_right:
 mov ax,dg12Cursor
 cmp ax,34
 jae dg12_poll
 inc dg12Cursor
 jmp dg12_cursor_moved
dg12_cur_up:
 mov ax,dg12Cursor
 cmp ax,5
 jb dg12_poll
 sub dg12Cursor,5
 jmp dg12_cursor_moved
dg12_cur_down:
 mov ax,dg12Cursor
 cmp ax,30
 jae dg12_poll
 add dg12Cursor,5
dg12_cursor_moved:
 ; Only the old and new cursor cells change.
 call dg12_draw_cell
 jc dg12_run_bad
 mov ax,dg12Cursor
 call dg12_draw_cell
 jc dg12_run_bad
 jmp dg12_poll
dg12_toggle_cur:
 mov bx,dg12Cursor
 mov ax,bx
 xor vGrid[bx],1
dg12_cells_changed:
 ; AX = previous cursor cell. The canvas changed, so a shown prediction
 ; is stale: redraw the two cells and the result panels.
 call dg12_draw_cell
 jc dg12_run_bad
 mov ax,dg12Cursor
 call dg12_draw_cell
 jc dg12_run_bad
 cmp dg12Msg,0
 je dg12_poll
 cmp dg12Msg,3
 jae dg12_poll
 mov dg12Msg,0
 jmp dg12_redraw
dg12_act_rec:
 mov dg12Focus,0
 call dg12_do_recognize
 jmp dg12_redraw
dg12_act_clr:
 mov dg12Focus,1
 call dg12_do_clear
 jmp dg12_redraw
dg12_act_trn:
 mov dg12Focus,2
 call dg12_do_train
 call ui_settle
 jmp dg12_redraw
dg12_act_wgt:
 mov dg12Focus,3
 call dg12_weights_modal
 jc dg12_run_bad
 mov d12Repaint,0
 jmp dg12_redraw
dg12_exit_dash:
 mov al,27
dg12_ret_key:
 mov d12Repaint,0
 clc
 ret
dg12_run_bad:
 mov d12Repaint,0
 stc
 ret
dg12_run endp

; The digit trainer calls this at the start of each epoch. The displayed
; mistake count is from the previous completed epoch, never the current one.
dg12_progress proc near
 pushf
 push ax
 push bx
 push cx
 push dx
 push si
 push di
 push bp
 push ds
 push es
 mov cx,361
 mov dx,112
 mov bx,262
 mov bp,41
 mov al,1
 call c12_rect
 jc dg12_progress_bad
 mov si,offset dg12Training
 mov cx,372
 mov dx,116
 mov bx,1
 mov al,14
 call c12_text
 jc dg12_progress_bad
 mov ax,dEpoch
 mov cx,500
 mov dx,116
 mov bx,0f01h
 call c12_number
 jc dg12_progress_bad
 mov si,offset dg12EscStops
 mov cx,544
 mov dx,116
 mov bx,1
 mov al,7
 call c12_text
 jc dg12_progress_bad
 cmp dEpoch,1
 jbe dg12_progress_done
 mov si,offset dg12PrevMist
 mov cx,372
 mov dx,134
 mov bx,1
 mov al,7
 call c12_text
 jc dg12_progress_bad
 mov ax,dMist
 mov cx,524
 mov dx,134
 mov bx,0f01h
 call c12_number
 jnc dg12_progress_done
dg12_progress_bad:
 mov dg12Error,1
dg12_progress_done:
 pop es
 pop ds
 pop bp
 pop di
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 popf
 ret
dg12_progress endp
