; Draw an outlined panel at CX,DX with BX width and BP height.
g12_panel proc near
 mov al,8
 mov ah,1
 call c12_panel
 ret
g12_panel endp

; Main Gate Lab, backed solely by the active gate engine state. Every value
; shown (inputs, weights, bias, weighted sum, activation, prediction and the
; metrics) is read from the engine; nothing is precomputed for display.
; Layout (candidate 05): tabs; perceptron diagram with live values; results
; tiles and epoch cap field; actions; editable parameter fields.
g12_draw proc near
 mov d12ShellTitle,offset g12Title
 mov d12ShellSubtitle,offset g12Subtitle
 mov d12ShellFooter,offset g12Footer
 mov d12ShellNav,1
 call d12_shell
 jc g12_draw_bad
 call d12_header_back
 jc g12_draw_bad
 ; Engine-derived values used below.
 mov g12Accuracy,0
 mov g12Score,0
 mov g12ScoreHi,0
 mov g12Prediction,0
 cmp valid,1
 jne g12_values_done
 call trace_epoch
 mov ax,di
 mov bx,25
 mul bx
 mov g12Accuracy,ax
 mov ax,bits
 mov row,ax
 call score
 mov g12Score,ax
 mov g12ScoreHi,dx
 call activate
 mov g12Prediction,ax
g12_values_done:
 ; Gate tabs, label centred (g12TabOff).
 mov g12Index,0
g12_tab_loop:
 mov ax,g12Index
 mov bx,88
 mul bx
 add ax,144
 mov g12X,ax
 mov cx,ax
 mov dx,88
 mov bx,80
 mov bp,28
 mov al,8
 mov ah,1
 mov si,g12Index
 cmp si,choiceGate
 jne g12_tab_box
 mov al,11
 mov ah,3
g12_tab_box:
 call c12_panel
 jc g12_draw_bad
 mov bx,g12Index
 mov cl,g12TabOff[bx]
 xor ch,ch
 add cx,g12X
 shl bx,1
 mov si,gateNames[bx]
 mov dx,98
 mov bx,2
 mov al,15
 call c12_text
 jc g12_draw_bad
 inc g12Index
 cmp g12Index,5
 jb g12_tab_loop
 mov cx,144
 mov dx,128
 mov bx,232
 mov bp,196
 mov al,8
 mov ah,1
 call c12_panel
 jc g12_draw_bad
 mov cx,384
 mov dx,128
 mov bx,240
 mov bp,196
 mov al,8
 mov ah,1
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12Arch
 mov cx,152
 mov dx,137
 mov bx,4
 mov al,15
 call c12_text
 jc g12_draw_bad
 mov si,offset g12Results
 mov cx,392
 mov dx,137
 mov bx,4
 mov al,15
 call c12_text
 jc g12_draw_bad
 mov c12LineX0,208
 mov c12LineY0,189
 mov c12LineX1,260
 mov c12LineY1,220
 mov al,11
 call c12_line
 jc g12_draw_bad
 mov c12LineX0,208
 mov c12LineY0,261
 mov c12LineX1,260
 mov c12LineY1,236
 mov al,11
 call c12_line
 jc g12_draw_bad
 mov c12LineX0,312
 mov c12LineY0,228
 mov c12LineX1,328
 mov c12LineY1,228
 mov al,10
 call c12_line
 jc g12_draw_bad
 mov cx,160
 mov dx,172
 mov bx,48
 mov bp,34
 mov al,11
 mov ah,9
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12X1
 mov cx,166
 mov dx,185
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,bits
 shr ax,1
 mov cx,190
 mov dx,185
 mov bx,0F02h
 call c12_number
 jc g12_draw_bad
 mov cx,160
 mov dx,244
 mov bx,48
 mov bp,34
 mov al,11
 mov ah,9
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12X2
 mov cx,166
 mov dx,257
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,bits
 and ax,1
 mov cx,190
 mov dx,257
 mov bx,0F02h
 call c12_number
 jc g12_draw_bad
 mov si,offset g12WLabel1
 mov cx,214
 mov dx,160
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,w1
 mov cx,238
 mov dx,160
 mov bx,0B01h
 call c12_number
 jc g12_draw_bad
 mov si,offset g12WLabel2
 mov cx,214
 mov dx,284
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,w2
 mov cx,238
 mov dx,284
 mov bx,0B01h
 call c12_number
 jc g12_draw_bad
 mov cx,260
 mov dx,204
 mov bx,52
 mov bp,48
 mov al,11
 mov ah,9
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12Sum
 mov cx,274
 mov dx,210
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 cmp valid,1
 jne g12_z_none
 mov ax,g12Score
 mov di,g12ScoreHi
 mov cx,264
 mov dx,230
 mov bx,0F02h
 call c12_wide
 jc g12_draw_bad
 jmp g12_z_done
