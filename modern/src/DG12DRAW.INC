; Digit Studio Mode 12h renderer (candidate 05 layout).
; Left: 5x7 canvas (empty wells, filled cyan, amber cursor). Top right:
; training status, derived from the model (dModel, dEpoch, dMist, stop flag).
; Bottom right: prediction for the current canvas and the ten signed class
; scores as bars about a zero axis (negative red, positive cyan, winner
; green; no winner colour on a tie).
dg12_draw proc near
 mov d12ShellTitle,offset dg12Title
 mov d12ShellSubtitle,offset dg12Subtitle
 mov d12ShellFooter,offset dg12Footer
 mov d12ShellNav,3
 call d12_shell
 jc dg12_draw_bad
 call d12_header_back
 jc dg12_draw_bad
 mov cx,144
 mov dx,88
 mov bx,208
 mov bp,288
 mov al,8
 mov ah,1
 call c12_panel
 jc dg12_draw_bad
 mov si,offset dg12CanvasHead
 mov cx,156
 mov dx,97
 mov bx,4
 mov al,15
 call c12_text
 jc dg12_draw_bad
 xor ax,ax
dg12_cell_loop:
 call dg12_draw_cell
 jc dg12_draw_bad
 inc ax
 cmp ax,35
 jb dg12_cell_loop
 mov si,offset dg12CanvasHint
 mov cx,156
 mov dx,358
 mov bx,1
 mov al,7
 call c12_text
 jc dg12_draw_bad
 mov cx,360
 mov dx,88
 mov bx,264
 mov bp,66
 mov al,8
 mov ah,1
 call c12_panel
 jc dg12_draw_bad
 mov si,offset dg12PredHead
 mov cx,372
 mov dx,96
 mov bx,4
 mov al,15
 call c12_text
 jc dg12_draw_bad
 cmp dModel,1
 je dg12_status_model
 mov si,offset dg12NoModel
 mov cx,372
 mov dx,118
 mov bx,1
 mov al,14
 call c12_text
 jc dg12_draw_bad
 jmp dg12_scores_panel
dg12_status_model:
 mov si,offset dg12DoneMsg
 mov al,10
 cmp dg12Stopped,1
 jne dg12_status_l1
 mov si,offset dg12StopMsg
 mov al,14
dg12_status_l1:
 mov cx,372
 mov dx,116
 mov bx,1
 call c12_text
 jc dg12_draw_bad
 add cx,c12TextWidth
 add cx,8
 mov ax,dEpoch
 mov bx,0f01h
 call c12_number
 jc dg12_draw_bad
 mov si,offset dg12ConvMsg
 mov al,10
 cmp dMist,0
 je dg12_status_l2
 mov si,offset dg12CapMsg
 mov al,14
 cmp dg12Stopped,1
 jne dg12_status_l2
 mov si,offset dg12PartMsg
dg12_status_l2:
 mov cx,372
 mov dx,134
 mov bx,1
 call c12_text
 jc dg12_draw_bad
dg12_scores_panel:
 mov cx,360
 mov dx,162
 mov bx,264
 mov bp,214
 mov al,8
 mov ah,1
 cmp dg12Msg,2
 jne dg12_pred_box
 mov al,11
dg12_pred_box:
 call c12_panel
 jc dg12_draw_bad
 mov si,offset dg12ScoreHead
 mov cx,372
 mov dx,170
 mov bx,4
 mov al,15
 call c12_text
 jc dg12_draw_bad
 cmp dg12Msg,2
 je dg12_pred_result
 cmp dg12Msg,1
 jne dg12_pred_none
 mov si,offset dg12BlankMsg
 mov cx,480
 mov dx,171
 mov bx,1
 mov al,14
 call c12_text
 jc dg12_draw_bad
 jmp dg12_bars
dg12_pred_none:
 cmp dModel,1
 jne dg12_pred_untrained
 mov si,offset dg12DrawHint
 mov cx,480
 mov dx,171
 mov bx,1
 mov al,7
 call c12_text
 jc dg12_draw_bad
 jmp dg12_bars
dg12_pred_untrained:
 mov si,offset dg12Dash
 mov cx,480
 mov dx,171
 mov bx,1
 mov al,7
 call c12_text
 jc dg12_draw_bad
 jmp dg12_bars
