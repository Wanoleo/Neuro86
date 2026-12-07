import runpy,contextlib,io
with contextlib.redirect_stdout(io.StringIO()): d=runpy.run_path('tests/digitref.py')
print('neuron 4 bias:',d['weights'][4][-1])
