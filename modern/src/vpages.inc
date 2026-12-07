; Display signed AX at DH:DL in colour BL; preserve general registers.
vnum proc near
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bx
    lea di,numBuf+11
    mov byte ptr [di],0
    mov si,ax
    test ax,8000h
    jz vn_digits
    neg ax
vn_digits:
    push dx
    mov bx,10
vn_loop:
    xor dx,dx
    div bx
    dec di
    add dl,'0'
    mov [di],dl
    or ax,ax
    jnz vn_loop
    test si,8000h
    jz vn_print
    dec di
    mov byte ptr [di],'-'
vn_print:
    pop dx
    pop bx
    mov si,di
    call vtext
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
vnum endp
; Display signed 32-bit CX:AX (CX high word) at DH:DL in colour BL.
; Preserves general registers; at most 11 characters in numBuf.
vwide proc near
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
    push dx
    push bx
    mov bp,cx
    mov dx,cx
    test dx,8000h
    jz vw_mag
    not ax
    not dx
    add ax,1
    adc dx,0
vw_mag:
    lea di,numBuf+11
    mov byte ptr [di],0
    mov bx,10
vw_loop:
    mov si,ax
    mov ax,dx
    xor dx,dx
    div bx
    mov cx,ax
    mov ax,si
    div bx
    add dl,'0'
    dec di
    mov [di],dl
    mov dx,cx
    mov si,ax
    or si,dx
    jnz vw_loop
    test bp,8000h
    jz vw_print
    dec di
    mov byte ptr [di],'-'
vw_print:
    pop bx
    pop dx
    mov si,di
    call vtext
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
vwide endp
chart_page proc near
    call vclear
    mov vScreen,2
    mov dx,0101h
    mov bl,11
    mov si,offset vChartTitle
    call vtext
    cmp histCount,0
    je no_chart
    mov dx,0300h
    mov bl,7
    mov si,offset vChartLegend
    call vtext
    mov dx,1602h
    mov si,offset vChartAxis
    call vtext
    mov dx,160dh
    mov ax,histCount
    call vnum
    mov cx,24
    mov dx,160
    mov al,8
chart_h:
    call pixel
    inc cx
    cmp cx,302
    jbe chart_h
    mov cx,24
    mov dx,54
chart_v:
    call pixel
    inc dx
    cmp dx,160
    jbe chart_v
    mov chartIndex,0
chart_point:
    mov ax,chartIndex
    mov bx,268
    mul bx
    mov bx,histCount
    dec bx
    jz chart_origin
    div bx
chart_origin:
    add ax,28
    mov cx,ax
    mov bx,chartIndex
    xor ax,ax
    mov al,histMiss[bx]
    mov dx,25
    mul dx
    mov dx,158
    sub dx,ax
    mov al,14
    call pixel
    inc cx
    call pixel
    inc dx
    call pixel
    dec cx
    call pixel
    xor ax,ax
    add cx,3
    mov al,histAcc[bx]
    mov dx,158
    sub dx,ax
    mov al,10
    call pixel
    inc cx
    call pixel
    sub cx,2
    call pixel
    inc cx
    dec dx
    call pixel
    add dx,2
    call pixel
    inc chartIndex
    mov ax,chartIndex
    cmp ax,histCount
    jb chart_point
    jmp chart_end
no_chart:
    mov si,offset vNeedGate
    mov dx,0602h
    call vtext
chart_end:
    call vback
    mov dx,offset chartFile
    call capture
    ret
chart_page endp
inspect_page proc near
    call vclear
    mov vScreen,3
    mov dx,0102h
    mov si,offset vInspectTitle
    mov bl,11
    call vtext
    cmp histCount,0
    jne insp_fields
    mov dx,0602h
    mov si,offset vNeedGate
    call vtext
    jmp insp_end
insp_fields:
    mov bl,7
    mov dx,0402h
    mov si,offset vInspectA
    call vtext
    mov dx,0502h
    mov ax,lastRow
    call vnum
    mov dl,7
    mov ax,lastTarget
    call vnum
    mov dl,15
    mov ax,lastPred
    call vnum
    mov dl,26
    mov ax,lastDelta
    call vnum
    mov dx,0802h
    mov si,offset vInspectB
    call vtext
    mov dx,0902h
    mov ax,word ptr updateScore
    mov cx,word ptr updateScore+2
    call vwide
    mov dx,0a02h
    mov si,offset vParts
    call vtext
    mov dx,0b02h
    mov ax,lastBefore+4
    call vnum
    mov dl,9
    mov ax,lastPart
    sub ax,lastBefore+4
    call vnum
    mov dl,18
    mov ax,word ptr updateScore
    sub ax,lastPart
    call vnum
    mov dl,27
    mov ax,word ptr updateScore
    mov cx,word ptr updateScore+2
    call vwide
    mov dx,0d02h
    mov si,offset vInspectC
    call vtext
    mov dx,0e0ah
    mov si,offset lastBefore
    call three_vals
    mov dx,1002h
    mov si,offset vInspectD
    call vtext
    mov dx,110ah
    mov si,offset lastAfter
    call three_vals
insp_end:
    call vback
    mov dx,offset inspFile
    call capture
    ret
