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
STKTAG equ <'NAV12   '>
include STKPROBE.INC
endif
include KEYFEED.INC
main proc
ifdef STACKPROBE
 call stk_fill
endif
 mov ax,@data
 mov ds,ax
 call kf_install
 mov ah,0fh
 int 10h
 and al,7fh
 mov oldMode,al
 ; Queue G -> ? -> Esc -> Esc -> Enter through actual BIOS polling.
 mov cx,2267h
 call queue_key
 jc test_bad
 mov cx,353fh
 call queue_key
 jc test_bad
 mov cx,011bh
 call queue_key
 jc test_bad
 mov cx,011bh
 call queue_key
 jc test_bad
 mov cx,1c0dh
 call queue_key
 jc test_bad
 call d12_run
 jc test_bad
 cmp al,27
 jne test_bad
 cmp q12Panel,4
 jne test_bad
 mov ah,0fh
 int 10h
 and al,7fh
 cmp al,oldMode
 jne test_bad
 ; Modal back remains usable by keyboard; digit selection is retained.
 mov ax,12h
 int 10h
 call c12_palette
 mov d12Mouse,0
 mov cx,011bh
 call queue_key
 jc test_bad
 call g12_truth_modal
 jc test_bad
 cmp g12Index,4
 jne test_bad
 mov cx,011bh
 call queue_key
 jc test_bad
 call p12_table_modal
 jc test_bad
 mov cx,0534h
 call queue_key
 jc test_bad
 mov cx,011bh
 call queue_key
 jc test_bad
 call dg12_weights_modal
 jc test_bad
 cmp dg12Neuron,4
 jne test_bad
 mov al,oldMode
 xor ah,ah
 int 10h
 ; Every scripted key was consumed at an idle point, none extra.
 cmp cs:kfOverrun,0
 jne test_bad
 mov ax,cs:kfHead
 cmp ax,cs:kfTail
 jne test_bad
ifdef STACKPROBE
 call stk_report
endif
 call kf_remove
 mov ax,4c00h
 int 21h
test_bad:
 mov al,oldMode
 xor ah,ah
 int 10h
ifdef STACKPROBE
 call stk_report
endif
 call kf_remove
 mov ax,4c01h
 int 21h
main endp
; queue_key: test-only key feed in KEYFEED.INC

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





