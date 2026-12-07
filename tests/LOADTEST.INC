load_test proc near
 mov choiceGate,0
 call load_model
 jc load_test_fail
 cmp gate,1
 jne load_test_fail
 cmp choiceGate,1
 jne load_test_fail
 clc
 ret
load_test_fail:
 stc
 ret
load_test endp
