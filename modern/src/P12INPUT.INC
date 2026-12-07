; 2D linear classification interactive Mode 12h loop.
p12_do_train proc near
 mov p12Error,0
 call points
 jc p12_tr_err
 mov p12Ready,1
 ret
p12_tr_err:
 mov p12Error,1
 ret
p12_do_train endp

p12_do_reset proc near
 mov pointEpoch,0
 mov pointMiss,0
 mov pointW,0
 mov pointW+2,0
 mov pointW+4,0
 mov p12Ready,0
 mov coordPair,0
 mov coordPair+1,0
 mov p12Error,0
 mov p12EditMode,0
 ret
p12_do_reset endp

p12_apply_edit proc near
 mov al,p12EditMag
 cmp al,8
 ja p12_apply_bad
 cmp p12EditSign,0
 je p12_apply_pos
 neg al
p12_apply_pos:
 xor bx,bx
 mov bl,p12EditField
 mov coordPair[bx],al
 mov p12Ready,1
 mov p12Error,0
 clc
 ret
p12_apply_bad:
 mov p12Error,1
 stc
 ret
p12_apply_edit endp

p12_table_modal proc near
 cmp p12Mouse,0
 je p12_tbl_show
 mov ax,2
 int 33h
p12_tbl_show:
 call p12_table_draw
 jc p12_tbl_err
p12_tbl_wait:
 call d12_modal_key
 cmp al,27
 jne p12_tbl_wait
 clc
 ret
p12_tbl_err:
 stc
 ret
p12_table_modal endp

p12_hit_test proc near
 cmp dx,38
 jae p12_hit_plot
 cmp cx,560
 jb p12_hit_plot
 mov al,'E'
 stc
 ret
p12_hit_plot:
 cmp cx,196
 jb p12_hit_btns
 cmp cx,389
 jae p12_hit_btns
 cmp dx,136
 jb p12_hit_btns
 cmp dx,329
 jae p12_hit_btns
 mov al,'P'
 stc
 ret
p12_hit_btns:
 cmp dx,388
 jb p12_hit_none
 cmp dx,420
 jae p12_hit_none
 xor bx,bx
 mov ax,144
p12_btn_hit_loop:
 cmp cx,ax
 jb p12_hit_none
 add ax,112
 cmp cx,ax
 jb p12_btn_found
 add ax,8
 inc bx
 cmp bx,4
 jb p12_btn_hit_loop
 jmp p12_hit_none
p12_btn_found:
 mov al,'B'
 stc
 ret
p12_hit_none:
 clc
 ret
p12_hit_test endp

p12_run proc near
 mov al,d12Mouse
 mov p12Mouse,al
 mov p12Held,0
 mov p12Error,0
 mov p12EditMode,0
 mov p12Focus,0
g_p12_redraw:
 cmp p12Mouse,0
 je p12_draw_now
 mov ax,2
 int 33h
p12_draw_now:
 call p12_draw
 jc p12_run_bad
 cmp p12Mouse,0
 je p12_poll
 mov ax,1
 int 33h
p12_poll:
 mov ah,1
 int 16h
 jnz p12_keyboard
 cmp p12Mouse,0
 je p12_poll
 mov ax,3
 int 33h
 test bx,1
 jnz p12_mouse_press
 mov p12Held,0
 jmp p12_poll
p12_mouse_press:
 cmp p12Held,0
 jne p12_poll
 mov p12Held,1
 call d12_nav_click
 jc p12_ret_key
 call p12_hit_test
 jnc p12_poll
 push ax
 push bx
 push cx
 push dx
p12_wait_rel:
 mov ax,3
 int 33h
 test bx,1
 jnz p12_wait_rel
 mov p12Held,0
 pop dx
 pop cx
 pop bx
 pop ax
 cmp al,'E'
 je p12_exit_dash
 cmp al,'P'
 je p12_plot_click
 cmp al,'B'
 je p12_pick_btn
 jmp p12_poll
p12_plot_click:
 call p12_map_point
 mov p12Ready,1
 mov p12Error,0
 jmp g_p12_redraw
; CX,DX are native plot coordinates inside the accepted plot rectangle.
; Preserve the original vertical coordinate across signed X division.
p12_map_point proc near
 ; Map CX in [196..388] -> X in [-8..8], DX in [136..328] -> Y in [8..-8]
 push dx
 mov ax,cx
 sub ax,292
 cwd
 mov bx,12
 idiv bx
 cmp ax,-8
 jge p12_mx_hi
 mov ax,-8
p12_mx_hi:
 cmp ax,8
 jle p12_mx_ok
 mov ax,8
p12_mx_ok:
 mov coordPair,al
 pop dx
 mov ax,232
 sub ax,dx
 cwd
 mov bx,12
 idiv bx
 cmp ax,-8
 jge p12_my_hi
 mov ax,-8
p12_my_hi:
 cmp ax,8
 jle p12_my_ok
 mov ax,8
p12_my_ok:
 mov coordPair+1,al
 ret
