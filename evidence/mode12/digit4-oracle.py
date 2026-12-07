import runpy,contextlib,io
with contextlib.redirect_stdout(io.StringIO()):
 d=runpy.run_path('tests/digitref.py')
x=[int(c) for c in '10010100101001011111000100001000010']+[1]
a=[sum(u*v for u,v in zip(w,x)) for w in d['weights']]
print('independent scores',a,'prediction',a.index(max(a)))
