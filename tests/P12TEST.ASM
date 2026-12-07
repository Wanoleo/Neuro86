.8086
jumps
.model small
.stack 400h
.data
include gatedata.inc
include pointdat.inc
include digitdat.inc
include digitvar.inc
include vgadat.inc
include uidata.inc
include deskdat.inc
include C12DATA.INC
include C12TDAT.INC
include C12RDAT.INC
include C12PDAT.INC
include C12NDAT.INC
include C12CDAT.INC
include D12DATA.INC
include G12DATA.INC
include P12DATA.INC
include DG12DATA.INC
include A12DATA.INC
include H12DATA.INC
include I12DATA.INC
include F12DATA.INC
include Q12DATA.INC
oldMode db 0
shot db 'P0.RAW',0
shotPlane db 0
shotHandle dw 0
.code
include math.inc
include selftest.inc
include text.inc
include gates.inc
include modelio.inc
include digits.inc
include points.inc
include vpages.inc
include vga.inc
include menu.inc
include desktop.inc
include C12CODE.INC
include C12TEXT.INC
include C12RECT.INC
include C12PAL.INC
include C12NUM.INC
include C12COMP.INC
include D12DRAW.INC
include D12ICON.INC
include D12INPUT.INC
include G12DRAW.INC
include G12EXTRA.INC
include G12INPUT.INC
include P12DRAW.INC
include P12INPUT.INC
include DG12DRAW.INC
include DG12IN.INC
include A12CODE.INC
include H12CODE.INC
include I12CODE.INC
include F12CODE.INC
include Q12CODE.INC
ifdef STACKPROBE
STKSIZE equ 400h
STKTAG equ <'P12TEST '>
include STKPROBE.INC
endif
main proc
ifdef STACKPROBE
 call stk_fill