p12_map_point endp
p12_pick_btn:
 mov p12Focus,bx
 cmp bx,0
 je p12_act_train
 cmp bx,1
 je p12_act_edit
 cmp bx,2
 je p12_act_table
 jmp p12_act_reset
p12_keyboard:
 cmp p12Mouse,0
 je p12_read_key
 mov ax,2
 int 33h
p12_read_key:
 xor ah,ah
 int 16h
 cmp p12EditMode,1
 je p12_edit_key
 cmp al,27
 je p12_exit_dash
 cmp al,13
 je p12_act_train
 cmp ah,4bh
 je p12_step_left
 cmp ah,4dh
 je p12_step_right
 cmp ah,48h
 je p12_step_up
 cmp ah,50h
 je p12_step_down
 or al,20h
 cmp al,'e'
 je p12_act_edit
 cmp al,'v'
 je p12_act_table
 cmp al,'r'
 je p12_act_reset
 cmp al,'?'
 je p12_ret_key
 jmp p12_poll_resume
p12_step_left:
 cmp coordPair,-8
 jle p12_poll_resume
 dec coordPair
 mov p12Ready,1
 jmp g_p12_redraw
p12_step_right:
 cmp coordPair,8
 jge p12_poll_resume
 inc coordPair
 mov p12Ready,1
 jmp g_p12_redraw
p12_step_up:
 cmp coordPair+1,8
 jge p12_poll_resume
 inc coordPair+1
 mov p12Ready,1
 jmp g_p12_redraw
p12_step_down:
 cmp coordPair+1,-8
 jle p12_poll_resume
 dec coordPair+1
 mov p12Ready,1
 jmp g_p12_redraw
p12_act_train:
 mov p12Focus,0
 call p12_do_train
 jmp g_p12_redraw
p12_act_edit:
 mov p12Focus,1
 call p12_edit_begin
 jmp g_p12_redraw
p12_act_table:
 mov p12Focus,2
 call p12_table_modal
 jc p12_run_bad
 jmp g_p12_redraw
p12_act_reset:
 mov p12Focus,3
 call p12_do_reset
 jmp g_p12_redraw
p12_edit_key:
 call p12_edit_event
 jmp g_p12_redraw
p12_poll_resume:
 cmp p12Mouse,0
 je p12_poll
 mov ax,1
 int 33h
 jmp p12_poll
p12_exit_dash:
 mov al,27
p12_ret_key:
 clc
 ret
p12_run_bad:
 stc
 ret
p12_run endp

; Draft both fields until Enter; Esc cancels without mutating active coordinates.
p12_edit_begin proc near
 mov p12EditMode,1
 mov p12EditField,0
 mov p12Error,0
 xor bx,bx
p12_edit_init:
 mov al,coordPair[bx]
 mov p12Draft[bx],al
 mov p12DraftSign[bx],0
 test al,80h
 jz p12_edit_init_mag
 neg al
 mov p12DraftSign[bx],1
p12_edit_init_mag:
 mov p12DraftMag[bx],al
 mov p12DraftCount[bx],0
 inc bx
 cmp bx,2
 jb p12_edit_init
 ret
p12_edit_begin endp
; AL=key. Invalid or repeated digits require Backspace before commit.
p12_edit_event proc near
 cmp al,27
 je p12_event_cancel
 cmp al,9
 je p12_event_tab
 cmp al,8
 je p12_event_clear
 cmp al,13
 je p12_event_commit
 cmp al,'-'
 je p12_event_sign
 cmp al,'0'
 jb p12_event_invalid
 cmp al,'8'
 ja p12_event_invalid
 xor bx,bx
 mov bl,p12EditField
 cmp p12DraftCount[bx],0
 jne p12_event_invalid
 sub al,'0'
 mov p12DraftMag[bx],al
 mov p12DraftCount[bx],1
 mov p12Error,0
 jmp p12_event_update
p12_event_sign:
 cmp p12Error,0
 jne p12_event_done
 xor bx,bx
 mov bl,p12EditField
 xor p12DraftSign[bx],1
 jmp p12_event_update
p12_event_clear:
 xor bx,bx
 mov bl,p12EditField
 mov p12DraftMag[bx],0
 mov p12DraftSign[bx],0
 mov p12DraftCount[bx],0
 mov p12Error,0
p12_event_update:
 mov al,p12DraftMag[bx]
 cmp p12DraftSign[bx],0
 je p12_event_store
 neg al
p12_event_store:
 mov p12Draft[bx],al
p12_event_done:
 ret
p12_event_tab:
 cmp p12Error,0
 jne p12_event_done
 xor p12EditField,1
 ret
p12_event_commit:
 cmp p12Error,0
 jne p12_event_done
 mov ax,word ptr p12Draft
 mov word ptr coordPair,ax
 mov p12Ready,1
 mov p12EditMode,0
 ret
p12_event_cancel:
 mov p12EditMode,0
 mov p12Error,0
 ret
p12_event_invalid:
 mov p12Error,1
 ret
p12_edit_event endp
