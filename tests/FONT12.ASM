.8086
jumps
.model small
.stack 400h
; Type specimen (candidate 05). Test harness only, never packaged.
; Draws every printable character in every text style on the real
; application palette, saves the frame as S0..S3.RAW and the fonts the
; renderer copied from the VGA BIOS as FONT.BIN (95*14 bytes of the 8x14
; font, then 95*16 bytes of the 8x16 font) for host-side text checks.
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
fShot db 'S0.RAW',0
fPlane db 0
fName db 'FONT.BIN',0
sp0 db 'Neuro86 type specimen: VGA ROM 8x14 / 8x16',0
sp1 db 'Body 8x14',0
sp2 db ' !"#$%&''()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\]^_`abc',0
sp3 db 'defghijklmnopqrstuvwxyz{|}~',0
sp4 db 'Value 8x16',0
sp5 db ' !"#$%&''()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\]^_`abc',0
sp6 db 'defghijklmnopqrstuvwxyz{|}~',0
sp7 db 'Heading bold 8x16',0
sp8 db ' !"#$%&''()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\]^_`a',0
sp9 db 'bcdefghijklmnopqrstuvwxyz{|}~',0
sp10 db 'Confusables',0
sp11 db '0O 1Il| 5S 8B 9g 2Z 6b qp yj rn vv w',0
sp12 db 'Signed: -32768 -999 -8 -1 0 1 8 999 32767 2147483647',0
sp13 db 'Ops: + - * / = < > ( ) [ ] % : , . ; ! ? _ ^ ~ # & @',0
sp14 db 'Gate laboratory  Digit studio  Weighted sum  Epoch cap',0
sp15 db 'Success: model converged',0
sp16 db 'Warning: epoch limit',0
sp17 db 'Error: out of range',0
sp18 db '0123456789-',0
.code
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
STKTAG equ <'FONT12  '>
include STKPROBE.INC
endif
save_frame proc near
 mov fPlane,0
 mov fShot+1,'0'
sfp:
 mov dx,3ceh
 mov al,4
 mov ah,fPlane
 out dx,ax
 mov dx,offset fShot
 xor cx,cx
 mov ah,3ch
 int 21h
 jc sff
 mov bx,ax
 push ds
 mov ax,0a000h
 mov ds,ax
 xor dx,dx
 mov cx,38400
 mov ah,40h
 int 21h
 pop ds
 jc sff
 mov ah,3eh
 int 21h
 jc sff
 inc fPlane
 inc fShot+1
 cmp fPlane,4
 jb sfp
 clc
 ret
sff:
 stc
 ret
save_frame endp
main proc
ifdef STACKPROBE
 call stk_fill
endif
 mov ax,@data
 mov ds,ax
 mov ah,0fh
 int 10h
 and al,7fh
 mov oldMode,al
 mov ax,12h
 int 10h
 call c12_palette
 mov cx,0
 mov dx,0
 mov bx,640
 mov bp,480
 mov ax,0
 call c12_rect
 mov al,2
 jc bad
 mov cx,8
 mov dx,50
 mov bx,624
 mov bp,422
 mov al,8
 mov ah,1
 call c12_panel
 mov al,3
 jc bad
 mov si,offset sp0
 mov cx,16
 mov dx,60
 mov bl,4
 mov al,15
 call c12_text
 mov al,10
 jc bad
 mov si,offset sp1
 mov cx,16
 mov dx,86
 mov bl,0
 mov al,7
 call c12_text
 mov al,11
 jc bad
 mov si,offset sp2
 mov cx,16
 mov dx,102
 mov bl,1
 mov al,15
 call c12_text
 mov al,12
 jc bad
 mov si,offset sp3
 mov cx,16
 mov dx,120
 mov bl,1
 mov al,15
 call c12_text
 mov al,13
 jc bad
 mov si,offset sp4
 mov cx,16
 mov dx,142
 mov bl,0
 mov al,7
 call c12_text
 mov al,14
 jc bad
 mov si,offset sp5
 mov cx,16
 mov dx,158
 mov bl,2
 mov al,15
 call c12_text
 mov al,15
 jc bad
 mov si,offset sp6
 mov cx,16
 mov dx,178
 mov bl,2
 mov al,15
 call c12_text
 mov al,16
 jc bad
 mov si,offset sp7
 mov cx,16
 mov dx,202
 mov bl,0
 mov al,7
 call c12_text
 mov al,17
 jc bad
 mov si,offset sp8
 mov cx,16
 mov dx,218
 mov bl,4
 mov al,15
 call c12_text
 mov al,18
 jc bad
 mov si,offset sp9
 mov cx,16
 mov dx,238
 mov bl,4
 mov al,15
 call c12_text
 mov al,19
 jc bad
 mov si,offset sp10
 mov cx,16
 mov dx,262
 mov bl,0
 mov al,7
 call c12_text
 mov al,20
 jc bad
 mov si,offset sp11
 mov cx,16
 mov dx,278
 mov bl,2
 mov al,15
 call c12_text
 mov al,21
 jc bad
 mov si,offset sp12
 mov cx,16
 mov dx,300
 mov bl,1
 mov al,15
 call c12_text
 mov al,22
 jc bad
 mov si,offset sp13
 mov cx,16
 mov dx,318
 mov bl,1
 mov al,15
 call c12_text
 mov al,23
 jc bad
 mov si,offset sp14
 mov cx,16
 mov dx,336
 mov bl,1
 mov al,11
 call c12_text
 mov al,24
 jc bad
 mov si,offset sp15
 mov cx,16
 mov dx,354
 mov bl,1
 mov al,10
 call c12_text
 mov al,25
 jc bad
 mov si,offset sp16
 mov cx,240
 mov dx,354
 mov bl,1
 mov al,14
 call c12_text
 mov al,26
 jc bad
 mov si,offset sp17
 mov cx,440
 mov dx,354
 mov bl,1
 mov al,12
 call c12_text
 mov al,27
 jc bad
 mov si,offset sp18
 mov cx,16
 mov dx,378
 mov bl,3
 mov al,15
 call c12_text
 mov al,28
 jc bad
 call save_frame
 mov al,4
 jc bad
 mov dx,offset fName
 xor cx,cx
 mov ah,3ch
 int 21h
 mov al,5
 jc bad
 mov bx,ax
 mov dx,offset c12Vga14
 mov cx,95*30
 mov ah,40h
 int 21h
 mov al,6
 jc bad
 mov ah,3eh
 int 21h
 mov al,oldMode
 xor ah,ah
 int 10h
ifdef STACKPROBE
 call stk_report
endif
 mov ax,4c00h
 int 21h
bad:
 push ax
 mov al,oldMode
 xor ah,ah
 int 10h
 pop ax
ifdef STACKPROBE
 call stk_report
endif
 mov ah,4ch
 int 21h
main endp
end main
