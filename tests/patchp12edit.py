from pathlib import Path
p=Path('modern/src/P12INPUT.INC')
s=p.read_text()
a=s.index('p12_act_edit:'); b=s.index('p12_act_table:',a)
s=s[:a]+'''p12_act_edit:
 mov p12Focus,1
 call p12_edit_begin
 jmp g_p12_redraw
'''+s[b:]
a=s.index('p12_edit_key:'); b=s.index('p12_poll_resume:',a)
s=s[:a]+'''p12_edit_key:
 call p12_edit_event
 jmp g_p12_redraw
'''+s[b:]
s += '''
; Draft both fields until Enter; Esc cancels without mutating active coordinates.
p12_edit_begin proc near
 mov p12EditMode,1
 mov p12EditField,0
 mov p12Error,0
 xor bx,bx
p12_edit_init:
 mov al,coordPair[bx]
 mov p12Draft[bx],al
 mov p12DraftSign[bx],0
 test al,80h
 jz p12_edit_init_mag
 neg al
 mov p12DraftSign[bx],1
p12_edit_init_mag:
 mov p12DraftMag[bx],al
 mov p12DraftCount[bx],0
 inc bx
 cmp bx,2
 jb p12_edit_init
 ret
p12_edit_begin endp
; AL=key. Invalid or repeated digits require Backspace before commit.
p12_edit_event proc near
 cmp al,27
 je p12_event_cancel
 cmp al,9
 je p12_event_tab
 cmp al,8
 je p12_event_clear
 cmp al,13
 je p12_event_commit
 cmp al,'-'
 je p12_event_sign
 cmp al,'0'
 jb p12_event_invalid
 cmp al,'8'
 ja p12_event_invalid
 xor bx,bx
 mov bl,p12EditField
 cmp p12DraftCount[bx],0
 jne p12_event_invalid
 sub al,'0'
 mov p12DraftMag[bx],al
 mov p12DraftCount[bx],1
 mov p12Error,0
 jmp p12_event_update
p12_event_sign:
 cmp p12Error,0
 jne p12_event_done
 xor bx,bx
 mov bl,p12EditField
 xor p12DraftSign[bx],1
 jmp p12_event_update
p12_event_clear:
 xor bx,bx
 mov bl,p12EditField
 mov p12DraftMag[bx],0
 mov p12DraftSign[bx],0
 mov p12DraftCount[bx],0
 mov p12Error,0
p12_event_update:
 mov al,p12DraftMag[bx]
 cmp p12DraftSign[bx],0
 je p12_event_store
 neg al
p12_event_store:
 mov p12Draft[bx],al
p12_event_done:
 ret
p12_event_tab:
 cmp p12Error,0
 jne p12_event_done
 xor p12EditField,1
 ret
p12_event_commit:
 cmp p12Error,0
 jne p12_event_done
 mov ax,word ptr p12Draft
 mov word ptr coordPair,ax
 mov p12Ready,1
 mov p12EditMode,0
 ret
p12_event_cancel:
 mov p12EditMode,0
 mov p12Error,0
 ret
p12_event_invalid:
 mov p12Error,1
 ret
p12_edit_event endp
'''
p.write_text(s,encoding='ascii')
