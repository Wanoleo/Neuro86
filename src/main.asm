.8086
jumps
.model small
.stack 100h
.data
include gatedata.inc
include pointdat.inc
include digitdat.inc
include digitvar.inc
include vgadat.inc
include uidata.inc
include deskdat.inc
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
main proc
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
    cmp word ptr ds:[81h],5420h
    jne setup_ds
    inc bx
setup_ds:
    mov ax,@data
    mov ds,ax
    mov testing,bl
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
    mov ax,4c00h
    int 21h
failed:
    mov ax,4c01h
    int 21h
main endp
end main










