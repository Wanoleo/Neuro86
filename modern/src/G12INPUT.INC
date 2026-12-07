; Gate Lab interactive Mode 12h loop (keyboard + mouse).
; Returns AL = target shortcut ('o', 'g', 'p', 'd', 't', 'h', 'i', 'f', '?') or 27 for Dashboard.
; CF=1 on graphics failure.

g12_do_train proc near
 mov ax,choiceGate
 mov gate,ax
 mov stepMode,0
 mov ax,choiceLimit
 mov limit,ax
 mov loaded,0
 mov progressKind,1
 mov g12Error,0
 call train
 jnc g12_train_ok
 mov g12Error,1
g12_train_ok:
 ret
g12_do_train endp

g12_do_step proc near
 mov ax,choiceGate
 cmp valid,1
 jne g12_step_new
 cmp ax,gate
 je g12_step_go
g12_step_new:
 mov gate,ax
 mov valid,0
 mov loaded,0
g12_step_go:
 mov stepMode,1
 mov ax,choiceLimit
 mov limit,ax
 mov progressKind,1
 mov g12Error,0
 call train
 jnc g12_step_ok
 mov g12Error,1
g12_step_ok:
 ret
g12_do_step endp

g12_do_reset proc near
 mov lastUpdateValid,0
 mov valid,0
 mov loaded,0
 mov epoch,0
 mov miss,0
 mov w1,0
 mov w2,0
 mov bias,0
 mov histCount,0
 mov g12Error,0
 ret
g12_do_reset endp

g12_truth_modal proc near
 cmp g12Mouse,0
 je g12_truth_show
 mov ax,2
 int 33h
g12_truth_show:
 call g12_truth_draw
 jc g12_truth_err
g12_truth_wait:
 call d12_modal_key
 cmp al,27
 jne g12_truth_wait
 clc
 ret
g12_truth_err:
 stc
 ret
g12_truth_modal endp

; Hit-test Gate Lab controls at CX,DX.
; Returns CF=1 and AL=action code ('T'=tab, 'B'=button, '1'=X1, '2'=X2, 'E'=esc)
; with BL=index for tab/button.
g12_hit_test proc near
 ; Header ESC Back (560,0,80,38)
 cmp dx,38
 jae g12_hit_tabs
 cmp cx,560
 jb g12_hit_tabs
 mov al,'E'
 stc
 ret
g12_hit_tabs:
 ; Five gate tabs: x=144+88*i, y=88, w=80, h=28
 cmp dx,88
 jb g12_hit_nodes
 cmp dx,116
 jae g12_hit_nodes
 xor bx,bx
 mov ax,144
g12_tab_hit_loop:
 cmp cx,ax
 jb g12_hit_nodes
 add ax,80
 cmp cx,ax
 jb g12_tab_found
 add ax,8
 inc bx
 cmp bx,5
 jb g12_tab_hit_loop
 jmp g12_hit_nodes
g12_tab_found:
 mov al,'T'
 stc
 ret
g12_hit_nodes:
 ; X1 node (160,172,48,34)
 cmp cx,160
 jb g12_hit_btns
 cmp cx,208
 jae g12_hit_btns
 cmp dx,172
 jb g12_hit_btns
 cmp dx,206
 jae g12_hit_x2
 mov al,'1'
 stc
 ret
g12_hit_x2:
 cmp dx,244
 jb g12_hit_btns
 cmp dx,278
 jae g12_hit_btns
 mov al,'2'
 stc
 ret
g12_hit_btns:
 ; Four buttons: x=144+120*i, y=340, w=112, h=32
 cmp dx,340
 jb g12_hit_none
 cmp dx,372
 jae g12_hit_none
 xor bx,bx
 mov ax,144
g12_btn_hit_loop:
 cmp cx,ax
 jb g12_hit_none
 add ax,112
 cmp cx,ax
 jb g12_btn_found
 add ax,8
 inc bx
 cmp bx,4
 jb g12_btn_hit_loop
 jmp g12_hit_none
g12_btn_found:
 mov al,'B'
 stc
 ret
g12_hit_none:
 clc
 ret
g12_hit_test endp

