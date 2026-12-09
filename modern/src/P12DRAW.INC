; 2D linear classification Mode 12h renderer.
; Plot region: (144,88) size 296x288. Origin (0,0) at (292,232), 12 px/unit.

p12_draw proc near
 mov d12ShellTitle,offset p12Title
 mov d12ShellSubtitle,offset p12Subtitle
 mov d12ShellFooter,offset p12Footer
 mov d12ShellNav,2
 call d12_shell
 jc p12_draw_bad
 call d12_header_back
 jc p12_draw_bad
 ; Scatter plot panel (144,88) 296x288
 mov cx,144
 mov dx,88
 mov bx,296
 mov bp,288
 mov al,8
 mov ah,1
 call c12_panel
 jc p12_draw_bad
 mov si,offset p12PlotHead
 mov cx,154
 mov dx,96
 mov bx,1
 mov al,15
 call c12_text
 jc p12_draw_bad
 ; Subtle grid lines at -8, -4, +4, +8
 ; Vertical: x = 196, 244, 340, 388; y = 136..328
 mov c12LineY0,136
 mov c12LineY1,328
 mov c12LineX0,196
 mov c12LineX1,196
 mov al,8
 call c12_line
 jc p12_draw_bad
 mov c12LineX0,244
 mov c12LineX1,244
 call c12_line
 jc p12_draw_bad
 mov c12LineX0,340
 mov c12LineX1,340
 call c12_line
 jc p12_draw_bad
 mov c12LineX0,388
 mov c12LineX1,388
 call c12_line
 jc p12_draw_bad
 ; Horizontal: y = 136, 184, 280, 328; x = 196..388
 mov c12LineX0,196
 mov c12LineX1,388
 mov c12LineY0,136
 mov c12LineY1,136
 call c12_line
 jc p12_draw_bad
 mov c12LineY0,184
 mov c12LineY1,184
 call c12_line
 jc p12_draw_bad
 mov c12LineY0,280
 mov c12LineY1,280
 call c12_line
 jc p12_draw_bad
 mov c12LineY0,328
 mov c12LineY1,328
 call c12_line
 jc p12_draw_bad
 ; Main X and Y axes (x=292, y=232)
 mov c12LineX0,292
 mov c12LineX1,292
 mov c12LineY0,132
 mov c12LineY1,332
 mov al,7
 call c12_line
 jc p12_draw_bad
 mov c12LineX0,192
 mov c12LineX1,392
 mov c12LineY0,232
 mov c12LineY1,232
 mov al,7
 call c12_line
 jc p12_draw_bad
 ; Axis tick labels (every 4 units) and axis names.
 mov si,offset p12TickM8
 mov cx,188
 mov dx,336
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov si,offset p12TickM4
 mov cx,236
 mov dx,336
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov si,offset p12Tick0
 mov cx,289
 mov dx,336
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov si,offset p12TickP4
 mov cx,332
 mov dx,336
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov si,offset p12TickP8
 mov cx,380
 mov dx,336
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov si,offset p12TickP8
 mov cx,170
 mov dx,131
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov si,offset p12TickP4
 mov cx,170
 mov dx,179
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov si,offset p12TickM4
 mov cx,170
 mov dx,275
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov si,offset p12TickM8
 mov cx,170
 mov dx,323
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov si,offset p12AxisX
 mov cx,398
 mov dx,227
 mov bx,1
 mov al,15
 call c12_text
 jc p12_draw_bad
 mov si,offset p12AxisY
 mov cx,298
 mov dx,118
 mov bx,1
 mov al,15
 call c12_text
 jc p12_draw_bad
 ; Decision boundary if trained (pointEpoch != 0 and pointW+2 != 0)
 cmp pointEpoch,0
 je p12_draw_train_pts
 cmp pointW+2,0
 je p12_draw_train_pts
 mov p12HasPrev,0
 mov p12Index,196
p12_bnd_loop:
 ; dx_scaled = p12Index - 292 (in 12ths of a unit)
 ; num = -(pointW * dx_scaled + pointW+4 * 12)
 mov ax,p12Index
 sub ax,292
 imul pointW
 mov bx,ax
 mov ax,pointW+4
 mov cx,12
 imul cx
 add ax,bx
 neg ax
 cwd
 idiv pointW+2
 mov bx,232
 sub bx,ax
 cmp bx,136
 jl p12_bnd_skip
 cmp bx,328
 jg p12_bnd_skip
 cmp p12HasPrev,0
 je p12_bnd_first
 mov ax,p12PrevX
 mov c12LineX0,ax
 mov ax,p12PrevY
 mov c12LineY0,ax
 mov ax,p12Index
 mov c12LineX1,ax
 mov c12LineY1,bx
 mov al,11
 call c12_line
 jc p12_draw_bad
