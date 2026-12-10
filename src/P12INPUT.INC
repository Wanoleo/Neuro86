; 2D linear classification interactive Mode 12h loop.
p12_do_train proc near
 mov p12Error,0
 mov uiCancel,0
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



p12_table_modal proc near
 mov d12Repaint,0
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
 mov d12Repaint,0
g_p12_redraw:
 call p12_draw
 jc p12_run_bad
 mov d12Repaint,1
p12_poll:
 call ui_wait
 cmp uiType,2
 je p12_click
 cmp p12EditMode,1
 je p12_edit_key
 jmp p12_keyboard
p12_click:
 cmp p12EditMode,1
 jne p12_click_normal
 call p12_edit_click
 jmp p12_edit_refresh
p12_click_normal:
 call d12_nav_hit
 jc p12_ret_key
 call p12_input_hit
 jnc p12_click_controls
 call p12_edit_begin
 jmp g_p12_redraw
p12_click_controls:
 call p12_hit_test
 jnc p12_poll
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
 jmp p12_poll
p12_step_left:
 cmp coordPair,-8
 jle p12_poll
 dec coordPair
 mov p12Ready,1
 jmp g_p12_redraw
p12_step_right:
 cmp coordPair,8
 jge p12_poll
 inc coordPair
 mov p12Ready,1
 jmp g_p12_redraw
p12_step_up:
 cmp coordPair+1,8
 jge p12_poll
 inc coordPair+1
 mov p12Ready,1
 jmp g_p12_redraw
p12_step_down:
 cmp coordPair+1,-8
 jle p12_poll
 dec coordPair+1
 mov p12Ready,1
 jmp g_p12_redraw
p12_act_train:
 mov p12Focus,0
 call p12_do_train
 call ui_settle
 jmp g_p12_redraw
p12_act_edit:
 mov p12Focus,1
 xor bx,bx
 call p12_edit_begin
 jmp g_p12_redraw
p12_act_table:
 mov p12Focus,2
 call p12_table_modal
 jc p12_run_bad
 mov d12Repaint,0
 jmp g_p12_redraw
p12_act_reset:
 mov p12Focus,3
 call p12_do_reset
 jmp g_p12_redraw
p12_edit_key:
 call p12_edit_event
p12_edit_refresh:
 ; AL=1: a field was stored or the edit ended (marker/plot may move).
 cmp al,1
 je g_p12_redraw
 call p12_draw_input
 jc p12_run_bad
 jmp p12_poll
p12_exit_dash:
 mov al,27
p12_ret_key:
 mov d12Repaint,0
 clc
 ret
p12_run_bad:
 mov d12Repaint,0
 stc
 ret
p12_run endp

; X/Y editor on the shared numeric field editor. Drafts start from the
; active coordinates; Enter (or a click outside the fields) applies both,
; Esc cancels without changing the active coordinates.
; CX,DX -> CF=1 and BX=field (0 X, 1 Y) on an input field row.
p12_input_hit proc near
 cmp cx,452
 jb p12_ih_no
 cmp cx,620
 jae p12_ih_no
 cmp dx,236
 jb p12_ih_no
 cmp dx,280
 jae p12_ih_no
 xor bx,bx
 cmp dx,258
 jb p12_ih_yes
 inc bx
p12_ih_yes:
 stc
 ret
p12_ih_no:
 clc
 ret
p12_input_hit endp

; BX = first field to edit.
p12_edit_begin proc near
 mov ax,word ptr coordPair
 mov word ptr p12Draft,ax
 mov p12EditMode,1
 mov p12Error,0
 call p12_edit_select
 ret
p12_edit_begin endp

p12_edit_select proc near
 mov p12EditField,bl
 mov edMin,-8
 mov edMax,8
 xor bh,bh
 mov al,p12Draft[bx]
 cbw
 call ed_load
 ret
p12_edit_select endp

; Store the active field into its draft. CF=1 if invalid (edErr set).
p12_edit_store proc near
 call ed_parse
 jc p12_store_bad
 xor bx,bx
 mov bl,p12EditField
 mov p12Draft[bx],al
 clc
p12_store_bad:
 ret
p12_edit_store endp

; AX = key while editing. Returns AL=1 when the whole screen should be
; redrawn (field stored, applied or cancelled), else AL=0.
p12_edit_event proc near
 call ed_key
 cmp al,4
 je p12_event_cancel
 cmp al,3
 je p12_event_commit
 cmp al,1
 je p12_event_other
 cmp al,2
 je p12_event_other
 xor al,al
 ret
p12_event_other:
 call p12_edit_store
 jc p12_event_stay
 xor bx,bx
 mov bl,p12EditField
 xor bl,1
 call p12_edit_select
 mov al,1
 ret
p12_event_commit:
 call p12_edit_store
 jc p12_event_stay
 call p12_edit_apply
 mov al,1
 ret
p12_event_cancel:
 mov p12EditMode,0
 mov edErr,0
 mov al,1
 ret
p12_event_stay:
 xor al,al
 ret
p12_edit_event endp

; Click while editing: a field row moves the focus (after the current
; field validates); elsewhere applies. Returns AL like p12_edit_event.
p12_edit_click proc near
 call p12_input_hit
 jnc p12_ec_apply
 push bx
 call p12_edit_store
 pop bx
 jc p12_ec_stay
 call p12_edit_select
 mov al,1
 ret
p12_ec_apply:
 call p12_edit_store
 jc p12_ec_stay
 call p12_edit_apply
 mov al,1
 ret
p12_ec_stay:
 xor al,al
 ret
p12_edit_click endp

p12_edit_apply proc near
 mov ax,word ptr p12Draft
 mov word ptr coordPair,ax
 mov p12Ready,1
 mov p12EditMode,0
 mov p12Error,0
 ret
p12_edit_apply endp
