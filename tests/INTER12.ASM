.8086
jumps
.model small
.stack 400h
; Interaction regression (A05/A07/A12/A20-A23 repair, candidate 04).
; Test harness only, never packaged. Keys are delivered by KEYFEED.INC
; one at a time when the program is idle in ui_wait, as a person types;
; keys marked busy are typed while training runs. Frames seen at every
; idle point of the first journey are saved as Knnp.RAW, and partial
; ("no clear") redraws are saved next to full redraws of the same state
; (Ixp.RAW / Fxp.RAW) for tests/checkinteract12.py.
; Physical keyboard/mouse behaviour (key hold, real clicks) is outside
; what this harness can establish.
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
iaName db 'IA0.RAW',0
iaPlane db 0
iaScreen db 0
jGateEdit label word
 dw 0,2267h
 dw 0,1265h
 dw 0,0C2Dh
 dw 0,0635h
 dw 0,0F09h
 dw 0,0433h
 dw 0,0F09h
 dw 0,0C2Dh
 dw 0,0332h
 dw 0,0F09h
 dw 0,0332h
 dw 0,0B30h
 dw 0,0B30h
 dw 0,1C0Dh
 dw 0,0E08h
 dw 0,1C0Dh
 dw 0,1F73h
 dw 0,011Bh
 dw 0,011Bh
 dw 0,1C0Dh
jGateEditEnd label word
jDigitCancel label word
 dw 0,2064h
 dw 0,1474h
 dw 3,011Bh
 dw 0,011Bh
 dw 0,011Bh
 dw 0,1C0Dh
jDigitCancelEnd label word
jDigitAhead label word
 dw 0,2064h
 dw 0,1474h
 dw 1,2E63h
 dw 1,1C0Dh
 dw 0,1474h
 dw 0,1474h
 dw 0,011Bh
 dw 0,011Bh
 dw 0,1C0Dh
jDigitAheadEnd label word
jGateCancel label word
 dw 0,2267h
 dw 0,4D00h
 dw 0,4D00h
 dw 0,4D00h
 dw 0,4D00h
 dw 0,1C0Dh
 dw 10,011Bh
 dw 0,1F73h
 dw 0,011Bh
 dw 0,011Bh
 dw 0,1C0Dh
jGateCancelEnd label word
jGateCap label word
 dw 0,2267h
 dw 0,1C0Dh
 dw 0,011Bh
 dw 0,011Bh
 dw 0,1C0Dh
jGateCapEnd label word
jPlotEdit label word
 dw 0,1970h
 dw 0,1265h
 dw 0,0C2Dh
 dw 0,0837h
 dw 0,0F09h
 dw 0,0635h
 dw 0,1C0Dh
 dw 0,1265h
 dw 0,0837h
 dw 0,011Bh
 dw 0,1265h
 dw 0,0A39h
 dw 0,1C0Dh
 dw 0,011Bh
 dw 0,011Bh
 dw 0,011Bh
 dw 0,1C0Dh
jPlotEditEnd label word
jGateCancelEdit label word
 dw 0,2267h
 dw 0,1265h
 dw 0,0837h
 dw 0,0837h
 dw 0,011Bh
 dw 0,1265h
 dw 0,0E08h
 dw 0,0E08h
 dw 0,0E08h
 dw 0,1C0Dh
 dw 0,011Bh
 dw 0,011Bh
 dw 0,011Bh
 dw 0,1C0Dh
jGateCancelEditEnd label word
jWeights label word
 dw 0,2064h
 dw 0,1157h
 dw 0,0837h
 dw 0,011Bh
 dw 0,011Bh
 dw 0,011Bh
 dw 0,1C0Dh
jWeightsEnd label word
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
STKTAG equ <'INTER12 '>
include STKPROBE.INC
endif
include KEYFEED.INC

; SI = journey table (pairs: busy delay, key), DI = its end. Queue it.
queue_journey proc near
qj_loop:
 cmp si,di
 jae qj_done
 lodsw
 mov cs:kfBusyMode,al
 lodsw
 mov cx,ax
 call queue_key
 jc qj_bad
 jmp qj_loop
qj_done:
 mov cs:kfBusyMode,0
 clc
 ret
qj_bad:
 stc
 ret
queue_journey endp

; Run one journey through the real dashboard loop. CF on failure or if
; the script was not consumed exactly at idle points.
run_journey proc near
 call queue_journey
 jc rj_bad
 call d12_run
 jc rj_bad
 cmp cs:kfOverrun,0
 jne rj_bad
 mov ax,cs:kfHead
 cmp ax,cs:kfTail
 jne rj_bad
 clc
 ret
