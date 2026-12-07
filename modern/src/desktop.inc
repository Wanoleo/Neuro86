; All screen dispatch returns here; no nested page loops.
desktop proc near
    mov graphical,1
    push es
    mov ax,1130h
    mov bh,3
    int 10h
    mov fontSeg,es
    mov fontOfs,bp
    pop es
    mov ah,0fh
    int 10h
    and al,7fh
    mov savedMode,al
    mov ax,13h
    int 10h
    call set_theme
    call dashboard
    cmp guided,1
    je desk_loop
    push es
    mov ax,3533h
    int 21h
    mov ax,es
    or ax,bx
    pop es
    jz desk_loop
    xor ax,ax
    int 33h
    or ax,ax
    jz desk_loop
    mov mouseOK,1
desk_loop:
    call next_event
    cmp al,27
    je desk_escape
    cmp vScreen,9
    je confirm_key
    cmp al,'?'
    je show_help
    cmp vScreen,13
    je coordinate_key
    cmp vScreen,1
    jne not_plot
    or al,20h
    cmp al,'e'
    je show_coordinate
    cmp al,'v'
    jne desk_loop
    call point_table
    jmp desk_loop
not_plot:
    cmp vScreen,11
    jne not_table
    or al,20h
    cmp al,'p'
    je show_points
    jmp desk_loop
not_table:
    cmp vScreen,12
    jne not_weights
    cmp al,'0'
    jb desk_loop
    cmp al,'9'
    ja desk_loop
    sub al,'0'
    xor ah,ah
    mov neuronView,ax
    call weight_page
    jmp desk_loop
not_weights:
    cmp vScreen,4
    je drawing_key
    cmp vScreen,5
    je gate_key
    cmp vScreen,7
    je file_key
    cmp vScreen,0
    jne desk_loop
    cmp al,13
    je focused_open
    cmp ah,4bh
    je focus_previous
    cmp ah,4dh
    je focus_next
    cmp ah,48h
    je focus_up
    cmp ah,50h
    je focus_down
    jmp shortcut
focus_previous:
    cmp focusCard,0
    je desk_loop
    dec focusCard
    jmp redraw_focus
focus_next:
    cmp focusCard,5
    je desk_loop
    inc focusCard
    jmp redraw_focus
focus_up:
    cmp focusCard,2
    jb desk_loop
    sub focusCard,2
    jmp redraw_focus
focus_down:
    cmp focusCard,4
    jae desk_loop
    add focusCard,2
redraw_focus:
    call dashboard
    jmp desk_loop
focused_open:
    mov bx,focusCard
    mov al,themeKeys[bx]
shortcut:
    or al,20h
    cmp al,'g'
    je show_gate
    cmp al,'t'
    je show_chart
    cmp al,'i'
    je show_inspect
    cmp al,'p'
    je show_points
    cmp al,'d'
    je show_draw
    cmp al,'h'
    je show_heat
    cmp al,'f'
    je show_files
    jmp desk_loop
desk_escape:
    cmp vScreen,0
    jne desk_back
    mov action,3
    jmp ask_confirm
desk_back:
    mov notice,0
    call dashboard
    jmp desk_loop
show_chart:
    call chart_page
    jmp desk_loop
show_inspect:
    call inspect_page
    jmp desk_loop
show_points:
    call points
    jc training_failed
    call plot_page
    jmp desk_loop
show_draw:
    call grid_page

    jmp desk_loop
drawing_key:
    cmp al,'w'
    je open_weights
    cmp al,'W'
    jne draw_train
open_weights:
    cmp dModel,1
    jne show_draw
    call weight_page
    jmp desk_loop
draw_train:
    cmp al,'R'
    je digit_run
    cmp al,'r'
    je digit_run
    call grid_key
    jmp desk_loop
digit_run:
    mov progressKind,2
    call progress_panel
    call digit_train
    jc training_failed
    mov gridMsg,0
    jmp show_draw
training_failed:
    mov notice,offset failedText
    jmp show_files
show_heat:
    call heat_page
    jmp desk_loop
