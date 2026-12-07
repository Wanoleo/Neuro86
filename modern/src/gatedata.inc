tables label byte
db 0,0,0,0,1,0,1,0,0,1,1,1
db 0,0,0,0,1,1,1,0,1,1,1,1
db 0,0,1,0,1,1,1,0,1,1,1,0
db 0,0,1,0,1,0,1,0,0,1,1,0
db 0,0,0,0,1,1,1,0,1,1,1,0
tablesEnd label byte
gate dw 0
epoch dw 0
limit dw 100
row dw 0
miss dw 0
w1 dw 0
w2 dw 0
bias dw 0
delta dw 0
valid db 0
; 1 after the user typed W1/W2/Bias: Step continues from them at epoch 0.
manualStart db 0
savedSP dw 0
savedDS dw 0
savedES dw 0