g12_z_none:
 mov si,offset g12Dash
 mov cx,282
 mov dx,230
 mov bx,2
 mov al,7
 call c12_text
 jc g12_draw_bad
g12_z_done:
 mov si,offset g12BLabel
 mov cx,262
 mov dx,262
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,bias
 mov cx,278
 mov dx,262
 mov bx,0B01h
 call c12_number
 jc g12_draw_bad
 mov si,offset g12Step
 mov cx,326
 mov dx,192
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov cx,328
 mov dx,210
 mov bx,36
 mov bp,36
 mov al,8
 mov ah,9
 cmp valid,1
 jne g12_y_panel
 cmp g12Prediction,1
 jne g12_y_panel
 mov al,10
 mov ah,2
g12_y_panel:
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12YLabel
 mov cx,333
 mov dx,214
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 cmp valid,1
 jne g12_y_none
 mov ax,g12Prediction
 mov cx,342
 mov dx,230
 mov bx,0F02h
 call c12_number
 jc g12_draw_bad
 jmp g12_y_done
g12_y_none:
 mov si,offset g12Dash
 mov cx,342
 mov dx,230
 mov bx,2
 mov al,7
 call c12_text
 jc g12_draw_bad
g12_y_done:
 cmp gate,4
 jne g12_eq
 cmp valid,1
 jne g12_eq
 cmp miss,0
 je g12_eq
 mov si,offset g12XorNote
 mov cx,152
 mov dx,302
 mov bx,1
 mov al,14
 call c12_text
 jc g12_draw_bad
 jmp g12_eq_done
g12_eq:
 mov si,offset g12EqLabel
 mov cx,160
 mov dx,302
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
g12_eq_done:
 mov cx,400
 mov dx,160
 mov bx,96
 mov bp,56
 mov al,8
 mov ah,0
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12Epoch
 mov cx,408
 mov dx,168
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov cx,508
 mov dx,160
 mov bx,96
 mov bp,56
 mov al,8
 mov ah,0
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12AccuracyLabel
 mov cx,516
 mov dx,168
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov cx,400
 mov dx,232
 mov bx,96
 mov bp,56
 mov al,8
 mov ah,0
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12Mistakes
 mov cx,408
 mov dx,240
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov cx,508
 mov dx,232
 mov bx,96
 mov bp,56
 mov al,8
 mov ah,0
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12Status
 mov cx,516
 mov dx,240
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 cmp valid,1
 je g12_tiles_model
 mov si,offset g12Dash
 mov cx,408
 mov dx,186
 mov bx,3
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov si,offset g12Dash
 mov cx,516
 mov dx,186
 mov bx,3
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov si,offset g12NoModel
 mov cx,408
 mov dx,262
 mov bx,2
 mov al,14
 call c12_text
 jc g12_draw_bad
 mov si,offset g12Dash
 mov cx,516
 mov dx,262
 mov bx,2
 mov al,7
 call c12_text
 jc g12_draw_bad
 jmp g12_tiles_done
g12_tiles_model:
 mov ax,epoch
 mov cx,408
 mov dx,186
 mov bx,0F03h
 call c12_number
 jc g12_draw_bad
 mov bh,0Eh
 cmp g12Accuracy,100
 jne g12_acc_col
 mov bh,0Ah
g12_acc_col:
 mov ax,g12Accuracy
 mov cx,516
 mov dx,186
 mov bl,3
 call c12_number
 jc g12_draw_bad
 cmp histCount,0
 je g12_mist_unknown
 mov bx,histCount
 dec bx
 xor ax,ax
 mov al,histMiss[bx]
 mov cx,408
 mov dx,258
 mov bx,0F03h
 call c12_number
 jc g12_draw_bad
 jmp g12_status_value
g12_mist_unknown:
 mov si,offset g12Unknown
 mov cx,408
 mov dx,262
 mov bx,2
 mov al,7
 call c12_text
 jc g12_draw_bad
g12_status_value:
 mov si,offset g12Converged
 mov al,10
 cmp miss,0
 je g12_status_render
 mov si,offset g12Capped
 mov al,14
 cmp loaded,0
 jne g12_status_render
 mov ax,epoch
 cmp ax,limit
 jae g12_status_capped
 mov si,offset g12Paused
g12_status_capped:
 mov al,14
g12_status_render:
 mov cx,516
 mov dx,262
 mov bx,1
 call c12_text
 jc g12_draw_bad