rj_bad:
 stc
 ret
run_journey endp

save_frame proc near
 mov iaPlane,0
 mov iaName+2,'0'
sf_plane:
 mov dx,3ceh
 mov al,4
 mov ah,iaPlane
 out dx,ax
 mov dx,offset iaName
 xor cx,cx
 mov ah,3ch
 int 21h
 jc sf_fail
 mov bx,ax
 push ds
 mov ax,0a000h
 mov ds,ax
 xor dx,dx
 mov cx,38400
 mov ah,40h
 int 21h
 pop ds
 jc sf_close_fail
 cmp ax,38400
 jne sf_close_fail
 mov ah,3eh
 int 21h
 jc sf_fail
 inc iaPlane
 inc iaName+2
 cmp iaPlane,4
 jb sf_plane
 clc
 ret
sf_close_fail:
 mov ah,3eh
 int 21h
sf_fail:
 stc
 ret
save_frame endp

; AH = screen (0 gate, 1 2D, 2 digit) for ia_draw.
ia_draw proc near
 cmp iaScreen,0
 jne ia_draw_p
 call g12_draw
 ret
ia_draw_p:
 cmp iaScreen,1
 jne ia_draw_d
 call p12_draw
 ret
ia_draw_d:
 call dg12_draw
 ret
ia_draw endp

; AL = case letter, AH = screen. Draw the current state without clearing
; (as an interaction does), save I<case>, redraw it in full, save F<case>.
partial_full proc near
 mov iaName+1,al
 mov iaScreen,ah
 mov d12Repaint,1
 call ia_draw
 jc pf_bad
 mov iaName,'I'
 call save_frame
 jc pf_bad
 mov d12Repaint,0
 call ia_draw
 jc pf_bad
 mov iaName,'F'
 call save_frame
 ret
pf_bad:
 stc
 ret
partial_full endp

enter_mode12 proc near
 mov graphical,1
 mov c12Active,1
 mov ax,12h
 int 10h
 call c12_palette
 ret
