; Plot AL at signed CX=x, DX=y, preserve all registers and ES. CF if clipped.
pixel proc near
    cmp cx,319
    ja clipped
    cmp dx,199
    ja clipped
    push es
    push bx
    push dx
    push di
    mov bx,0a000h
    mov es,bx
    mov di,dx
    shl di,1
    shl di,1
    add di,dx
    mov bx,6
pixel_shift:
    shl di,1
    dec bx
    jnz pixel_shift
    add di,cx
    mov es:[di],al
    pop di
    pop dx
    pop bx
    pop es
    clc
    ret
clipped:
    stc
    ret
pixel endp
; DS:SI ASCIIZ, DH=row, DL=col, BL=colour. BIOS teletype on page 0.
vtext proc near
    cmp graphical,0
    je legacy_font
    jmp transparent_text
legacy_font:
    xor bh,bh
    mov ah,2
    int 10h
vletter:
    lodsb
    or al,al
    jz vendtext
    mov ah,0eh
    int 10h
    jmp vletter
vendtext:
    ret
vtext endp
vclear proc near
    cmp graphical,0
    je clear_legacy
    call themed_clear
    ret
clear_legacy:
    mov ax,0013h
    int 10h
    ret
vclear endp
vback proc near
    mov dx,1702h
    mov si,offset vEscape
    mov bl,7
    call vtext
    ret
vback endp
; Test-only raw screenshot from actual VGA memory. DS:DX exclusive filename.
capture proc near
    cmp vTest,1
    jne capture_done
    mov ah,5bh
    xor cx,cx
    int 21h
    jc capture_bad
    mov bx,ax
    push ds
    mov ax,0a000h
    mov ds,ax
    xor dx,dx
    mov cx,64000
    mov ah,40h
    int 21h
    pop ds
    jc capture_write_bad
    cmp ax,64000
    jne capture_write_bad
    mov ah,3eh
    int 21h
    jc capture_bad
capture_done:
    ret
capture_write_bad:
    mov ah,3eh
    int 21h
capture_bad:
    mov vFail,1
    ret
capture endp
vhome_page proc near
    call vclear
    mov vScreen,0
    mov dx,0202h
    mov si,offset vHome
    mov bl,11
    call vtext
    mov dx,0602h
    mov si,offset vOpenPlot
    mov bl,15
    call vtext
    mov dx,0802h
    mov si,offset vChartLabel
    call vtext
    mov dx,0a02h
    mov si,offset vGridLabel
    call vtext
    mov dx,0c02h
    mov si,offset vInspectLabel
    call vtext
    call vback
    ret
vhome_page endp
plot_page proc near
    call vclear
    mov vScreen,1
    mov dx,0102h
    mov si,offset vPlotTitle
    cmp graphical,0
    je plot_title_ready
    mov si,offset plotTitleNew
plot_title_ready:
    mov bl,11
    call vtext
    mov dx,0302h
    mov si,offset vLegend
    mov bl,7
    call vtext
    mov dx,0c20h
    mov si,offset vX
    call vtext
    mov dx,0515h
    mov si,offset vY
    call vtext
    cmp graphical,0
    je plot_axes
    mov dx,0402h
    mov si,offset trainLegend0
    mov bl,12
    call vtext
    mov dx,040ah
    mov si,offset trainLegend1
    mov bl,13
    call vtext
    call boundary
    mov si,offset lineText
    mov dx,1602h
    mov bl,11
    call vtext
plot_axes:
    mov al,8
    mov dx,108
    mov cx,51
plot_x:
    call pixel
    inc cx
    cmp cx,259
    jbe plot_x
    mov cx,155
    mov dx,43
plot_y:
    call pixel
    inc dx
    cmp dx,173
    jbe plot_y
    mov si,offset testPts
plot_record:
    mov al,[si]
    cbw
    mov bx,11
    imul bx
    add ax,155
    mov cx,ax
    mov al,[si+1]
    cbw
    mov bx,-7
    imul bx
    add ax,108
    mov dx,ax
    mov al,14
    cmp byte ptr [si+2],1
    je mark_cross
    call pixel
    inc cx
    call pixel
    inc dx
    call pixel
    dec cx
    call pixel
    jmp plot_next
mark_cross:
    mov al,10
    call pixel
    inc cx
    call pixel
    sub cx,2
    call pixel
    inc cx
    inc dx
    call pixel
    sub dx,2
    call pixel
plot_next:
    add si,3
    cmp si,offset testEnd
    jb plot_record
    cmp graphical,0
    je plot_finished
    mov si,offset trainPts
plot_train:
    mov al,[si]
    cbw
    mov bx,11
    imul bx
    add ax,155
    mov cx,ax
    mov al,[si+1]
    cbw
    mov bx,-7
    imul bx
    add ax,108
    mov dx,ax
    mov al,12
    cmp byte ptr [si+2],0
    je plot_train_mark
    mov al,13
