; Draw an outlined panel at CX,DX with BX width and BP height.
g12_panel proc near
 mov al,8
 mov ah,1
 call c12_panel
 ret
g12_panel endp

; Main Gate Lab, backed solely by the active gate engine state.
g12_draw proc near
 mov d12ShellTitle,offset g12Title
 mov d12ShellSubtitle,offset g12Subtitle
 mov d12ShellFooter,offset g12Footer
 mov d12ShellNav,1
 call d12_shell
 jc g12_draw_bad
 call d12_header_back
 jc g12_draw_bad
 mov si,offset g12LimitLabel
 mov cx,472
 mov dx,72
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 ; Clear the cap value area: the screen is not cleared between redraws.
 mov cx,549
 mov dx,68
 mov bx,44
 mov bp,16
 xor al,al
 call c12_rect
 jc g12_draw_bad
 mov ax,choiceLimit
 mov cx,552
 mov dx,72
 mov bx,0f01h
 call c12_number
 jc g12_draw_bad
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
 shl bx,1
 mov si,gateNames[bx]
 mov cx,g12X
 add cx,14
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
 call g12_panel
 jc g12_draw_bad
 mov cx,384
 mov dx,128
 mov bx,240
 mov bp,196
 call g12_panel
 jc g12_draw_bad
 mov si,offset g12Arch
 mov cx,152
 mov dx,138
 mov bx,2
 mov al,15
 call c12_text
 jc g12_draw_bad
 mov si,offset g12Results
 mov cx,392
 mov dx,138
 mov bx,2
 mov al,15
 call c12_text
 jc g12_draw_bad
 ; Perceptron nodes and diagonal wires using c12_line.
 mov c12LineX0,208
 mov c12LineY0,188
 mov c12LineX1,260
 mov c12LineY1,222
 mov al,11
 call c12_line
 jc g12_draw_bad
 mov c12LineX0,208
 mov c12LineY0,260
 mov c12LineX1,260
 mov c12LineY1,234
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
 ; X1 node (160, 172) 48x34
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
 mov dx,176
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,bits
 shr ax,1
 mov cx,178
 mov dx,188
 mov bx,0f02h
 call c12_number
 jc g12_draw_bad
 ; X2 node (160, 244) 48x34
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
 mov dx,248
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,bits
 and ax,1
 mov cx,178
 mov dx,260
 mov bx,0f02h
 call c12_number
 jc g12_draw_bad
 ; SUM node (260, 208) 52x40
 mov cx,260
 mov dx,208
 mov bx,52
 mov bp,40
 mov al,11
 mov ah,9
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12Sum
 mov cx,272
 mov dx,220
 mov bx,2
 mov al,15
 call c12_text
 jc g12_draw_bad
 ; Equation label at bottom of architecture panel
 mov si,offset g12EqLabel
 mov cx,160
 mov dx,298
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 ; Four metric tiles inside Training results.
 mov cx,400
 mov dx,160
 mov bx,96
 mov bp,56
 mov al,8
 mov ah,0
 call c12_panel
 jc g12_draw_bad
 mov cx,508
 mov dx,160
 mov bx,96
 mov bp,56
 mov al,8
 mov ah,0
 call c12_panel
 jc g12_draw_bad
 mov cx,400
 mov dx,232
 mov bx,96
 mov bp,56
 mov al,8
 mov ah,0
 call c12_panel
 jc g12_draw_bad
 mov cx,508
 mov dx,232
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
 mov si,offset g12AccuracyLabel
 mov cx,516
 mov dx,168
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov si,offset g12Mistakes
 mov cx,408
 mov dx,240
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov si,offset g12Status
 mov cx,516
 mov dx,240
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
 mov bx,112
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
 ; Bottom parameter and live prediction panel (144,384) 480x60
 mov cx,144
 mov dx,384
 mov bx,480
 mov bp,60
 call g12_panel
 jc g12_draw_bad
 ; Y node default (before valid check)
 mov cx,328
 mov dx,210
 mov bx,36
 mov bp,36
 mov al,8
 mov ah,0
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12YLabel
 mov cx,340
 mov dx,214
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 cmp valid,1
 je g12_model_values
 mov si,offset g12NoModel
 mov cx,408
 mov dx,264
 mov bx,2
 mov al,14
 call c12_text
 jc g12_draw_bad
 mov si,offset g12NoModel
 mov cx,156
 mov dx,396
 mov bx,2
 mov al,14
 call c12_text
 jc g12_draw_bad
 jmp g12_draw_message
