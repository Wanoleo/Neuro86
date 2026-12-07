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
ready db 'NEURO86 READY',13,10,'$'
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
include C12DIAG.INC
ifdef STACKPROBE
STKSIZE equ 400h
STKTAG equ <'NEURO86 '>
include STKPROBE.INC
endif
main proc
ifdef STACKPROBE
    call stk_fill
endif
    xor bx,bx
    cmp byte ptr ds:[80h],2
    jne setup_ds
    cmp word ptr ds:[81h],5620h
    jne check_t
    mov bx,2
    jmp setup_ds
check_t:
    cmp word ptr ds:[81h],4420h
    jne check_graphics
    mov bx,3
    jmp setup_ds
check_graphics:
    cmp word ptr ds:[81h],4720h
    jne check_trace
    mov bx,4
    jmp setup_ds
check_trace:
    cmp word ptr ds:[81h],5320h
    jne check_extended
    mov bx,5
    jmp setup_ds
check_extended:
    cmp word ptr ds:[81h],5120h
    jne check_original
    mov bx,6
    jmp setup_ds
check_original:
    cmp word ptr ds:[81h],5920h
    jne check_d12_test
    mov bx,8
    jmp setup_ds
check_d12_test:
    cmp word ptr ds:[81h],5820h
    jne check_d12_done
    mov bx,9
    jmp setup_ds
check_d12_done:
    cmp word ptr ds:[81h],5a20h
    jne check_trace_entry
    mov bx,7
    jmp setup_ds
check_trace_entry:
    cmp word ptr ds:[81h],5420h
    jne setup_ds
    inc bx
setup_ds:
    mov ax,@data
    mov ds,ax
    mov testing,bl
    cmp bl,9
    jne d12_not_test
    mov d12AutoExit,1
    jmp d12_selected_mode
d12_not_test:
    cmp bl,8
    jne c12_mode_check
d12_selected_mode:
    call d12_run
    jc failed
    cmp al,27
    je success
    xor ah,ah
    mov cx,ax
    mov ah,5
    int 16h
    or al,al
    jnz failed
    cmp d12AutoExit,0
    je d12_launch_legacy
    mov cx,011bh
    mov ah,5
    int 16h
    or al,al
    jnz failed
    mov cx,011bh
    mov ah,5
    int 16h
    or al,al
    jnz failed
    mov cx,1c0dh
    mov ah,5
    int 16h
    or al,al
    jnz failed
d12_launch_legacy:
    call desktop
    cmp vFail,0
    jne failed
    jmp success
c12_mode_check:
    cmp bl,7
    jne c12_not_selected
    call c12_diagnostic
    jc failed
    jmp success
c12_not_selected:
    cmp bl,2
    jne regular_mode
    call video_test
    jc failed
    jmp success
regular_mode:
    cmp bl,5
    jne normal_checks
    call step_test
    jc failed
    jmp success
normal_checks:
    cmp bl,6
    jne ordinary_entry
    mov extendedRun,1
    mov bx,4
ordinary_entry:
    cmp bl,1
    je run_tests
    cmp bl,3
    je diagnostic
    cmp bl,4
    jne open_desktop
    mov guided,1
open_desktop:
    call desktop
    cmp vFail,0
    jne failed
    jmp success
diagnostic:
    call menu
    jmp success
run_tests:
    mov savedSP,sp
    mov savedDS,ds
    mov savedES,es
    call math_test
    jc failed
all_gates:
    call train
    jc failed
    inc gate
    cmp gate,5
    jb all_gates
    cmp savedSP,sp
    jne failed
    mov ax,ds
    cmp ax,savedDS
    jne failed
    mov ax,es
    cmp ax,savedES
    jne failed
    mov dx,offset ready
    mov ah,09h
    int 21h
success:
ifdef STACKPROBE
    call stk_report
endif
    mov ax,4c00h
    int 21h
failed:
ifdef STACKPROBE
    call stk_report
endif
    mov ax,4c01h
    int 21h
main endp
end main






