p12_bnd_first:
 mov ax,p12Index
 mov p12PrevX,ax
 mov p12PrevY,bx
 mov p12HasPrev,1
 jmp p12_bnd_next
p12_bnd_skip:
 mov p12HasPrev,0
p12_bnd_next:
 add p12Index,2
 cmp p12Index,388
 jbe p12_bnd_loop
p12_draw_train_pts:
 ; 8 training points: solid 6x6 squares (red=0, green=1)
 mov si,offset trainPts
p12_train_pt_loop:
 cmp si,offset trainEnd
 jae p12_draw_test_pts
 mov al,[si]
 cbw
 mov bx,12
 imul bx
 add ax,292
 sub ax,3
 mov p12X,ax
 mov al,[si+1]
 cbw
 mov bx,12
 imul bx
 mov cx,232
 sub cx,ax
 sub cx,3
 mov p12Y,cx
 mov al,12
 cmp byte ptr [si+2],1
 jne p12_train_col
 mov al,10
p12_train_col:
 mov cx,p12X
 mov dx,p12Y
 mov bx,6
 mov bp,6
 call c12_rect
 jc p12_draw_bad
 add si,3
 jmp p12_train_pt_loop
p12_draw_test_pts:
 ; 6 test points: hollow 6x6 squares
 mov si,offset testPts
p12_test_pt_loop:
 cmp si,offset testEnd
 jae p12_draw_user_pt
 mov al,[si]
 cbw
 mov bx,12
 imul bx
 add ax,292
 sub ax,3
 mov p12X,ax
 mov al,[si+1]
 cbw
 mov bx,12
 imul bx
 mov cx,232
 sub cx,ax
 sub cx,3
 mov p12Y,cx
 mov al,12
 cmp byte ptr [si+2],1
 jne p12_test_col
 mov al,10
p12_test_col:
 mov ah,1
 mov cx,p12X
 mov dx,p12Y
 mov bx,6
 mov bp,6
 call c12_panel
 jc p12_draw_bad
 add si,3
 jmp p12_test_pt_loop
p12_draw_user_pt:
 cmp p12Ready,1
 jne p12_draw_legend
 mov al,coordPair
 cmp p12EditMode,1
 jne p12_draw_x_value
 mov al,p12Draft
p12_draw_x_value:
 cbw
 mov bx,12
 imul bx
 add ax,292
 mov p12X,ax
 mov al,coordPair+1
 cmp p12EditMode,1
 jne p12_draw_y_value
 mov al,p12Draft+1
p12_draw_y_value:
 cbw
 mov bx,12
 imul bx
 mov cx,232
 sub cx,ax
 mov p12Y,cx
 mov ax,p12X
 sub ax,5
 mov c12LineX0,ax
 add ax,10
 mov c12LineX1,ax
 mov ax,p12Y
 mov c12LineY0,ax
 mov c12LineY1,ax
 mov al,14
 call c12_line
 jc p12_draw_bad
 mov ax,p12X
 mov c12LineX0,ax
 mov c12LineX1,ax
 mov ax,p12Y
 sub ax,5
 mov c12LineY0,ax
 add ax,10
 mov c12LineY1,ax
 mov al,14
 call c12_line
 jc p12_draw_bad