show_gate:
    call gate_page
    jmp desk_loop
gate_key:
    cmp al,'s'
    je gate_step
    cmp al,'S'
    je gate_step
    cmp al,'r'
    je gate_reset
    cmp al,'R'
    je gate_reset
    cmp al,'v'
    je show_truth
    cmp al,'1'
    jne toggle_second
    xor bits,2
    jmp show_gate
toggle_second:
    cmp al,'2'
    jne gate_left
    xor bits,1
    jmp show_gate
gate_left:
    cmp ah,4bh
    jne gate_right
    cmp choiceGate,0
    je desk_loop
    dec choiceGate
    jmp show_gate
gate_right:
    cmp ah,4dh
    jne gate_minus
    cmp choiceGate,4
    je desk_loop
    inc choiceGate
    jmp show_gate
gate_minus:
    cmp al,'-'
    jne gate_plus
    cmp choiceLimit,1
    je desk_loop
    dec choiceLimit
    jmp show_gate
gate_plus:
    cmp al,'+'
    jne gate_start
    cmp choiceLimit,100
    je desk_loop
    inc choiceLimit
    jmp show_gate
gate_start:
    mov progressKind,1
    cmp al,13
    jne desk_loop
    call progress_panel
    mov ax,choiceGate
    mov gate,ax
    mov ax,choiceLimit
    mov limit,ax
    mov loaded,0
    mov stepMode,0
    call train
    jc training_failed
    jmp show_gate
gate_reset:
    call reset_gate
    jmp show_gate
gate_step:
    mov ax,choiceGate
    cmp ax,gate
    je same_step_gate
    call reset_gate
same_step_gate:
    mov ax,choiceGate
    mov gate,ax
    mov ax,choiceLimit
    mov limit,ax
    mov stepMode,1
    mov progressKind,1
    call progress_panel
    call train
    mov stepMode,0
    jc training_failed
    jmp show_gate
show_truth:
    call truth_page
    jmp desk_loop
show_help:
    call help_page
    jmp desk_loop
show_coordinate:
    call coordinate_page
    jmp desk_loop
coordinate_key:
    call edit_coordinate
    jmp desk_loop
show_files:
    call files_page
    jmp desk_loop
file_key:
    or al,20h
    cmp al,'l'
    jne file_save
    mov action,2
    jmp ask_confirm
file_save:
    cmp al,'s'
    jne desk_loop
    cmp valid,1
    je file_ready
    mov notice,offset noGateText
    jmp show_files
file_ready:
    mov action,1
ask_confirm:
    call confirm_page
    jmp desk_loop
confirm_key:
    cmp al,13
    je confirmed
    or al,20h
    cmp al,'n'
    jne desk_loop
    cmp action,3
    je desk_back
    jmp show_files
confirmed:
    cmp action,3
    je leave_desk
    cmp action,2
    je do_load
    call save_model
    jc io_problem
    mov notice,offset savedText
    jmp show_files
do_load:
    call load_model
    jc io_problem
    mov notice,offset restoredText
    jmp show_files
io_problem:
    mov notice,offset fileError
    jmp show_files
leave_desk:
    mov al,savedMode
    xor ah,ah
    int 10h
    mov ah,0fh
    int 10h
    and al,7fh
    cmp al,savedMode
    je mode_ok
    mov vFail,1
mode_ok:
    mov graphical,0
    ret
desktop endp

; Capture each event state only in the graphical regression entry.
next_event proc near
    cmp guided,0
    je live_input
    mov al,shotNumber
    aam
    add ax,3030h
    mov shotName+2,ah
    mov shotName+3,al
    inc shotNumber
    mov dx,offset shotName
    mov vTest,1
    call capture
    mov vTest,0
    mov si,scriptPos
    cmp extendedRun,0
    je original_events
    cmp si,extraEnd-extraSequence
    jae no_extra_events
    mov cx,extraSequence[si]
    add scriptPos,2
    call enqueue
    jmp bios_read
no_extra_events:
    mov vFail,1
    mov ax,13
    ret
original_events:
    cmp si,keyEnd-keySequence
    jb inject_event
    mov vFail,1
    mov ax,13
    ret