endif
 mov ax,@data
 mov ds,ax
 mov graphical,1
 mov c12Active,1
 mov ah,0fh
 int 10h
 and al,7fh
 mov oldMode,al
 mov ax,12h
 int 10h
 call c12_palette
 ; 1. Train 2D classifier via real points proc
 call p12_do_train
 cmp p12Error,0
 jne test_bad
 cmp pointW,8
 jne test_bad
 cmp pointW+2,4
 jne test_bad
 cmp pointW+4,-1
 jne test_bad
 ; 2. Score signed (-8, 0) -> -65
 mov coordPair,-8
 mov coordPair+1,0
 mov p12Ready,1
 call p12_draw
 jc test_bad
 cmp p12Score,-65
 jne test_bad
 cmp p12Guess,0
 jne test_bad
 call save_frame
 jc test_bad
 ; 3. Score signed (+8, +8) -> 95, class 1
 mov coordPair,8
 mov coordPair+1,8
 call p12_draw
 jc test_bad
 cmp p12Score,95
 jne test_bad
 cmp p12Guess,1
 jne test_bad
 ; 4. Held-out test table capture
 call p12_table_draw
 jc test_bad
 mov shot,'T'
 call save_frame
 jc test_bad
 ; 5. Hit-test plot and buttons
 mov cx,292
 mov dx,232
 call p12_hit_test
 jnc test_bad
 cmp al,'P'
 jne test_bad
 mov cx,144
 mov dx,388
 call p12_hit_test
 jnc test_bad
 cmp al,'B'
 jne test_bad
 cmp bx,0
 jne test_bad
 ; Plot mapping must preserve vertical input across the X-axis division.
 mov cx,196
 mov dx,136
 call p12_map_point
 cmp byte ptr coordPair,-8
 jne test_bad
 cmp byte ptr coordPair+1,8
 jne test_bad
 mov cx,388
 mov dx,328
 call p12_map_point
 cmp byte ptr coordPair,8
 jne test_bad
 cmp byte ptr coordPair+1,-8
 jne test_bad
 mov cx,292
 mov dx,232
 call p12_map_point
 cmp byte ptr coordPair,0
 jne test_bad
 cmp byte ptr coordPair+1,0
 jne test_bad
 ; Exit buttons are half-open, including their gap and outer edges.
 mov cx,216
 mov dx,244
 call d12_exit_hit
 jnc test_bad
 cmp al,13
 jne test_bad
 mov cx,343
 mov dx,271
 call d12_exit_hit
 jnc test_bad
 mov cx,344
 call d12_exit_hit
 jc test_bad
 mov cx,368
 call d12_exit_hit
 jnc test_bad
 cmp al,'n'
 jne test_bad
 mov cx,496
 call d12_exit_hit
 jc test_bad
 ; Shared sidebar route preserves native coordinates and maps Overview/Exit.
 mov cx,8
 mov dx,56
 mov bx,1234h
 call d12_nav_hit
 jnc test_bad
 cmp al,'o'
 jne test_bad
 cmp dx,56
 jne test_bad
 cmp bx,1234h
 jne test_bad
 mov dx,84
 call d12_nav_hit
 jnc test_bad
 cmp al,'g'
 jne test_bad
 cmp dx,84
 jne test_bad
 mov dx,424
 call d12_nav_hit
 jnc test_bad
 cmp al,'x'
 jne test_bad
 mov cx,120
 call d12_nav_hit
 jc test_bad
 ; Dashboard sidebar half-open hit regions route to real module shortcuts.
 mov cx,8
 mov dx,84
 call d12_mouse_hit
 jnc test_bad
 cmp al,'g'
 jne test_bad
 mov cx,119
 mov dx,219
 call d12_mouse_hit
 jnc test_bad
 cmp al,'h'
 jne test_bad
 mov cx,8
 mov dx,108
 call d12_mouse_hit
 jc test_bad
 mov dx,400
 call d12_mouse_hit
 jnc test_bad
 cmp al,'?'
 jne test_bad
 ; Editing uses a draft; invalid input cannot commit and Esc cancels.
 ; Keys carry their scan codes (AH) as BIOS delivers them.
 xor bx,bx
 call p12_edit_begin
 mov ax,0c2dh
 call p12_edit_event
 mov ax,0938h
 call p12_edit_event
 ; The typed draft is what the field shows, before any commit.
 cmp word ptr edBuf,'8-'
 jne test_bad
 cmp byte ptr coordPair,0
 jne test_bad
 mov ax,0f09h
 call p12_edit_event
 cmp p12EditField,1
 jne test_bad
 mov ax,0938h
 call p12_edit_event
 mov ax,1c0dh
 call p12_edit_event
 cmp p12EditMode,0
 jne test_bad
 cmp byte ptr coordPair,-8
 jne test_bad
 cmp byte ptr coordPair+1,8
 jne test_bad
 ; 9 is outside -8..8: Enter reports the range and keeps editing.
 xor bx,bx
 call p12_edit_begin
 mov ax,0a39h
 call p12_edit_event
 mov ax,1c0dh
 call p12_edit_event
 cmp p12EditMode,1
 jne test_bad
 cmp edErr,2
 jne test_bad
 cmp byte ptr coordPair,-8
 jne test_bad
 ; Backspace edits; 34 is shown, then rejected on Enter.
 mov ax,0e08h
 call p12_edit_event
 mov ax,0433h
 call p12_edit_event
 mov ax,0534h
 call p12_edit_event
 cmp word ptr edBuf,'43'
 jne test_bad
 mov ax,1c0dh
 call p12_edit_event
 cmp edErr,2
 jne test_bad
 cmp p12EditMode,1
 jne test_bad
 call p12_draw
 jc test_bad
 mov shot,'E'
 call save_frame
 jc test_bad
 mov ax,011bh
 call p12_edit_event
 cmp p12EditMode,0
 jne test_bad
 cmp byte ptr coordPair,-8
 jne test_bad
 cmp byte ptr coordPair+1,8
 jne test_bad
 ; Empty field: Enter asks for a number. Zero is accepted.
 xor bx,bx
 call p12_edit_begin
 mov ax,0e08h
 call p12_edit_event
 mov ax,0e08h
 call p12_edit_event
 mov ax,1c0dh
 call p12_edit_event
 cmp edErr,1
 jne test_bad
 mov ax,0b30h
 call p12_edit_event
 mov ax,1c0dh
 call p12_edit_event
 cmp p12EditMode,0
 jne test_bad
 cmp byte ptr coordPair,0
 jne test_bad
 cmp byte ptr coordPair+1,8
 jne test_bad
 mov al,oldMode
 xor ah,ah
 int 10h
ifdef STACKPROBE
 call stk_report
endif
 mov ax,4c00h
 int 21h
test_bad:
 mov al,oldMode
 xor ah,ah
 int 10h
ifdef STACKPROBE
 call stk_report
endif
 mov ax,4c01h
 int 21h
main endp

save_frame proc near
 mov shotPlane,0
 mov shot+1,'0'
save_plane:
 mov dx,3ceh
 mov al,4
 mov ah,shotPlane
 out dx,ax
 mov dx,offset shot
 xor cx,cx
 mov ah,3ch
 int 21h
 jc save_fail
 mov shotHandle,ax
 mov bx,ax
 push ds
 mov ax,0a000h
 mov ds,ax
 xor dx,dx
 mov cx,38400
 mov ah,40h
 int 21h
 pop ds
 jc save_close_fail
 cmp ax,38400
 jne save_close_fail
 mov ah,3eh
 int 21h
 jc save_fail
 inc shotPlane
 inc byte ptr shot+1
 cmp shotPlane,4
 jb save_plane
 clc
 ret
save_close_fail:
 mov ah,3eh
 int 21h
save_fail:
 stc
 ret
save_frame endp
end main

