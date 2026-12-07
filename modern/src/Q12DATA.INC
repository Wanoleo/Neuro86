q12Title db 'Help and shortcuts',0
q12Sub db 'Navigation, modules and limitations',0
q12Footer db 'Esc back to dashboard',0
q12Back db 'Esc Back',0
q12Head0 db 'Navigation',0
q12Head1 db 'Gate and 2D',0
q12Head2 db 'Digit studio',0
q12Head3 db 'Limitations',0
q12Line0 db 'Arrows + Enter: select module',0
q12Line1 db 'G P D T I F: open modules',0
q12Line2 db 'H heatmap, Esc back or exit',0
q12Line3 db 'Mouse: click cards and buttons',0
q12Line4 db 'Gate: Enter train, S step, +/- cap',0
q12Line5 db 'R reset, V truth, 1/2 inputs',0
q12Line6 db '2D: Enter train, E edit X/Y',0
q12Line7 db 'Tab field, Enter apply, Esc cancel',0
q12Line8 db 'Arrows move, Space toggles cell',0
q12Line9 db 'T train, Enter predict, C clear',0
q12Line10 db 'W weights; scores are not odds',0
q12Line11 db 'Synthetic data, not handwriting',0
q12Line12 db 'Linear gates cannot solve XOR',0
q12Line13 db 'Model checksum is not security',0
q12Headings dw q12Head0,q12Head1,q12Head2,q12Head3
q12Lines dw q12Line0,q12Line1,q12Line2,q12Line3,q12Line4,q12Line5,q12Line6,q12Line7,q12Line8,q12Line9,q12Line10,q12Line11,q12Line12,q12Line13
q12Panel dw 0
q12Line dw 0
q12X dw 0
q12Y dw 0