inject_event:
    mov cx,keySequence[si]
    add scriptPos,2
    call enqueue
    jmp bios_read
live_input:
    cmp mouseOK,0
    je bios_read
    mov ax,1
    int 33h
poll_event:
    mov ah,1
    int 16h
    jnz hide_keyboard
    mov ax,3
    int 33h
    test bx,1
    jnz mouse_press
    mov held,0
    jmp poll_event
mouse_press:
    cmp held,0
    jne poll_event
    mov held,1
    shr cx,1
    cmp dx,184
    jb mouse_controls
    mov si,27
    jmp mouse_finish
mouse_controls:
    cmp vScreen,9
    jne mouse_files
    cmp dx,112
    jb poll_event
    cmp dx,128
    jae poll_event
    mov si,13
    cmp cx,160
    jb mouse_finish
    mov si,'n'
    jmp mouse_finish
mouse_files:
    cmp vScreen,7
    jne mouse_gate
    cmp dx,96
    jb poll_event
    cmp dx,112
    jae poll_event
    mov si,'s'
    cmp cx,160
    jb mouse_finish
    mov si,'l'
    jmp mouse_finish
mouse_gate:
    cmp vScreen,5
    jne mouse_digit
    cmp dx,72
    jb poll_event
    cmp dx,88
    jae poll_event
    mov si,13
    cmp cx,100
    jb mouse_finish
    mov si,'s'
    cmp cx,160
    jb mouse_finish
    mov si,'r'
    cmp cx,225
    jb mouse_finish
    mov si,'v'
    jmp mouse_finish
mouse_digit:
    cmp vScreen,4
    jne click_home
    cmp dx,16
    jae digit_lower
    mov si,'r'
    cmp cx,176
    jb poll_event
    cmp cx,256
    jb mouse_finish
    mov si,'w'
    jmp mouse_finish
digit_lower:
    cmp dx,168
    jb digit_canvas
    mov si,'c'
    cmp dx,176
    jb mouse_finish
    mov si,13
    jmp mouse_finish
digit_canvas:
    sub cx,16
    cmp cx,79
    ja poll_event
    sub dx,40
    cmp dx,111
    ja poll_event
    mov al,4
    push cx
    mov cl,al
    shr dx,cl
    pop ax
    shr ax,cl
    mov gridX,ax
    mov gridY,dx
    mov si,' '
    jmp mouse_finish
click_home:
    cmp vScreen,0
    jne poll_event
    sub cx,8
    cmp cx,303
    ja poll_event
    sub dx,36
    cmp dx,125
    ja poll_event
    mov ax,dx
    xor dx,dx
    mov bx,44
    div bx
    cmp dx,38
    jae poll_event
    shl ax,1
    mov bx,ax
    cmp cx,148
    jb click_link
    cmp cx,156
    jb poll_event
    inc bx
click_link:
    mov focusCard,bx
    xor ax,ax
    mov al,themeKeys[bx]
    mov si,ax
mouse_finish:
    push si
    mov ax,2
    int 33h
    pop ax
    ret
hide_keyboard:
    mov ax,2
    int 33h
bios_read:
    xor ah,ah
    int 16h
    ret
next_event endp

dashboard proc near
    call themed_dashboard
    ret
dashboard endp
gate_page proc near
    call vclear
    mov vScreen,5
    mov cx,0
    mov dx,0
    mov di,320
    mov si,28
    mov al,1
    call fill_rect
    mov si,offset gate_pageTitle
    mov dx,258
    mov bl,15
    call vtext
    mov si,offset chooseLab
    mov dx,1026
    mov bl,7
    call vtext
    mov bx,choiceGate
    shl bx,1
    mov si,gateNames[bx]
    mov dx,040ah
    mov bl,14
    call vtext
    mov si,offset capLab
    mov dx,1538
    mov bl,7
    call vtext
    mov ax,choiceLimit
    mov dx,1553
    mov bl,15
    call vnum
    mov si,offset gateKeys
    mov dx,2050
    mov bl,7
    call vtext
    mov si,offset startHelp
    mov dx,2306
    mov bl,7
    call vtext
    cmp valid,1
    jne gate_empty
    mov si,offset activeLab
    mov dx,3074
    mov bl,7
    call vtext
    mov bx,gate
    shl bx,1
    mov si,gateNames[bx]
    mov dx,0c10h
    mov bl,11
    call vtext
    mov si,offset vConverged
    cmp miss,0
    je gate_state
    mov si,offset vCapped
    cmp loaded,0
    jne gate_state
    mov ax,epoch
    cmp ax,limit
    jae gate_state
    mov si,offset pausedText
