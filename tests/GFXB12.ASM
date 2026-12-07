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
shot db 'G0.RAW',0
shotPlane db 0
shotHandle dw 0
negDir db 'NEG',0
upDir db '..',0
lname db 'L.RAW',0
fname db 'FONT.BIN',0
; Extreme 32-bit digit scores (dd): INT32_MIN, INT32_MAX, low word 8000h
; negative/positive, zero, -1, 1, +-98304-range and the reachable minimum.
gfxScores dd 80000000h, 7FFFFFFFh, 0FFFF8000h, 00008000h, 0, 0FFFFFFFFh, 1, 98301, -98304, -59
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
STKTAG equ <'GFXB12  '>
include STKPROBE.INC
endif
; Graphics boundary regression.  Every model comes through the real
; read_model/load_model validation and real training; frames are saved for
; host decoding of the rendered 32-bit values.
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
 ; Case G: converged v1 model w1=w2=bias=32767, inputs 1,1.
 call load_model
 jc test_bad
 cmp w1,32767
 jne test_bad
 mov bits,3
 call g12_draw
 jc test_bad
 mov shot,'G'
 call save_frame
 jc test_bad
 ; Case N/I: paused v2 model w1=w2=bias=-32768, limit 100; one real step.
 mov dx,offset negDir
 mov ah,3bh
 int 21h
 jc test_bad
 call load_model
 jc test_bad
 mov dx,offset upDir
 mov ah,3bh
 int 21h
 jc test_bad
 cmp loaded,0
 jne test_bad
 cmp w1,-32768
 jne test_bad
 mov c12Active,0
 call g12_do_step
 mov c12Active,1
 cmp g12Error,0
 jne test_bad
 cmp lastUpdateValid,1
 jne test_bad
 cmp lastRow,3
 jne test_bad
 cmp word ptr updateScore,8000h
 jne test_bad
 cmp word ptr updateScore+2,0FFFEh
 jne test_bad
 cmp w1,-32767
 jne test_bad
 cmp w2,-32767
 jne test_bad
 cmp bias,-32767
 jne test_bad
 mov bits,3
 call g12_draw
 jc test_bad
 mov shot,'N'
 call save_frame
 jc test_bad
 call i12_draw
 jc test_bad
 mov shot,'I'
 call save_frame
 jc test_bad
 ; Case D: digit score chart with extreme 32-bit values and tie colouring.
 mov si,offset gfxScores
 mov di,offset dScores
 mov cx,20
 push ds
 pop es
 cld
 rep movsw
 mov dModel,1
 mov dg12Msg,2
 mov dTie,1
 mov dBest,0
 call dg12_draw
 jc test_bad
 mov shot,'D'
 call save_frame
 jc test_bad
 ; Case L: legacy Mode 13h inspector after the same real update.
 push es
 mov ax,1130h
 mov bh,3
 int 10h
 mov fontSeg,es
 mov fontOfs,bp
 pop es
 mov ax,13h
 int 10h
 call set_theme
 call inspect_page
 call save_legacy
 jc test_bad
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

; Save the 64000-byte Mode 13h frame to L.RAW and the 8x8 font to FONT.BIN.
save_legacy proc near
 mov dx,offset lname
 xor cx,cx
 mov ah,3ch
 int 21h
 jc legacy_fail
 mov bx,ax
 push ds
 mov ax,0a000h
 mov ds,ax
 xor dx,dx
 mov cx,64000
 mov ah,40h
 int 21h
 pop ds
 jc legacy_close
 cmp ax,64000
 jne legacy_close
 mov ah,3eh
 int 21h
 jc legacy_fail
 mov dx,offset fname
 xor cx,cx
 mov ah,3ch
 int 21h
 jc legacy_fail
 mov bx,ax
 push ds
 mov dx,fontOfs
 mov ds,fontSeg
 mov cx,1024
 mov ah,40h
 int 21h
 pop ds
 jc legacy_close
 cmp ax,1024
 jne legacy_close
 mov ah,3eh
 int 21h
 jc legacy_fail
 clc
 ret
legacy_close:
 mov ah,3eh
 int 21h
legacy_fail:
 stc
 ret
save_legacy endp
end main
