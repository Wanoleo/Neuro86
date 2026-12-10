; Called only from the existing trainer after a completed epoch.
; Preserve the trainer state; report any drawing failure via g12Fault.
g12_progress proc near
 pushf
 push ax
 push bx
 push cx
 push dx
 push si
 push di
 push bp
 push ds
 push es
 mov cx,408
 mov dx,182
 mov bx,80
 mov bp,32
 mov al,0
 call c12_rect
 jc g12_progress_bad
 mov ax,epoch
 mov cx,408
 mov dx,186
 mov bx,0f03h
 call c12_number
 jc g12_progress_bad
 mov cx,516
 mov dx,182
 mov bx,80
 mov bp,32
 mov al,0
 call c12_rect
 jc g12_progress_bad
 mov bx,histCount
 dec bx
 xor ax,ax
 mov al,histAcc[bx]
 mov cx,516
 mov dx,186
 mov bx,0a03h
 call c12_number
 jc g12_progress_bad
 mov cx,408
 mov dx,254
 mov bx,80
 mov bp,32
 mov al,0
 call c12_rect
 jc g12_progress_bad
 mov ax,miss
 mov cx,408
 mov dx,258
 mov bx,0f03h
 call c12_number
 jc g12_progress_bad
 mov cx,516
 mov dx,254
 mov bx,80
 mov bp,32
 mov al,0
 call c12_rect
 jc g12_progress_bad
 mov si,offset g12Training
 mov cx,516
 mov dx,262
 mov bx,1
 mov al,14
 call c12_text
 jc g12_progress_bad
 jmp g12_progress_done
g12_progress_bad:
 mov g12Fault,1
g12_progress_done:
 pop es
 pop ds
 pop bp
 pop di
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 popf
 ret
g12_progress endp
; A truth-table view uses the real active gate, target table and scorer.
g12_truth_draw proc near
 mov d12ShellTitle,offset g12TruthTitle
 mov d12ShellSubtitle,offset g12TruthBack
 mov d12ShellFooter,offset g12TruthBack
 mov d12ShellNav,1
 call d12_shell
 jc g12_truth_bad
 call d12_header_back
 jc g12_truth_bad
 mov cx,144
 mov dx,104
 mov bx,480
 mov bp,256
 call g12_panel
 jc g12_truth_bad
 cmp valid,1
 jne g12_truth_empty
 mov si,offset g12TruthCols
 mov cx,168
 mov dx,128
 mov bx,2
 mov al,11
 call c12_text
 jc g12_truth_bad
 mov g12Index,0
g12_truth_row:
 mov ax,g12Index
 mov row,ax
 shr ax,1
 mov cx,168
 mov dx,g12Index
 shl dx,1
 shl dx,1
 shl dx,1
 shl dx,1
 shl dx,1
 add dx,160
 mov bx,0f02h
 call c12_number
 jc g12_truth_bad
 mov ax,g12Index
 and ax,1
 mov cx,248
 mov bx,0f02h
 call c12_number
 jc g12_truth_bad
 mov ax,gate
 mov bx,12
 mul bx
 mov bx,ax
 mov ax,g12Index
 mov cx,3
 mul cx
 add bx,ax
 xor ax,ax
 mov al,tables[bx+2]
 mov g12X,ax
 mov cx,328
 mov dx,g12Index
 shl dx,1
 shl dx,1
 shl dx,1
 shl dx,1
 shl dx,1
 add dx,160
 mov bx,0f02h
 call c12_number
 jc g12_truth_bad
 call score
 call activate
 mov cx,440
 mov dx,g12Index
 shl dx,1
 shl dx,1
 shl dx,1
 shl dx,1
 shl dx,1
 add dx,160
 ; Correct predictions green; a wrong row is red and marked.
 mov bx,0a02h
 cmp ax,g12X
 je g12_truth_pred
 mov bx,0c02h
g12_truth_pred:
 call c12_number
 jc g12_truth_bad
 cmp bh,0ch
 jne g12_truth_next
 mov si,offset g12Wrong
 mov cx,488
 mov bx,2
 mov al,12
 call c12_text
 jc g12_truth_bad
g12_truth_next:
 inc g12Index
 cmp g12Index,4
 jb g12_truth_row
 cmp gate,4
 jne g12_truth_done
 mov si,offset g12XorNote
 mov cx,168
 mov dx,320
 mov bx,2
 mov al,14
 call c12_text
 jc g12_truth_bad
 jmp g12_truth_done
g12_truth_empty:
 mov si,offset g12NoModel
 mov cx,168
 mov dx,160
 mov bx,2
 mov al,14
 call c12_text
 jc g12_truth_bad
g12_truth_done:
 clc
 ret
g12_truth_bad:
 stc
 ret
g12_truth_draw endp