gate_state:
    mov dx,0d02h
    call vtext
    mov si,offset paramLab
    mov dx,3842
    mov bl,7
    call vtext
    mov ax,w1
    mov dx,4098
    mov bl,15
    call vnum
    mov ax,w2
    mov dx,4106
    mov bl,15
    call vnum
    mov ax,bias
    mov dx,4114
    mov bl,15
    call vnum
    mov ax,epoch
    mov dx,4123
    mov bl,15
    call vnum
    mov si,offset inputLab
    mov dx,4610
    mov bl,7
    call vtext
    mov ax,bits
    shr ax,1
    mov ax,ax
    mov dx,4866
    mov bl,15
    call vnum
    mov ax,bits
    and ax,1
    mov ax,ax
    mov dx,4872
    mov bl,15
    call vnum
    mov ax,bits
    mov row,ax
    call score
    call activate
    mov ax,ax
    mov dx,4878
    mov bl,15
    call vnum
    call trace_epoch
    mov ax,di
    mov bx,25
    mul bx
    mov ax,ax
    mov dx,4891
    mov bl,15
    call vnum
    mov bx,histCount
    or bx,bx
    jz gate_mist_unknown
    dec bx
    xor ax,ax
    mov al,histMiss[bx]
    push ax
    mov si,offset gateMistakes
    mov dx,1402h
    mov bl,7
    call vtext
    pop ax
    mov dl,23
    mov bl,15
    call vnum
    jmp gate_end
gate_mist_unknown:
    mov si,offset gateMistUnknown
    mov dx,1402h
    mov bl,7
    call vtext
    jmp gate_end
gate_empty:
    mov si,offset noGateText
    mov dx,3330
    mov bl,14
    call vtext
gate_end:
    mov si,offset stepHelp
    mov dx,1502h
    mov bl,7
    call vtext
    call vback
    ret
gate_page endp
files_page proc near
    call vclear
    mov vScreen,7
    mov cx,0
    mov dx,0
    mov di,320
    mov si,28
    mov al,1
    call fill_rect
    mov si,offset files_pageTitle
    mov dx,258
    mov bl,15
    call vtext
    mov si,offset modelPath
    mov dx,1538
    mov bl,7
    call vtext
    mov si,offset backupPath
    mov dx,2050
    mov bl,7
    call vtext
    cmp valid,1
    jne storage_empty
    mov si,offset storageModel
    mov dx,0a02h
    call vtext
    mov bx,gate
    shl bx,1
    mov si,gateNames[bx]
    mov dx,0a0bh
    mov bl,11
    call vtext
    mov si,offset storageEpoch
    mov dx,0a14h
    mov bl,7
    call vtext
    mov ax,epoch
    mov dl,27
    call vnum
    jmp storage_info_done
storage_empty:
    mov si,offset storageEmpty
    mov dx,0a02h
    mov bl,7
    call vtext
storage_info_done:
    mov si,offset fileOps
    mov dx,3074
    mov bl,15
    call vtext
    mov si,notice
    or si,si
    jz no_notice
    mov dx,1002h
    mov bl,14
    call vtext
no_notice:
    call vback
    ret
files_page endp
confirm_page proc near
    call vclear
    mov vScreen,9
    mov cx,0
    mov dx,0
    mov di,320
    mov si,28
    mov al,1
    call fill_rect
    mov si,offset confirm_pageTitle
    mov dx,258
    mov bl,15
    call vtext
    mov bx,0
    mov bl,action
    dec bx
    shl bx,1
    mov si,confirmNames[bx]
    mov dx,0802h
    mov bl,14
    call vtext
    mov si,offset confirmHint
    mov dx,3586
    mov bl,15
    call vtext
    call vback
    ret
