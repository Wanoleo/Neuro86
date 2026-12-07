from pathlib import Path
p=Path('modern/graphics12/D12DRAW.INC')
s=p.read_text()
start=s.index('d12_draw proc near')
prefix_start=s.index('\n',start)+1
marker=' ; Three architecture descriptors.'
end=s.index(marker,prefix_start)
prefix=s[prefix_start:end]
prefix=prefix.replace('d12_draw_bad','d12_shell_bad')
prefix=prefix.replace('mov si,offset d12Title','mov si,d12ShellTitle').replace('mov si,offset d12Subtitle','mov si,d12ShellSubtitle').replace('mov si,offset d12Footer','mov si,d12ShellFooter')
prefix=prefix.replace(' mov dx,56\n mov bp,24', ' mov ax,d12ShellNav\n mov bx,28\n mul bx\n add ax,56\n mov dx,ax\n mov ax,3\n mov bx,112\n mov bp,24')
assert 'mov si,d12ShellTitle' in prefix and 'mov ax,d12ShellNav' in prefix
entry=''' mov d12ShellTitle,offset d12Title
 mov d12ShellSubtitle,offset d12Subtitle
 mov d12ShellFooter,offset d12Footer
 mov d12ShellNav,0
 call d12_shell
 jc d12_draw_bad
'''
s=s[:prefix_start]+entry+s[end:]
insert=s.index('; AX=BIOS key.')
s=s[:insert]+''' ; Shared shell for dashboard and migrated module screens.
d12_shell proc near
'''+prefix+''' clc
 ret
d12_shell_bad:
 stc
 ret
d12_shell endp
'''+s[insert:]
p.write_text(s,encoding='ascii')
