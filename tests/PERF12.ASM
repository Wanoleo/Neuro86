.8086
jumps
.model small
.stack 400h
; Interaction performance probe (test harness only, never packaged).
; Times representative Mode 12h operations with the DOS clock (INT 21h
; 2Ch, 1/100 s resolution) and writes PERF.TXT: one line per operation,
; "<code> <centiseconds for perfReps calls>". Emulated time under DOSBox
; cpu_cycles=20000; real hardware timing differs.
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
perfName db 'PERF.TXT',0
perfHandle dw 0
perfStart dw 0
perfReps equ 5
perfLine db 'XX 00000',13,10
perfCode dw 0
perfProc dw 0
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

; DOS clock in centiseconds within the current hour (wraps hourly).
perf_now proc near
 mov ah,2ch
 int 21h
 push dx
 mov al,cl
 xor ah,ah
 mov bx,6000
 mul bx
 mov bx,ax
 pop dx
 push dx
 mov al,dh
 xor ah,ah
 mov cl,100
 mul cl
 add bx,ax
 pop dx
 xor dh,dh
 add bx,dx
 mov ax,bx
 ret
perf_now endp

; perfProc = routine, perfCode = two-letter tag. Calls it perfReps times.
perf_case proc near
 call perf_now
 mov perfStart,ax
 mov cx,perfReps
perf_case_loop:
 push cx
 call word ptr perfProc
 pop cx
 loop perf_case_loop
 call perf_now
 sub ax,perfStart
 jns perf_case_pos
 add ax,36000
perf_case_pos:
 mov bx,perfCode
 mov word ptr perfLine,bx
 mov di,offset perfLine+7
 mov bx,10
 mov cx,5
perf_digit:
 xor dx,dx
 div bx
 add dl,'0'
 mov [di],dl
 dec di
 loop perf_digit
 mov ah,40h
 mov bx,perfHandle
 mov cx,10
 mov dx,offset perfLine
 int 21h
 ret
perf_case endp

main proc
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
 mov ah,5bh
 xor cx,cx
 mov dx,offset perfName
 int 21h
 jc perf_bad
 mov perfHandle,ax
 call digit_fixtures
 jc perf_bad
 mov perfCode,'AD'
 mov perfProc,offset d12_draw
 call perf_case
 mov perfCode,'GG'
 mov perfProc,offset g12_draw
 call perf_case
 mov perfCode,'PP'
 mov perfProc,offset p12_draw
 call perf_case
 mov perfCode,'DD'
 mov perfProc,offset dg12_draw
 call perf_case
 mov perfCode,'TD'
 mov perfProc,offset dg12_do_train
 call perf_case
 mov perfCode,'TG'
 mov perfProc,offset g12_do_train
 call perf_case
 mov perfCode,'TP'
 mov perfProc,offset p12_do_train
 call perf_case
 mov ah,3eh
 mov bx,perfHandle
 int 21h
 mov al,oldMode
 xor ah,ah
 int 10h
 mov ax,4c00h
 int 21h
perf_bad:
 mov al,oldMode
 xor ah,ah
 int 10h
 mov ax,4c01h
 int 21h
main endp
end main