confirm_page endp
progress_panel proc near
    call vclear
    mov vScreen,10
    mov cx,0
    mov dx,0
    mov di,320
    mov si,28
    mov al,1
    call fill_rect
    mov si,offset progress_panelTitle
    mov dx,258
    mov bl,15
    call vtext
    mov si,offset epochLab
    mov dx,2563
    mov bl,15
    call vtext
    ret
progress_panel endp
progress_count proc near
    cmp c12Active,1
    jne progress_mode13
    ; Mode 12h: Esc between epochs stops training; other keys typed
    ; during training are discarded so they cannot replay afterwards.
    call ui_poll_cancel
    cmp progressKind,1
    jne progress_digit_check
    call g12_progress
    jmp progress_return_early
progress_digit_check:
    cmp progressKind,2
    jne progress_return_early
    call dg12_progress
progress_return_early:
    ret
progress_mode13:
    push ax
    mov cx,160
    mov dx,80
    mov di,80
    mov si,8
    xor al,al
    call fill_rect
    pop ax
    mov dx,0a15h
    mov bl,15
    call vnum
    cmp progressKind,1
    jne progress_return
    mov si,offset gainText
    mov dx,0d03h
    call vtext
    mov si,offset rateText
    mov dx,1003h
    call vtext
    mov cx,160
    mov dx,104
    mov di,70
    mov si,32
    xor al,al
    call fill_rect
    mov ax,miss
    mov dx,0d15h
    call vnum
    mov bx,histCount
    dec bx
    xor ax,ax
    mov al,histAcc[bx]
    mov dx,1015h
    mov bl,11
    call vnum
    cmp guided,1
    jne progress_return
    cmp epoch,2
    jne progress_return
    cmp progressCaptured,0
    jne progress_return
    mov progressCaptured,1
    mov vTest,1
    mov dx,offset progressFile
    call capture
    mov vTest,0
progress_return:
    ret
progress_count endp
heat_page proc near
    call vclear
    mov vScreen,6
    mov cx,0
    mov dx,0
    mov di,320
    mov si,28
    mov al,1
    call fill_rect
    mov si,offset heat_pageTitle
    mov dx,258
    mov bl,15
    call vtext
    cmp dModel,1
    jne heat_empty
    mov si,offset matrixAxes
    mov dx,1026
    mov bl,7
    call vtext
    xor di,di
heat_row:
    mov ax,di
    mov dh,al
    add dh,7
    mov dl,2
    mov bl,11
    call vnum
    xor si,si
heat_col:
    mov ax,si
    mov dl,al
    shl dl,1
    add dl,6
    mov dh,5
    mov bl,11
    call vnum
    mov ax,di
    mov bx,10
    mul bx
    add ax,si
    shl ax,1
    mov bx,ax
    mov ax,dMatrix[bx]
    push ax
    mov bx,ax
    mov al,heatColors[bx]
    mov cx,si
    mov bx,4
hc_shift:
    shl cx,1
    dec bx
    jnz hc_shift
    add cx,48
    mov dx,di
    shl dx,1
    shl dx,1
    shl dx,1
    add dx,56
    push si
    push di
    mov si,8
    mov di,15
    call fill_rect
    pop di
    pop si
    pop ax
    mov dx,di
    add dl,7
    mov dh,dl
    mov bx,si
    shl bx,1
    mov dl,bl
    add dl,6
    mov bl,15
    call vnum
    inc si
    cmp si,10
    jb heat_col
    inc di
    cmp di,10
    jb heat_row
    mov si,offset evalLab
    mov dx,4866
    mov bl,7
    call vtext
    xor bx,bx
    xor cx,cx
heat_total:
    add cx,dMatrix[bx]
    add bx,2
    cmp bx,200
    jb heat_total
    mov heatSamples,cx
    mov ax,dCorrect
    mov bx,100
    mul bx
    jcxz heat_no_samples
    div cx
    jmp heat_percentage