p12_draw_legend:
 ; Legend row (8 px spacing grid), drawn in the plot panel.
 mov cx,154
 mov dx,359
 mov bx,6
 mov bp,6
 mov al,12
 call c12_rect
 jc p12_draw_bad
 mov si,offset p12LegC0
 mov cx,163
 mov dx,356
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov cx,227
 mov dx,359
 mov bx,6
 mov bp,6
 mov al,10
 call c12_rect
 jc p12_draw_bad
 mov si,offset p12LegC1
 mov cx,236
 mov dx,356
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov c12LineX0,300
 mov c12LineX1,310
 mov c12LineY0,362
 mov c12LineY1,362
 mov al,11
 call c12_line
 jc p12_draw_bad
 mov si,offset p12LegBnd
 mov cx,314
 mov dx,356
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov cx,386
 mov dx,359
 mov bx,6
 mov bp,6
 mov al,15
 mov ah,1
 call c12_panel
 jc p12_draw_bad
 mov si,offset p12LegTest
 mov cx,395
 mov dx,356
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 ; Right top: Model parameters panel (448,88) 176x112
 mov cx,448
 mov dx,88
 mov bx,176
 mov bp,112
 mov al,8
 mov ah,1
 call c12_panel
 jc p12_draw_bad
 mov si,offset p12ParamHead
 mov cx,458
 mov dx,96
 mov bx,1
 mov al,15
 call c12_text
 jc p12_draw_bad
 cmp pointEpoch,0
 jne p12_show_params
 mov si,offset p12NotTrained
 mov cx,458
 mov dx,124
 mov bx,1
 mov al,14
 call c12_text
 jc p12_draw_bad
 jmp p12_input_panel
p12_show_params:
 mov si,offset p12EpochLbl
 mov cx,458
 mov dx,118
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov ax,pointEpoch
 mov cx,522
 mov dx,118
 mov bx,0f01h
 call c12_number
 jc p12_draw_bad
 mov si,offset p12W1Lbl
 mov cx,458
 mov dx,138
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov ax,pointW
 mov cx,522
 mov dx,138
 mov bx,0f01h
 call c12_number
 jc p12_draw_bad
 mov si,offset p12W2Lbl
 mov cx,458
 mov dx,158
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov ax,pointW+2
 mov cx,522
 mov dx,158
 mov bx,0f01h
 call c12_number
 jc p12_draw_bad
 mov si,offset p12BiasLbl
 mov cx,458
 mov dx,178
 mov bx,1
 mov al,7
 call c12_text
 jc p12_draw_bad
 mov ax,pointW+4
 mov cx,522
 mov dx,178
 mov bx,0f01h
 call c12_number
 jc p12_draw_bad
p12_input_panel:
 call p12_draw_input
 jc p12_draw_bad
p12_draw_buttons:
 mov p12Index,0
p12_btn_loop:
 mov ax,p12Index
 mov bx,120
 mul bx
 add ax,144
 mov cx,ax
 mov dx,388
 mov bp,32
 mov al,0
 mov si,p12Index
 cmp si,p12Focus
 jne p12_btn_st
 mov al,1
p12_btn_st:
 mov bx,p12Index
 shl bx,1
 mov si,p12BtnLabels[bx]
 mov di,p12BtnBadges[bx]
 mov bx,112
 call c12_button
 jc p12_draw_bad
 inc p12Index
 cmp p12Index,4
 jb p12_btn_loop
 clc
 ret
p12_draw_bad:
 stc
 ret
p12_draw endp

p12_table_draw proc near
 mov d12ShellTitle,offset p12TblTitle
 mov d12ShellSubtitle,offset p12TblBack
 mov d12ShellFooter,offset p12TblBack
 mov d12ShellNav,2
 call d12_shell
 jc p12_tbl_bad
 call d12_header_back
 jc p12_tbl_bad
 mov cx,144
 mov dx,104
 mov bx,480
 mov bp,280
 mov al,8
 mov ah,1
 call c12_panel
 jc p12_tbl_bad
 mov si,offset p12TblCols
 mov cx,168
 mov dx,124
 mov bx,1
 mov al,11
 call c12_text
 jc p12_tbl_bad
 mov p12Index,0
p12_tbl_row:
 mov ax,p12Index
 mov bx,3
 mul bx
 add ax,offset testPts
 mov si,ax
 mov ax,p12Index
 mov bx,34
 mul bx
 add ax,158
 mov p12Y,ax
 push si
 mov al,[si]
 cbw
 mov cx,168
 mov dx,p12Y
 mov bx,0f01h
 call c12_number
 jc p12_tbl_pop_bad
 pop si
 push si
 mov al,[si+1]
 cbw
 mov cx,224
 mov dx,p12Y
 mov bx,0f01h
 call c12_number
 jc p12_tbl_pop_bad
 pop si
 push si
 xor ax,ax
 mov al,[si+2]
 mov cx,280
 mov dx,p12Y
 mov bx,0f01h
 call c12_number
 jc p12_tbl_pop_bad
 pop si
 cmp pointEpoch,0
 je p12_tbl_next
 call point_score
 push dx
 push ax
 mov cx,352
 mov dx,p12Y
 mov bx,0f01h
 call c12_number
 pop ax
 pop dx
 jc p12_tbl_bad
 call activate
 mov cx,432
 mov dx,p12Y
 mov bx,0a01h
 call c12_number
 jc p12_tbl_bad
