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
 mov uiCancel,0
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
 mov uiCancel,0
 call train
 jnc g12_step_ok
 mov g12Error,1
g12_step_ok:
 ret
g12_do_step endp

g12_do_reset proc near
 mov manualStart,0
 mov g12Edit,0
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
 mov d12Repaint,0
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
 mov g12Edit,0
 mov d12Repaint,0
g12_redraw:
 call g12_draw
 jc g12_run_bad
 mov d12Repaint,1
g12_poll:
 call ui_wait
 cmp uiType,2
 je g12_click
 cmp g12Edit,0
 je g12_key
 call g12_edit_key
 jmp g12_edit_refresh
g12_click:
 cmp g12Edit,0
 je g12_click_normal
 call g12_edit_click
g12_edit_refresh:
 cmp g12Edit,0
 je g12_redraw
 call g12_edit_draw
 jc g12_run_bad
 jmp g12_poll
g12_click_normal:
 call d12_nav_hit
 jc g12_ret_key
 call g12_field_hit
 jnc g12_click_controls
 call g12_edit_begin
 jmp g12_redraw
g12_click_controls:
 call g12_hit_test
 jnc g12_poll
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
g12_key:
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
 push ax
 or al,20h
 cmp al,'e'
 pop ax
 je g12_act_edit
 push ax
 or al,20h
 cmp al,'s'
 pop ax
 je g12_act_step
 push ax
 or al,20h
 cmp al,'r'
 pop ax
 je g12_act_reset
 push ax
 or al,20h
 cmp al,'v'
 pop ax
 je g12_act_truth
 cmp al,'?'
 je g12_ret_key
 jmp g12_poll
g12_gate_prev:
 cmp choiceGate,0
 je g12_poll
 dec choiceGate
 jmp g12_redraw
g12_gate_next:
 cmp choiceGate,4
 jae g12_poll
 inc choiceGate
 jmp g12_redraw
g12_toggle_x1:
 xor bits,2
 jmp g12_redraw
g12_toggle_x2:
 xor bits,1
 jmp g12_redraw
g12_act_edit:
 xor bx,bx
 call g12_edit_begin
 jmp g12_redraw
g12_act_train:
 mov g12Focus,0
 call g12_do_train
 call ui_settle
 jmp g12_redraw
g12_act_step:
 mov g12Focus,1
 call g12_do_step
 call ui_settle
 jmp g12_redraw
g12_act_reset:
 mov g12Focus,2
 call g12_do_reset
 jmp g12_redraw
g12_act_truth:
 mov g12Focus,3
 call g12_truth_modal
 jc g12_run_bad
 mov d12Repaint,0
 jmp g12_redraw
g12_exit_dash:
 mov al,27
g12_ret_key:
 mov d12Repaint,0
 clc
 ret
g12_run_bad:
 mov d12Repaint,0
 stc
 ret
g12_run endp

; AL +/- adjusts the selected epoch cap within the original 1..100 range.
; CF indicates the key was handled, including at a bound.
g12_limit_key proc near
 cmp al,'-'
 je g12_limit_down
 cmp al,'='
 je g12_limit_up
 cmp al,'+'
 jne g12_limit_unhandled
g12_limit_up:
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

; Parameter fields. CX,DX -> CF=1 and BX=field index when the point is on a
; parameter (W1, W2, Bias in the bottom panel or the epoch cap).
g12_field_hit proc near
 push si
 xor si,si
g12_fh_loop:
 cmp cx,g12HitX0[si]
 jb g12_fh_next
 cmp cx,g12HitX1[si]
 jae g12_fh_next
 cmp dx,g12HitY0[si]
 jb g12_fh_next
 cmp dx,g12HitY1[si]
 jae g12_fh_next
 mov bx,si
 shr bx,1
 pop si
 stc
 ret
g12_fh_next:
 add si,2
 cmp si,8
 jb g12_fh_loop
 pop si
 clc
 ret
g12_field_hit endp

; BX = field to edit. Drafts start from the active values.
g12_edit_begin proc near
 mov ax,w1
 mov g12Draft,ax
 mov ax,w2
 mov g12Draft+2,ax
 mov ax,bias
 mov g12Draft+4,ax
 mov ax,choiceLimit
 mov g12Draft+6,ax
 mov g12Edit,1
 call g12_edit_select
 ret
g12_edit_begin endp

; BX = field index: load its draft into the editor.
g12_edit_select proc near
 mov g12EdField,bx
 shl bx,1
 mov ax,g12FieldMin[bx]
 mov edMin,ax
 mov ax,g12FieldMax[bx]
 mov edMax,ax
 mov ax,g12Draft[bx]
 call ed_load
 ret
g12_edit_select endp

; Store the field being edited into its draft. CF=1 (edErr set) if invalid.
g12_edit_store proc near
 call ed_parse
 jc g12_store_bad
 mov bx,g12EdField
 shl bx,1
 mov g12Draft[bx],ax
 clc
g12_store_bad:
 ret
g12_edit_store endp

