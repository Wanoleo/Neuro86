; Test-only stack high-water probe, assembled only with /dSTACKPROBE.
; STKSIZE must equal the program's .stack size and STKTAG an 8-character
; text equate; its last character is replaced by the first command-tail
; character when present.  stk_fill must be the first call of the program entry so
; that the caller SP equals the loader's initial SP and DS is the PSP.  It fills the unused
; stack below its own frame with STKPAT.  stk_report scans upward from
; the stack base for the first overwritten word and appends one line
;   TAG      USED  SIZE
; to \STACK.HW on the current drive.  USED is initial SP minus the lowest
; overwritten offset: it includes application frames and any interrupt,
; BIOS, DOS, driver or emulator frames that happened to land on the
; application stack during the run.  Both routines preserve all
; registers, DS, ES and flags.  Data lives in the code segment.
STKPAT equ 0D1F5h
stkTop dw 0
stkBase dw 0
stkLine db STKTAG,' 00000 00000',13,10
stkFile db '\STACK.HW',0

stk_fill proc near
 pushf
 push ax
 push cx
 push di
 push es
 cmp byte ptr ds:[80h],2
 jb stk_untagged
 mov al,ds:[82h]
 mov cs:stkLine+7,al
stk_untagged:
 mov ax,sp
 add ax,12
 mov cs:stkTop,ax
 sub ax,STKSIZE
 mov cs:stkBase,ax
 mov di,ax
 mov cx,sp
 sub cx,ax
 shr cx,1
 mov ax,ss
 mov es,ax
 mov ax,STKPAT
 cld
 rep stosw
 pop es
 pop di
 pop cx
 pop ax
 popf
 ret
stk_fill endp

; Store AX as five decimal digits at CS:DI..DI+4.
stk_digits proc near
 push ax
 push bx
 push cx
 push dx
 add di,4
 mov bx,10
 mov cx,5
stk_digit:
 xor dx,dx
 div bx
 add dl,'0'
 mov cs:[di],dl
 dec di
 loop stk_digit
 pop dx
 pop cx
 pop bx
 pop ax
 ret
stk_digits endp

stk_report proc near
 pushf
 push ax
 push bx
 push cx
 push dx
 push di
 push ds
 push es
 cld
 mov ax,ss
 mov es,ax
 mov di,cs:stkBase
 mov cx,STKSIZE/2
 mov ax,STKPAT
 repe scasw
 je stk_none
 sub di,2
stk_none:
 mov ax,cs:stkTop
 sub ax,di
 mov di,offset stkLine+9
 call stk_digits
 mov ax,STKSIZE
 mov di,offset stkLine+15
 call stk_digits
 push cs
 pop ds
 mov dx,offset stkFile
 mov ax,3d01h
 int 21h
 jnc stk_opened
 mov dx,offset stkFile
 xor cx,cx
 mov ah,3ch
 int 21h
 jc stk_done
stk_opened:
 mov bx,ax
 xor cx,cx
 xor dx,dx
 mov ax,4202h
 int 21h
 jc stk_close
 mov dx,offset stkLine
 mov cx,22
 mov ah,40h
 int 21h
stk_close:
 mov ah,3eh
 int 21h
stk_done:
 pop es
 pop ds
 pop di
 pop dx
 pop cx
 pop bx
 pop ax
 popf
 ret
stk_report endp