plot_train_mark:
    call pixel
    inc cx
    call pixel
    inc dx
    call pixel
    dec cx
    call pixel
    add si,3
    cmp si,offset trainEnd
    jb plot_train
    mov dx,0822h
    mov si,offset pointPanel
    mov bl,7
    call vtext
    mov ax,pointW
    mov dx,0922h
    call vnum
    mov si,offset pointPanel2
    mov dx,0a22h
    call vtext
    mov ax,pointW+2
    mov dx,0b22h
    call vnum
    mov si,offset pointPanelBias
    mov dx,0c22h
    call vtext
    mov ax,pointW+4
    mov dx,0d22h
    call vnum
plot_finished:
    call vback
    mov dx,offset vPlotFile
    call capture
    ret
plot_page endp

vga proc near
    call vhome_page
    cmp vScreen,0
    jne vkey
    cmp vCaptured,0
    jne vkey
    mov vCaptured,1
    mov dx,offset vHomeFile
    call capture
vkey:
    xor ah,ah
    int 16h
    cmp al,27
    je vesc
    cmp vScreen,4
    jne v_home_key
    call grid_key
    jmp vkey
v_home_key:
    cmp vScreen,0
    jne vkey
    or al,20h
    cmp al,'t'
    jne v_inspect
    call chart_page
    jmp vkey
v_inspect:
    cmp al,'i'
    jne v_grid
    call inspect_page
    jmp vkey
v_grid:
    cmp al,'d'
    jne v_plot
    call grid_page
    jmp vkey
v_plot:
    cmp al,'p'
    jne vkey
    call plot_page
    jmp vkey
vesc:
    cmp vScreen,0
    je vexit
    call vhome_page
    jmp vkey
vexit:
    mov ax,3
    int 10h
    ret
vga endp
; Verify exact corner addresses and rejection at boundaries in actual VRAM.
video_test proc near
    mov vTest,1
    call vclear
    mov ah,0fh
    int 10h
    cmp al,13h
    jne video_bad
    push es
    mov ax,0a000h
    mov es,ax
    mov al,12
    xor cx,cx
    xor dx,dx
    call pixel
    cmp byte ptr es:[0],12
    jne vmem_bad
    mov cx,319
    call pixel
    cmp byte ptr es:[319],12
    jne vmem_bad
    mov dx,199
    call pixel
    cmp byte ptr es:[63999],12
    jne vmem_bad
    xor cx,cx
    call pixel
    cmp byte ptr es:[63680],12
    jne vmem_bad
    mov al,2
    mov dx,200
    call pixel
    jnc vmem_bad
    cmp byte ptr es:[64000],0
    jne vmem_bad
    mov dx,0
    mov cx,320
    call pixel
    jnc vmem_bad
    cmp byte ptr es:[320],0
    jne vmem_bad
    mov cx,-1
    call pixel
    jnc vmem_bad
    xor cx,cx
    mov dx,-1
    call pixel
    jnc vmem_bad
    pop es
    mov gate,0
    mov limit,100
    call train
    jc video_bad
    call digit_train
    jc video_bad
    mov cx,'t'
    call enqueue
    mov cx,27
    call enqueue
    mov cx,'i'
    call enqueue
    mov cx,27
    call enqueue
    mov cx,'d'
    call enqueue
    mov cx,13
    call enqueue
    mov cx,4b00h
    call enqueue
    mov cx,4d00h
    call enqueue
    mov cx,5000h
    call enqueue
    mov cx,' '
    call enqueue
    mov cx,13
    call enqueue
    mov cx,'c'
    call enqueue
    mov cx,27
    call enqueue
    mov cx,27
    call enqueue
    call vga
    cmp gridX,1
    jne video_bad
    cmp gridY,1
    jne video_bad
    cmp gridMsg,0
    jne video_bad
    xor si,si
check_cleared:
    cmp vGrid[si],0
    jne video_bad
    inc si
    cmp si,35
    jb check_cleared
    mov dx,offset vDetailPass
    call say
    mov cx,'p'
    call enqueue
    mov cx,27
    call enqueue
    mov cx,27
    call enqueue
    call vga
    mov ah,0fh
    int 10h
    cmp al,3
    jne video_bad
    cmp vFail,0
    jne video_bad
    mov dx,offset vPassMsg
    call say
    clc
    ret
vmem_bad:
    pop es
video_bad:
    mov ax,3
    int 10h
    mov dx,offset vFailMsg
    call say
    stc
    ret
video_test endp
enqueue proc near
    mov ah,5
    int 16h
    or al,al
    jz queued
    mov vFail,1
queued:
    ret
enqueue endp