dg12_pred_result:
 cmp dTie,1
 je dg12_pred_tie
 mov ax,dBest
 mov cx,480
 mov dx,170
 mov bx,0A02h
 call c12_number
 jc dg12_draw_bad
 mov si,offset dg12UniqueMsg
 mov cx,500
 mov dx,171
 mov bx,1
 mov al,15
 call c12_text
 jc dg12_draw_bad
 jmp dg12_bars
dg12_pred_tie:
 mov si,offset dg12TieMsg
 mov cx,480
 mov dx,171
 mov bx,1
 mov al,14
 call c12_text
 jc dg12_draw_bad
dg12_bars:
 mov si,offset dg12NegLbl
 mov cx,406
 mov dx,192
 mov bx,1
 mov al,7
 call c12_text
 jc dg12_draw_bad
 mov si,offset dg12PosLbl
 mov cx,510
 mov dx,192
 mov bx,1
 mov al,7
 call c12_text
 jc dg12_draw_bad
 mov c12LineX0,470
 mov c12LineY0,192
 mov c12LineX1,470
 mov c12LineY1,372
 mov al,7
 call c12_line
 jc dg12_draw_bad
 mov dg12Index,0
dg12_score_loop:
 mov ax,dg12Index
 shl ax,1
 shl ax,1
 shl ax,1
 shl ax,1
 add ax,214
 mov dg12Y,ax
 mov al,7
 cmp dg12Msg,2
 jne dg12_lbl_col
 cmp dTie,0
 jne dg12_lbl_col
 mov bx,dg12Index
 cmp bx,dBest
 jne dg12_lbl_col
 mov al,10
dg12_lbl_col:
 mov ah,al
 mov al,1
 mov bx,ax
 mov ax,dg12Index
 mov cx,374
 mov dx,dg12Y
 call c12_number
 jc dg12_draw_bad
 cmp dg12Msg,2
 jne dg12_score_next
 mov bx,dg12Index
 shl bx,1
 shl bx,1
 mov ax,word ptr dScores[bx]
 mov dx,word ptr dScores[bx+2]
 mov dg12Score,ax
 mov dg12ScoreHi,dx
 ; Bar width = min(|signed 32-bit score|,28)*2, at most 56 px.
 or dx,dx
 js dg12_bar_neg
 jnz dg12_bar_pos_max
 or ax,ax
 jz dg12_score_val
 cmp ax,28
 jbe dg12_bar_pos_scale
dg12_bar_pos_max:
 mov ax,28
dg12_bar_pos_scale:
 shl ax,1
 jmp dg12_bar_pos_draw
dg12_bar_neg:
 not ax
 not dx
 add ax,1
 adc dx,0
 or dx,dx
 jnz dg12_bar_neg_max
 cmp ax,28
 jbe dg12_bar_neg_scale
dg12_bar_neg_max:
 mov ax,28
dg12_bar_neg_scale:
 shl ax,1
 mov cx,470
 sub cx,ax
 mov dx,dg12Y
 mov bx,ax
 mov bp,10
 mov al,12
 call c12_rect
 jc dg12_draw_bad
 jmp dg12_score_val
dg12_bar_pos_draw:
 mov cx,471
 mov dx,dg12Y
 mov bx,ax
 mov bp,10
 mov al,11
 cmp dTie,0
 jne dg12_bar_pos_col
 mov si,dg12Index
 cmp si,dBest
 jne dg12_bar_pos_col
 mov al,10
dg12_bar_pos_col:
 call c12_rect
 jc dg12_draw_bad
dg12_score_val:
 mov al,15
 cmp dTie,0
 jne dg12_val_col
 mov bx,dg12Index
 cmp bx,dBest
 jne dg12_val_col
 mov al,10
dg12_val_col:
 mov ah,al
 mov al,1
 mov bx,ax
 mov ax,dg12Score
 mov di,dg12ScoreHi
 mov cx,534
 mov dx,dg12Y
 call c12_wide
 jc dg12_draw_bad
dg12_score_next:
 inc dg12Index
 cmp dg12Index,10
 jb dg12_score_loop
 ; Four action buttons at y=388
 mov dg12Index,0
dg12_btn_loop:
 mov ax,dg12Index
 mov bx,120
 mul bx
 add ax,144
 mov cx,ax
 mov dx,388
 mov bp,32
 mov al,0
 mov si,dg12Index
 cmp si,dg12Focus
 jne dg12_btn_st
 mov al,1