enter_mode12 endp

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
 call digit_fixtures
 mov al,2
 jc test_bad
 ; ---- J1: Gate Lab typed parameters reach the engine; frames captured.
 mov cs:kfCapture,1
 mov si,offset jGateEdit
 mov di,offset jGateEditEnd
 call run_journey
 mov al,3
 jc test_bad
 mov cs:kfCapture,0
 mov al,4
 cmp g12Edit,0
 jne test_bad
 cmp choiceLimit,20
 jne test_bad
 cmp valid,1
 jne test_bad
 cmp gate,0
 jne test_bad
 ; Typed (-5,3,-2) then one Step epoch of AND: hand trace (-4,3,-2),
 ; two mistakes in that epoch.
 mov al,5
 cmp epoch,1
 jne test_bad
 cmp w1,-4
 jne test_bad
 cmp w2,3
 jne test_bad
 cmp bias,-2
 jne test_bad
 cmp miss,2
 jne test_bad
 cmp limit,20
 jne test_bad
 ; ---- J2: Esc during digit training stops before epoch 3; control
 ; returns without Enter; the model is the 2 completed epochs.
 mov si,offset jDigitCancel
 mov di,offset jDigitCancelEnd
 call run_journey
 mov al,6
 jc test_bad
 mov al,7
 cmp uiCancel,1
 jne test_bad
 cmp dEpoch,2
 jne test_bad
 cmp dModel,1
 jne test_bad
 cmp dg12Msg,4
 jne test_bad
 ; ---- J3: keys typed during training (C, Enter) are discarded, not
 ; replayed; repeated T trains each time and returns.
 mov vGrid,1
 mov si,offset jDigitAhead
 mov di,offset jDigitAheadEnd
 call run_journey
 mov al,8
 jc test_bad
 mov al,9
 cmp vGrid,1
 jne test_bad
 cmp dg12Msg,3
 jne test_bad
 cmp dEpoch,4
 jne test_bad
 cmp dMist,0
 jne test_bad
 cmp uiCancel,0
 jne test_bad
 mov vGrid,0
 ; ---- J4: XOR, Esc during gate training after epoch 10; Step continues
 ; the stopped model consistently.
 mov choiceLimit,100
 mov choiceGate,0
 mov si,offset jGateCancel
 mov di,offset jGateCancelEnd
 call run_journey
 mov al,10
 jc test_bad
 mov al,11
 cmp gate,4
 jne test_bad
 cmp epoch,11
 jne test_bad
 cmp valid,1
 jne test_bad
 cmp miss,0
 je test_bad
 cmp histCount,11
 jne test_bad
 ; ---- J5: training to the cap terminates and returns by itself.
 mov si,offset jGateCap
 mov di,offset jGateCapEnd
 call run_journey
 mov al,12
 jc test_bad
 mov al,13
 cmp epoch,100
 jne test_bad
 cmp miss,0
 je test_bad
 cmp uiCancel,0
 jne test_bad
 ; ---- J6: 2D X/Y editor: typed values commit, Esc cancels, 9 rejected.
 mov si,offset jPlotEdit
 mov di,offset jPlotEditEnd
 call run_journey
 mov al,14
 jc test_bad
 mov al,15
 cmp byte ptr coordPair,-7
 jne test_bad
 cmp byte ptr coordPair+1,5
 jne test_bad
 cmp p12EditMode,0
 jne test_bad
 ; ---- J7: Gate editor Esc leaves the model unchanged; empty is refused.
 mov ax,w1
 push ax
 mov si,offset jGateCancelEdit
 mov di,offset jGateCancelEditEnd
 call run_journey
 pop bx
 mov al,16
 jc test_bad
 mov al,17
 cmp w1,bx
 jne test_bad
 cmp g12Edit,0
 jne test_bad
 cmp epoch,100
 jne test_bad
 ; ---- J8: digit keys select the weights neuron.
 mov si,offset jWeights
 mov di,offset jWeightsEnd
 call run_journey
 mov al,18
 jc test_bad
 mov al,19
 cmp dg12Neuron,7
 jne test_bad
 ; ---- Partial (no clear) redraws equal full redraws of the same state.
 call enter_mode12
 ; Gate: untrained -> trained AND, cap 9.
 call g12_do_reset
 mov choiceGate,0
 mov choiceLimit,100
 mov d12Repaint,0
 call g12_draw
 mov al,20
 jc test_bad
 mov choiceLimit,9
 call g12_do_train
 mov al,'A'
 mov ah,0
 call partial_full
 mov al,21
 jc test_bad
 ; Gate: editing the cap with a range error.
 mov bx,3
 call g12_edit_begin
 mov ax,0332h
 call g12_edit_key
 mov ax,0b30h
 call g12_edit_key
 mov ax,0b30h
 call g12_edit_key
 mov ax,1c0dh
 call g12_edit_key
 mov al,22
 cmp edErr,2
 jne test_bad
 mov al,'B'
 mov ah,0
 call partial_full
 mov al,23
 jc test_bad
 ; Gate: edit cancelled, XOR capped at 9.
 mov ax,011bh
 call g12_edit_key
 mov choiceGate,4
 call g12_do_train
 mov al,'C'
 mov ah,0
 call partial_full
 mov al,24
 jc test_bad
 ; 2D: untrained -> trained, editing Y with an error.
 call p12_do_reset
 mov d12Repaint,0
 call p12_draw
 mov al,25
 jc test_bad
 call p12_do_train
 mov bx,1
 call p12_edit_begin
 mov ax,0a39h
 call p12_edit_event
 mov ax,1c0dh
 call p12_edit_event
 mov al,'D'
 mov ah,1
 call partial_full
 mov al,26
 jc test_bad
 ; 2D: committed point.
 mov ax,0e08h
 call p12_edit_event
 mov ax,0534h
 call p12_edit_event
 mov ax,1c0dh
 call p12_edit_event
 mov al,'E'
 mov ah,1
 call partial_full
 mov al,27
 jc test_bad
 ; Digit: prediction with scores -> trained message -> error -> cleared.
 call digit_fixtures
 call dg12_do_train
 mov vGrid,1
 mov vGrid+5,1
 call dg12_do_recognize
 mov d12Repaint,0
 call dg12_draw
 mov al,28
 jc test_bad
 call dg12_do_train
 mov al,'G'
 mov ah,2
 call partial_full
 mov al,29
 jc test_bad
 mov dg12Error,1
 mov al,'H'
 mov ah,2
 call partial_full
 mov al,30
 jc test_bad
 mov dg12Error,0
 call dg12_do_clear
 mov al,'J'
 mov ah,2
 call partial_full
 mov al,31
 jc test_bad
 mov al,oldMode
 xor ah,ah
 int 10h
 mov ah,0fh
 int 10h
 and al,7fh
 cmp al,oldMode
 mov al,32
 jne test_bad
ifdef STACKPROBE
 call stk_report
endif
 call kf_remove
 mov ax,4c00h
 int 21h
test_bad:
 push ax
 mov al,oldMode
 xor ah,ah
 int 10h
 pop ax
ifdef STACKPROBE
 call stk_report
endif
 call kf_remove
 mov ah,4ch
 int 21h
main endp
end main
