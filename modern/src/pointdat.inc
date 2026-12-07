trainPts db -8,-4,0,7,2,1,2,-5,0,-2,6,1,-3,1,0,4,-1,1,0,-3,0,0,4,1
trainEnd label byte
testPts db -8,1,0,8,-1,1,-1,-2,0,2,2,1,1,-4,0,-1,5,1
testEnd label byte
pointW dw 0,0,0
pointEpoch dw 0
pointMiss dw 0
pointCursor dw 0
pointScore dw 0
pointGuess dw 0
pointHdr db '2D held-out: x y label score prediction',13,10,'$'
pointFail db 'Invalid 2D fixture or arithmetic overflow.',13,10,'$'