p12_tbl_next:
 inc p12Index
 cmp p12Index,6
 jb p12_tbl_row
 clc
 ret
p12_tbl_pop_bad:
 pop si
p12_tbl_bad:
 stc
 ret
p12_table_draw endp

; Signed input panel (448,208) 176x168: X/Y fields, score, prediction,
; editor hint or validation error. Drawn alone while typing.
p12_draw_input proc near
 mov cx,448
 mov dx,208
 mov bx,176
 mov bp,168
 mov al,8
 mov ah,1
 cmp p12EditMode,0
 je p12_in_box
 mov al,11
 mov ah,1
p12_in_box:
 call c12_panel
 jc p12_in_bad
 mov si,offset p12InputHead
 mov cx,458
 mov dx,216
 mov bx,1
 mov al,15
 call c12_text
 jc p12_in_bad
 mov si,offset p12XLbl
 mov cx,458
 mov dx,241
 mov bx,1
 mov al,7
 call c12_text
 jc p12_in_bad
 mov si,offset p12YLbl
 mov cx,458
 mov dx,265
 call c12_text
 jc p12_in_bad
 xor si,si
p12_in_field:
 cmp p12EditMode,0
 je p12_in_value
 ; Editing: both fields are boxes; the active one shows the typed text.
 mov cx,546
 mov ax,si
 mov dx,24
 mul dx
 add ax,236
 mov dx,ax
 mov bx,56
 mov bp,20
 xor ax,ax
 mov al,p12EditField
 cmp ax,si
 mov al,0
 jne p12_in_editbox
 mov al,1
p12_in_editbox:
 call ed_draw_box
 jc p12_in_bad
 add cx,4
 add dx,5
 mov bx,1
 cmp al,1
 jne p12_in_draft
 call ed_draw_text
 jc p12_in_bad
 jmp p12_in_next
p12_in_draft:
 mov al,p12Draft[si]
 cbw
 mov bx,0f01h
 call c12_number
 jc p12_in_bad
 jmp p12_in_next
p12_in_value:
 mov al,coordPair[si]
 cbw
 mov cx,550
 push ax
 mov ax,si
 mov dx,24
 mul dx
 add ax,241
 mov dx,ax
 pop ax
 mov bx,0f01h
 call c12_number
 jc p12_in_bad
p12_in_next:
 inc si
 cmp si,2
 jb p12_in_field
 cmp pointEpoch,0
 je p12_input_status
 cmp p12Ready,1
 jne p12_input_status
 mov si,offset coordPair
 call point_score
 mov p12Score,ax
 call activate
 mov p12Guess,ax
 mov si,offset p12ScoreLbl
 mov cx,458
 mov dx,294
 mov bx,1
 mov al,7
 call c12_text
 jc p12_in_bad
 mov ax,p12Score
 mov cx,550
 mov dx,294
 mov bx,0f01h
 call c12_number
 jc p12_in_bad
 mov si,offset p12PredLbl
 mov cx,458
 mov dx,316
 mov bx,1
 mov al,7
 call c12_text
 jc p12_in_bad
 mov ax,p12Guess
 mov cx,550
 mov dx,316
 mov bx,0c01h
 cmp ax,1
 jne p12_pred_col
 mov bh,10
p12_pred_col:
 call c12_number
 jc p12_in_bad
p12_input_status:
 cmp p12EditMode,1
 jne p12_chk_error
 cmp edErr,0
 je p12_edit_hint_draw
 mov cx,456
 mov dx,348
 call ed_draw_error
 jc p12_in_bad
 jmp p12_in_ok
p12_edit_hint_draw:
 mov si,offset p12EditHint
 mov cx,456
 mov dx,338
 mov bx,1
 mov al,14
 call c12_text
 jc p12_in_bad
 mov si,offset p12EditHint2
 mov cx,456
 mov dx,354
 call c12_text
 jc p12_in_bad
 jmp p12_in_ok
p12_chk_error:
 cmp p12Error,0
 je p12_in_ok
 mov si,offset p12BadInput
 mov cx,458
 mov dx,348
 mov bx,1
 mov al,12
 call c12_text
 jc p12_in_bad
p12_in_ok:
 clc
 ret
p12_in_bad:
 stc
 ret
p12_draw_input endp