g12_run proc near
 mov al,d12Mouse
 mov g12Mouse,al
 mov g12Held,0
 mov g12Error,0
 mov g12Focus,0
g12_redraw:
 cmp g12Mouse,0
 je g12_draw_now
 mov ax,2
 int 33h
g12_draw_now:
 call g12_draw
 jc g12_run_bad
 cmp g12Mouse,0
 je g12_poll
 mov ax,1
 int 33h
g12_poll:
 mov ah,1
 int 16h
 jnz g12_keyboard
 cmp g12Mouse,0
 je g12_poll
 mov ax,3
 int 33h
 test bx,1
 jnz g12_mouse_press
 mov g12Held,0
 jmp g12_poll
g12_mouse_press:
 cmp g12Held,0
 jne g12_poll
 mov g12Held,1
 call d12_nav_click
 jc g12_ret_key
 call g12_hit_test
 jnc g12_poll
 push ax
 push bx
g12_wait_rel:
 mov ax,3
 int 33h
 test bx,1
 jnz g12_wait_rel
 mov g12Held,0
 pop bx
 pop ax
 cmp al,'E'
 je g12_exit_dash
 cmp al,'1'
 je g12_toggle_x1
 cmp al,'2'
 je g12_toggle_x2
 cmp al,'T'
 je g12_pick_tab
 cmp al,'B'
 je g12_pick_btn
 jmp g12_poll
g12_pick_tab:
 mov choiceGate,bx
 jmp g12_redraw
g12_pick_btn:
 mov g12Focus,bx
 cmp bx,0
 je g12_act_train
 cmp bx,1
 je g12_act_step
 cmp bx,2
 je g12_act_reset
 jmp g12_act_truth
g12_keyboard:
 cmp g12Mouse,0
 je g12_read_key
 mov ax,2
 int 33h
g12_read_key:
 xor ah,ah
 int 16h
 cmp al,27
 je g12_exit_dash
 cmp al,13
 je g12_act_train
 cmp ah,4bh
 je g12_gate_prev
 cmp ah,4dh
 je g12_gate_next
 call g12_limit_key
 jc g12_redraw
 cmp al,'1'
 je g12_toggle_x1
 cmp al,'2'
 je g12_toggle_x2
 or al,20h
 cmp al,'s'
 je g12_act_step
 cmp al,'r'
 je g12_act_reset
 cmp al,'v'
 je g12_act_truth
 cmp al,'?'
 je g12_ret_key
 jmp g12_poll_resume
g12_gate_prev:
 cmp choiceGate,0
 je g12_poll_resume
 dec choiceGate
 jmp g12_redraw
g12_gate_next:
 cmp choiceGate,4
 jae g12_poll_resume
 inc choiceGate
 jmp g12_redraw
g12_toggle_x1:
 xor bits,2
 jmp g12_redraw
g12_toggle_x2:
 xor bits,1
 jmp g12_redraw
g12_act_train:
 mov g12Focus,0
 call g12_do_train
 jmp g12_redraw
g12_act_step:
 mov g12Focus,1
 call g12_do_step
 jmp g12_redraw
g12_act_reset:
 mov g12Focus,2
 call g12_do_reset
 jmp g12_redraw
g12_act_truth:
 mov g12Focus,3
 call g12_truth_modal
 jc g12_run_bad
 jmp g12_redraw
g12_poll_resume:
 cmp g12Mouse,0
 je g12_poll
 mov ax,1
 int 33h
 jmp g12_poll
g12_exit_dash:
 mov al,27
g12_ret_key:
 clc
 ret
g12_run_bad:
 stc
 ret
g12_run endp

; AL +/- adjusts the selected epoch cap within the original 1..100 range.
; CF indicates the key was handled, including at a bound.
g12_limit_key proc near
 cmp al,'-'
 je g12_limit_down
 cmp al,'+'
 jne g12_limit_unhandled
 cmp choiceLimit,100
 jae g12_limit_handled
 inc choiceLimit
 jmp g12_limit_handled
g12_limit_down:
 cmp choiceLimit,1
 jbe g12_limit_handled
 dec choiceLimit
g12_limit_handled:
 stc
 ret
g12_limit_unhandled:
 clc
 ret
g12_limit_key endp