g12_model_values:
 ; Current model accuracy is recalculated from its truth table.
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
 ; Highlight Y node according to actual prediction (green=1, slate=0)
 mov cx,328
 mov dx,210
 mov bx,36
 mov bp,36
 mov al,8
 mov ah,9
 cmp g12Prediction,1
 jne g12_y_panel
 mov al,10
 mov ah,2
g12_y_panel:
 call c12_panel
 jc g12_draw_bad
 mov si,offset g12YLabel
 mov cx,340
 mov dx,214
 mov bx,1
 mov al,15
 call c12_text
 jc g12_draw_bad
 mov ax,g12Prediction
 mov cx,340
 mov dx,228
 mov bx,0f02h
 call c12_number
 jc g12_draw_bad
 ; Metric tile values
 mov ax,epoch
 mov cx,408
 mov dx,184
 mov bx,0f03h
 call c12_number
 jc g12_draw_bad
 mov ax,g12Accuracy
 mov cx,516
 mov dx,184
 mov bx,0a03h
 call c12_number
 jc g12_draw_bad
 cmp histCount,0
 je g12_mist_unknown
 mov bx,histCount
 dec bx
 xor ax,ax
 mov al,histMiss[bx]
 mov cx,408
 mov dx,256
 mov bx,0f03h
 call c12_number
 jc g12_draw_bad
 jmp g12_status_value
g12_mist_unknown:
 mov si,offset g12Unknown
 mov cx,408
 mov dx,256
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
 mov dx,256
 mov bx,1
 call c12_text
 jc g12_draw_bad
 ; Real parameters and interactive input/prediction values.
 mov si,offset g12W1
 mov cx,156
 mov dx,394
 mov bx,2
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,w1
 mov cx,190
 mov dx,394
 mov bx,0f02h
 call c12_number
 jc g12_draw_bad
 mov si,offset g12W2
 mov cx,250
 mov dx,394
 mov bx,2
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,w2
 mov cx,284
 mov dx,394
 mov bx,0f02h
 call c12_number
 jc g12_draw_bad
 mov si,offset g12Bias
 mov cx,344
 mov dx,394
 mov bx,2
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,bias
 mov cx,394
 mov dx,394
 mov bx,0f02h
 call c12_number
 jc g12_draw_bad
 ; Inputs, Score, Prediction on row 2
 mov si,offset g12Inputs
 mov cx,156
 mov dx,418
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,bits
 shr ax,1
 mov cx,250
 mov dx,418
 mov bx,0f02h
 call c12_number
 jc g12_draw_bad
 mov ax,bits
 and ax,1
 mov cx,274
 mov dx,418
 mov bx,0f02h
 call c12_number
 jc g12_draw_bad
 mov si,offset g12ScoreLabel
 mov cx,316
 mov dx,418
 mov bx,1
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,g12Score
 mov di,g12ScoreHi
 mov cx,370
 mov dx,418
 mov bx,0f02h
 call c12_wide
 jc g12_draw_bad
 mov si,offset g12Predict
 mov cx,446
 mov dx,418
 mov bx,2
 mov al,7
 call c12_text
 jc g12_draw_bad
 mov ax,g12Prediction
 mov cx,500
 mov dx,418
 mov bx,0a02h
 call c12_number
 jc g12_draw_bad
 ; Explicit XOR non-separability notice if gate==4 and miss!=0
 cmp gate,4
 jne g12_draw_message
 cmp miss,0
 je g12_draw_message
 mov si,offset g12XorNote
 mov cx,450
 mov dx,394
 mov bx,0
 mov al,14
 call c12_text
 jc g12_draw_bad
g12_draw_message:
 cmp g12Error,0
 je g12_draw_done
 mov si,offset g12Failure
 mov cx,524
 mov dx,418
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