g12_tiles_done:
 mov si,offset g12CapLabel
 mov cx,400
 mov dx,298
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
; Four action buttons using c12_button.
 mov g12Index,0
g12_button_loop:
 mov ax,g12Index
 mov bx,120
 mul bx
 add ax,144
 mov cx,ax
 mov dx,340
 mov bp,32
 mov al,0
 mov si,g12Index
 cmp si,g12Focus
 jne g12_btn_state
 mov al,1
g12_btn_state:
 mov bx,g12Index
 shl bx,1
 mov si,g12BtnLabels[bx]
 mov di,g12BtnBadges[bx]
 mov bx,112
 call c12_button
 jc g12_draw_bad
 inc g12Index
 cmp g12Index,4
 jb g12_button_loop
 mov cx,144
 mov dx,384
 mov bx,480
 mov bp,60
 mov al,8
 mov ah,1
 call c12_panel
 jc g12_draw_bad
 call g12_param_fields
 jc g12_draw_bad
 mov si,offset g12Inputs
 mov cx,156
 mov dx,422
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,bits
 shr ax,1
 mov cx,276
 mov dx,422
 mov bx,0F01h
 call c12_number
 jc g12_draw_bad
 mov ax,bits
 and ax,1
 mov cx,292
 mov dx,422
 mov bx,0F01h
 call c12_number
 jc g12_draw_bad
 mov si,offset g12ScoreLabel
 mov cx,324
 mov dx,422
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 cmp valid,1
 jne g12_row2_none
 mov ax,g12Score
 mov di,g12ScoreHi
 mov cx,348
 mov dx,422
 mov bx,0F01h
 call c12_wide
 jc g12_draw_bad
 mov si,offset g12Predict
 mov cx,420
 mov dx,422
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,g12Prediction
 mov cx,516
 mov dx,422
 mov bx,0A01h
 call c12_number
 jc g12_draw_bad
 jmp g12_draw_message
g12_row2_none:
 mov si,offset g12Dash
 mov cx,348
 mov dx,422
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov si,offset g12NoModelHint
 mov cx,420
 mov dx,422
 mov bx,1
 mov al,14
 call c12_text
 jc g12_draw_bad
g12_draw_message:
 cmp g12Error,0
 je g12_draw_done
 mov si,offset g12Failure
 mov cx,500
 mov dx,422
 mov bx,1
 mov al,12
 call c12_text
 jc g12_draw_bad
g12_draw_done:
 call g12_edit_draw
 ret
g12_draw_bad:
 stc
 ret
g12_draw endp

; Editable parameter fields W1, W2, Bias (bottom panel) and the epoch cap
; (results panel). Not editing: boxes show the engine values. Editing: the
; active box is cyan with the draft and caret; the others show their drafts.
; CF on failure.
g12_param_fields proc near
 push si
 mov si,offset g12W1
 mov cx,156
 mov dx,395
 mov bx,1
 mov al,7
 call c12_text
 jc g12_pf_bad
 mov si,offset g12W2
 mov cx,268
 mov dx,395
 mov bx,1
 mov al,7
 call c12_text
 jc g12_pf_bad
 mov si,offset g12Bias
 mov cx,384
 mov dx,395
 mov bx,1
 mov al,7
 call c12_text
 jc g12_pf_bad
 xor si,si
g12_pf_loop:
 mov cx,g12FieldX[si]
 mov dx,g12FieldY[si]
 mov bx,g12FieldW[si]
 mov bp,g12FieldH[si]
 xor al,al
 cmp g12Edit,0
 je g12_pf_box
 mov ax,si
 shr ax,1
 cmp ax,g12EdField
 mov al,0
 jne g12_pf_box
 mov al,1
g12_pf_box:
 push ax
 call ed_draw_box
 pop ax
 jc g12_pf_bad
 add cx,4
 add dx,5
 mov bx,1
 cmp al,1
 je g12_pf_active
 mov ax,g12Draft[si]
 cmp g12Edit,0
 jne g12_pf_value
 mov ax,w1
 cmp si,0
 je g12_pf_value
 mov ax,w2
 cmp si,2
 je g12_pf_value
 mov ax,bias
 cmp si,4
 je g12_pf_value
 mov ax,choiceLimit
g12_pf_value:
 mov bh,15
 call c12_number
 jc g12_pf_bad
 jmp g12_pf_next
g12_pf_active:
 call ed_draw_text
 jc g12_pf_bad
g12_pf_next:
 add si,2
 cmp si,8
 jb g12_pf_loop
 pop si
 clc
 ret
g12_pf_bad:
 pop si
 stc
 ret
g12_param_fields endp