inspect_page endp
three_vals proc near
    mov ax,[si]
    call vnum
    add dl,5
    mov ax,[si+2]
    call vnum
    add dl,5
    mov ax,[si+4]
    call vnum
    ret
three_vals endp

grid_page proc near
    call vclear
    mov vScreen,4
    cmp graphical,0
    je grid_title
    mov si,offset retrainText
    mov dx,0116h
    mov bl,14
    call vtext
grid_title:
    mov bl,11
    mov dx,0102h
    mov si,offset vGridTitle
    call vtext
    mov bl,7
    mov dx,1501h
    mov si,offset vGridKeys
    call vtext
    mov dx,1701h
    mov si,offset vGridEnter
    call vtext
    xor di,di
grid_cell:
    mov ax,di
    xor dx,dx
    mov bx,5
    div bx
    mov bl,8
    cmp vGrid[di],0
    je grid_cursor
    mov bl,15
grid_cursor:
    cmp ax,gridY
    jne grid_draw
    cmp dx,gridX
    jne grid_draw
    add bl,1
    cmp bl,16
    jne grid_draw
    mov bl,14
grid_draw:
    mov cx,dx
    shl cx,1
    shl cx,1
    shl cx,1
    shl cx,1
    add cx,16
    mov dx,ax
    shl dx,1
    shl dx,1
    shl dx,1
    shl dx,1
    add dx,40
    push dx
    mov ax,gridY
    mov si,5
    mul si
    add ax,gridX
    pop dx
    cmp ax,di
    jne grid_plain
    mov al,15
    dec cx
    dec dx
    call pixel
    inc cx
    call pixel
    inc dx
    dec cx
    call pixel
    inc cx
grid_plain:
    mov al,bl
    mov si,14
grid_scan:
    push cx
    mov bx,14
grid_dot:
    call pixel
    inc cx
    dec bx
    jnz grid_dot
    pop cx
    inc dx
    dec si
    jnz grid_scan
    cmp vGrid[di],0
    je next_cell
    add cx,6
    sub dx,7
    mov al,0
    call pixel
    inc cx
    call pixel
next_cell:
    inc di
    cmp di,35
    jb grid_cell
    mov bl,7
    mov dx,0310h
    cmp dModel,0
    jne grid_status
    mov si,offset vNeedDigit
    mov dx,0301h
    call vtext
    ret
grid_status:
    mov si,offset vConverged
    cmp dMist,0
    je grid_model
    mov si,offset vCapped
grid_model:
    call vtext
    cmp gridMsg,1
    jne grid_scored
    mov si,offset vBlankMsg
    mov dx,0510h
    call vtext
    ret
grid_scored:
    cmp gridMsg,2
    jne grid_done
    mov dx,0510h
    mov si,offset vGuessMsg
    call vtext
    mov dx,051bh
    mov ax,dBest
    call vnum
    mov dx,0610h
    mov si,offset vUniqueMsg
    cmp dTie,0
    je grid_max
    mov si,offset vTieMsg
grid_max:
    call vtext
    mov dx,0810h
    mov si,offset vScoreMsg
    call vtext
    xor di,di
grid_scores:
    mov ax,di
    mov dh,al
    add dh,9
    mov dl,16
    call vnum
    mov si,di
    shl si,1
    shl si,1
    mov ax,word ptr dScores[si]
    mov cx,word ptr dScores[si+2]
    mov dl,22
    call vwide
    inc di
    cmp di,10
    jb grid_scores
grid_done:
    ret
grid_page endp

; AL ASCII, AH BIOS scan code. Coordinates checked before indexing vGrid.
grid_key proc near
    cmp ah,48h
    jne g_down
    cmp gridY,0
    je g_return
    dec gridY
    jmp g_refresh
g_down:
    cmp ah,50h
    jne g_left
    cmp gridY,6
    je g_return
    inc gridY
    jmp g_refresh
g_left:
    cmp ah,4bh
    jne g_right
    cmp gridX,0
    je g_return
    dec gridX
    jmp g_refresh
g_right:
    cmp ah,4dh
    jne g_space
    cmp gridX,4
    je g_return
    inc gridX
    jmp g_refresh
g_space:
    cmp al,' '
    jne g_enter
    mov ax,gridY
    mov bx,5
    mul bx
    add ax,gridX
    mov bx,ax
    xor vGrid[bx],1
    mov gridMsg,0
    jmp g_refresh
g_enter:
    cmp al,13
    jne g_clear
    cmp dModel,1
    jne g_return
    mov dRec,offset vGrid
    call digit_predict
    mov gridMsg,1
    jc g_blank
    mov gridMsg,2
    call grid_page
    mov dx,offset gridFile
    call capture
    ret
g_blank:
    call grid_page
    mov dx,offset blankFile
    call capture
    ret
g_clear:
    or al,20h
    cmp al,'c'
    jne g_return
    xor bx,bx
g_zero:
    mov vGrid[bx],0
    inc bx
    cmp bx,35
    jb g_zero
    mov gridMsg,0
    call grid_page
    mov dx,offset clearFile
    call capture
    ret
g_refresh:
    call grid_page
g_return:
    ret
grid_key endp