; AX = key while editing.
g12_edit_key proc near
 call ed_key
 cmp al,4
 je g12_edit_cancel
 cmp al,3
 je g12_edit_commit
 cmp al,1
 je g12_edit_next
 cmp al,2
 je g12_edit_prev
 ret
g12_edit_next:
 call g12_edit_store
 jc g12_edit_key_done
 mov bx,g12EdField
 inc bx
 and bx,3
 call g12_edit_select
 ret
g12_edit_prev:
 call g12_edit_store
 jc g12_edit_key_done
 mov bx,g12EdField
 dec bx
 and bx,3
 call g12_edit_select
 ret
g12_edit_commit:
 call g12_edit_store
 jc g12_edit_key_done
 call g12_edit_apply
 ret
g12_edit_cancel:
 mov g12Edit,0
 mov edErr,0
g12_edit_key_done:
 ret
g12_edit_key endp

; CX,DX click while editing: another field moves the focus (after the
; current field validates); anywhere else applies the drafts.
g12_edit_click proc near
 call g12_field_hit
 jnc g12_click_apply
 push bx
 call g12_edit_store
 pop bx
 jc g12_click_done
 call g12_edit_select
 ret
g12_click_apply:
 call g12_edit_store
 jc g12_click_done
 call g12_edit_apply
g12_click_done:
 ret
g12_edit_click endp

; Publish the drafts to the engine. The cap always applies. Changed
; weights or bias (or any edit before a model exists) become the active
; model for the selected gate: predictions, the truth table and Step use
; them, and Step continues training from them.
g12_edit_apply proc near
 mov g12Edit,0
 mov ax,g12Draft+6
 mov choiceLimit,ax
 cmp valid,1
 jne g12_apply_model
 mov ax,choiceGate
 cmp ax,gate
 jne g12_apply_model
 mov ax,g12Draft
 cmp ax,w1
 jne g12_apply_model
 mov ax,g12Draft+2
 cmp ax,w2
 jne g12_apply_model
 mov ax,g12Draft+4
 cmp ax,bias
 jne g12_apply_model
 ret
g12_apply_model:
 mov ax,g12Draft
 mov w1,ax
 mov ax,g12Draft+2
 mov w2,ax
 mov ax,g12Draft+4
 mov bias,ax
 mov ax,choiceGate
 mov gate,ax
 mov ax,choiceLimit
 mov limit,ax
 mov epoch,0
 mov histCount,0
 mov lastUpdateValid,0
 mov loaded,0
 mov valid,1
 mov manualStart,1
 mov g12Error,0
 call trace_epoch
 mov ax,4
 sub ax,di
 mov miss,ax
 ret
g12_edit_apply endp

; Draw the editable parameter row and cap field over the Gate Lab screen.
g12_edit_draw proc near
 cmp g12Edit,0
 jne g12_ed_draw_go
 clc
 ret
g12_ed_draw_go:
 mov cx,144
 mov dx,384
 mov bx,480
 mov bp,60
 mov al,11
 mov ah,1
 call c12_panel
 jc g12_ed_bad
 mov si,offset g12W1
 mov cx,156
 mov dx,394
 mov bx,2
 mov al,7
 call c12_text
 jc g12_ed_bad
 mov si,offset g12W2
 mov cx,250
 mov dx,394
 call c12_text
 jc g12_ed_bad
 mov si,offset g12Bias
 mov cx,344
 mov dx,394
 call c12_text
 jc g12_ed_bad
 ; Cap field background (the label is part of the static header line).
 xor si,si
g12_ed_field_loop:
 mov cx,g12FieldX[si]
 mov dx,g12FieldY[si]
 mov bx,g12FieldW[si]
 mov bp,g12FieldH[si]
 mov ax,si
 shr ax,1
 cmp ax,g12EdField
 mov al,0
 jne g12_ed_box
 mov al,1
g12_ed_box:
 push ax
 call ed_draw_box
 pop ax
 jc g12_ed_bad
 add cx,3
 mov dx,g12FieldY[si]
 add dx,4
 mov bx,g12FieldStyle[si]
 cmp al,1
 je g12_ed_active_text
 push bx
 mov bh,15
 mov ax,g12Draft[si]
 call c12_number
 pop bx
 jc g12_ed_bad
 jmp g12_ed_field_next
g12_ed_active_text:
 call ed_draw_text
 jc g12_ed_bad
g12_ed_field_next:
 add si,2
 cmp si,8
 jb g12_ed_field_loop
 cmp edErr,0
 je g12_ed_hint
 mov cx,156
 mov dx,420
 call ed_draw_error
 jc g12_ed_bad
 jmp g12_ed_hint2
g12_ed_hint:
 mov si,offset g12EditHint
 mov cx,156
 mov dx,420
 xor bx,bx
 mov al,14
 call c12_text
 jc g12_ed_bad
g12_ed_hint2:
 mov si,offset g12EditHint2
 mov cx,156
 mov dx,432
 xor bx,bx
 mov al,7
 call c12_text
 jc g12_ed_bad
 clc
 ret
g12_ed_bad:
 stc
 ret
g12_edit_draw endp