heat_no_samples:
    xor ax,ax
heat_percentage:
    mov dx,5122
    mov bl,15
    call vnum
    mov ax,dEpoch
    mov dx,5139
    mov bl,15
    call vnum
    mov si,offset sampleLabel
    mov dx,1502h
    mov bl,7
    call vtext
    mov ax,heatSamples
    mov dl,11
    call vnum
    mov si,offset syntheticLabel
    mov dx,1602h
    call vtext
    jmp heat_end
heat_empty:
    mov si,offset needDigits
    mov dx,2561
    mov bl,14
    call vtext
heat_end:
    call vback
    ret
heat_page endp
include boundary.inc
; Draw ROM glyph foreground pixels without erasing panel backgrounds.
; Input DS:SI text, DH:DL cell, BL colour. All registers preserved.
transparent_text proc near
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
    push ds
    push es
    cmp dh,24
    ja font_done
    cmp dl,39
    ja font_done
    mov ax,0a000h
    mov es,ax
    xor ax,ax
    mov al,dh
    mov di,2560
    mul di
    mov di,ax
    ; MUL clobbered DX. Recover original column from the saved DX.
    mov bp,sp
    xor ax,ax
    mov al,ss:[bp+10]
    mov bh,40
    sub bh,al
    shl ax,1
    shl ax,1
    shl ax,1
    add di,ax
font_next:
    lodsb
    or al,al
    jz font_done
    xor ah,ah
    shl ax,1
    shl ax,1
    shl ax,1
    add ax,fontOfs
    mov bp,ax
    push ds
    mov ds,fontSeg
    push di
    mov dh,8
font_row:
    mov al,ds:[bp]
    inc bp
    mov cx,8
font_bit:
    shl al,1
    jnc font_skip
    mov es:[di],bl
font_skip:
    inc di
    loop font_bit
    add di,312
    dec dh
    jnz font_row
    pop di
    pop ds
    add di,8
    dec bh
    jnz font_next
font_done:
    pop es
    pop ds
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
transparent_text endp
point_table proc near
    call vclear
    mov vScreen,11
    mov dx,0102h
    mov si,offset tableTitle
    mov bl,11
    call vtext
    mov dx,0402h
    mov si,offset tableColumns
    mov bl,7
    call vtext
    mov pointCursor,offset testPts
    mov dh,6
table_row:
    push dx
    mov si,pointCursor
    call point_score
    mov pointScore,ax
    call activate
    mov pointGuess,ax
    mov bl,15
    pop dx
    mov dl,2
    mov al,[di]
    cbw
    call vnum
    mov dl,8
    mov al,[di+1]
    cbw
    call vnum
    mov dl,14
    mov al,[di+2]
    cbw
    call vnum
    mov dl,23
    mov ax,pointScore
    call vnum
    mov dl,32
    mov ax,pointGuess
    call vnum
    add dh,2
    add pointCursor,3
    cmp pointCursor,offset testEnd
    jb table_row
    mov dx,1502h
    mov si,offset tableBack
    call vtext
    call vback
    ret
point_table endp
weight_page proc near
    call vclear
    mov vScreen,12
    mov dx,0102h
    mov si,offset weightTitle
    mov bl,11
    call vtext
    mov dx,0302h
    mov si,offset weightLegend
    mov bl,7
    call vtext
    mov dx,0502h
    mov si,offset weightNeuron
    call vtext
    mov ax,neuronView
    mov dl,10
    call vnum
    mov cx,72
    mul cx
    mov di,ax
    mov dx,0514h
    mov si,offset weightBias
    call vtext
    mov ax,dWeights[di+70]
    mov dl,26
    call vnum
    mov dh,8
weight_row:
    mov dl,3
weight_column:
    mov ax,dWeights[di]
    call vnum
    add di,2
    add dl,7
    cmp dl,38
    jb weight_column
    add dh,2
    cmp dh,22
    jb weight_row
    call vback
    ret
weight_page endp

include theme.inc

include extended.inc
