; Six small pixel pictograms. Coordinates are relative to the 24x24 tile.
d12_icon proc near
 cmp d12Card,0
 je d12_icon_gate
 cmp d12Card,1
 je d12_icon_plot
 cmp d12Card,2
 je d12_icon_grid
 cmp d12Card,3
 je d12_icon_chart
 cmp d12Card,4
 je d12_icon_cpu
 jmp d12_icon_file
d12_icon_gate:
 mov cx,5
 mov dx,6
 mov bx,12
 mov bp,1
 mov al,11
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,5
 mov dx,16
 mov bx,12
 mov bp,1
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,16
 mov dx,6
 mov bx,1
 mov bp,11
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,3
 mov dx,4
 mov bx,4
 mov bp,4
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,3
 mov dx,14
 mov bx,4
 mov bp,4
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,15
 mov dx,9
 mov bx,4
 mov bp,4
 call d12_icon_shape
 ret
d12_icon_plot:
 mov cx,4
 mov dx,3
 mov bx,1
 mov bp,18
 mov al,11
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,4
 mov dx,20
 mov bx,17
 mov bp,1
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,8
 mov dx,15
 mov bx,3
 mov bp,3
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,13
 mov dx,10
 mov bx,3
 mov bp,3
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,18
 mov dx,5
 mov bx,3
 mov bp,3
 call d12_icon_shape
 ret
d12_icon_grid:
 mov d12IconRow,0
d12_icon_grid_row:
 mov d12IconCol,0
d12_icon_grid_col:
 mov ax,d12IconCol
 mov bx,5
 mul bx
 add ax,4
 mov cx,ax
 mov ax,d12IconRow
 mov bx,5
 mul bx
 add ax,4
 mov dx,ax
 mov bx,3
 mov bp,3
 mov al,11
 call d12_icon_shape
 jc d12_icon_bad
 inc d12IconCol
 cmp d12IconCol,3
 jb d12_icon_grid_col
 inc d12IconRow
 cmp d12IconRow,3
 jb d12_icon_grid_row
 clc
 ret
d12_icon_chart:
 mov cx,4
 mov dx,19
 mov bx,16
 mov bp,1
 mov al,11
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,6
 mov dx,13
 mov bx,3
 mov bp,6
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,11
 mov dx,9
 mov bx,3
 mov bp,10
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,16
 mov dx,5
 mov bx,3
 mov bp,14
 call d12_icon_shape
 ret
d12_icon_cpu:
 mov cx,4
 mov dx,4
 mov bx,16
 mov bp,16
 mov al,11
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,6
 mov dx,6
 mov bx,12
 mov bp,12
 mov al,9
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,10
 mov dx,10
 mov bx,4
 mov bp,4
 mov al,11
 call d12_icon_shape
 ret
d12_icon_file:
 mov cx,4
 mov dx,3
 mov bx,16
 mov bp,18
 mov al,11
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,6
 mov dx,5
 mov bx,12
 mov bp,14
 mov al,9
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,8
 mov dx,5
 mov bx,8
 mov bp,4
 mov al,11
 call d12_icon_shape
 jc d12_icon_bad
 mov cx,8
 mov dx,13
 mov bx,8
 mov bp,4
 call d12_icon_shape
 ret
d12_icon_bad:
 stc
 ret
d12_icon endp
; CX,DX relative to tile, BX width, BP height, AL palette colour.
d12_icon_shape proc near
 add cx,d12X
 add cx,12
 add dx,d12Y
 add dx,12
 call c12_rect
 ret
d12_icon_shape endp