dg12_btn_st:
 mov bx,dg12Index
 shl bx,1
 mov si,dg12BtnLabels[bx]
 mov di,dg12BtnBadges[bx]
 mov bx,112
 call c12_button
 jc dg12_draw_bad
 inc dg12Index
 cmp dg12Index,4
 jb dg12_btn_loop
 ; Message line below the buttons (background area: clear it first).
 mov cx,144
 mov dx,426
 mov bx,480
 mov bp,16
 xor al,al
 call c12_rect
 jc dg12_draw_bad
 cmp dg12Error,0
 je dg12_draw_ok
 mov si,offset dg12TrainErr
 mov cx,144
 mov dx,430
 mov bx,1
 mov al,12
 call c12_text
 jc dg12_draw_bad
dg12_draw_ok:
 clc
 ret
dg12_draw_bad:
 stc
 ret
dg12_draw endp

; AX = cell index 0..34: draw that canvas cell (state and cursor).
; Preserves all registers. CF on failure.
dg12_draw_cell proc near
 push ax
 push bx
 push cx
 push dx
 push bp
 mov bx,ax
 xor dx,dx
 mov cx,5
 div cx
 push dx
 mov cx,34
 mul cx
 add ax,118
 mov bp,ax
 pop ax
 mul cx
 add ax,162
 mov cx,ax
 mov dx,bp
 mov al,8
 mov ah,0
 cmp vGrid[bx],1
 jne dg12_dc_focus
 mov al,11
 mov ah,11
dg12_dc_focus:
 cmp bx,dg12Cursor
 jne dg12_dc_draw
 mov al,14
dg12_dc_draw:
 mov bx,30
 mov bp,30
 call c12_panel
 pop bp
 pop dx
 pop cx
 pop bx
 pop ax
 ret
dg12_draw_cell endp

dg12_weights_draw proc near
 mov d12ShellTitle,offset dg12WgtTitle
 mov d12ShellSubtitle,offset dg12WgtSub
 mov d12ShellFooter,offset dg12WgtSub
 mov d12ShellNav,3
 call d12_shell
 jc dg12_w_bad
 call d12_header_back
 jc dg12_w_bad
 mov cx,144
 mov dx,104
 mov bx,480
 mov bp,280
 mov al,8
 mov ah,1
 call c12_panel
 jc dg12_w_bad
 mov si,offset dg12WgtNeuronLbl
 mov cx,168
 mov dx,120
 mov bx,2
 mov al,11
 call c12_text
 jc dg12_w_bad
 mov ax,dg12Neuron
 mov cx,248
 mov dx,120
 mov bx,0f02h
 call c12_number
 jc dg12_w_bad
 ; 5x7 weights for dg12Neuron (72 bytes per neuron: 35 weights + 1 bias)
 mov ax,dg12Neuron
 mov bx,72
 mul bx
 mov si,ax
 mov dg12Index,0
dg12_w_loop:
 mov ax,dg12Index
 xor dx,dx
 mov bx,5
 div bx
 mov dg12Row,ax
 mov dg12Col,dx
 mov ax,dx
 mov bx,76
 mul bx
 add ax,176
 mov cx,ax
 mov ax,dg12Row
 mov bx,28
 mul bx
 add ax,156
 mov dx,ax
 mov bx,dg12Index
 shl bx,1
 add bx,si
 mov ax,dWeights[bx]
 mov bx,0f01h
 or ax,ax
 jz dg12_w_col
 jns dg12_w_pos
 mov bh,12
 jmp dg12_w_col
dg12_w_pos:
 mov bh,10
dg12_w_col:
 push si
 call c12_number
 pop si
 jc dg12_w_bad
 inc dg12Index
 cmp dg12Index,35
 jb dg12_w_loop
 mov si,offset dg12WgtBiasLbl
 mov cx,176
 mov dx,356
 mov bx,2
 mov al,7
 call c12_text
 jc dg12_w_bad
 mov ax,dg12Neuron
 mov bx,72
 mul bx
 mov bx,ax
 mov ax,dWeights[bx+70]
 mov cx,236
 mov dx,356
 mov bx,0f02h
 call c12_number
 jc dg12_w_bad
 mov si,offset dg12WgtKey
 mov cx,376
 mov dx,358
 mov bx,1
 mov al,7
 call c12_text
 jc dg12_w_bad
 clc
 ret
dg12_w_bad:
 stc
 ret
dg12_weights_draw endp
