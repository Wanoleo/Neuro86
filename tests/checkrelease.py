"""A28 consistency check: package, stages, hashes and reports agree.

usage: checkrelease.py PACKAGE_DIR ZIP STAGE1 STAGE2 REPORT [REPORT...]
* both clean stages produced byte-identical NEURO86.EXE and that is the
  packaged dist/NEURO86.EXE;
* every MANIFEST.SHA256 entry matches and every packaged file is listed;
* the ZIP contains exactly the package files with identical bytes;
* each REPORT names the executable SHA-256 and the ZIP SHA-256.
"""
import hashlib
import sys
import zipfile
from pathlib import Path


def sha(data):
    return hashlib.sha256(data).hexdigest().upper()


pkg, zpath, s1, s2 = (Path(a) for a in sys.argv[1:5])
reports = [Path(a) for a in sys.argv[5:]]
fail = []
e1 =(s1 / 'NEURO86.EXE').read_bytes()
e2 = (s2 / 'NEURO86.EXE').read_bytes()
exe = (pkg / 'dist' / 'NEURO86.EXE').read_bytes()
if e1 != e2:
    fail.append('clean stages differ')
if exe != e1:
    fail.append('packaged executable differs from stage executable')
exe_hash = sha(exe)
manifest = {}
for line in (pkg / 'MANIFEST.SHA256').read_text().splitlines():
    h, rel = line.split('  ', 1)
    manifest[rel] = h
files = {p.relative_to(pkg).as_posix() for p in pkg.rglob('*') if p.is_file()} - {'MANIFEST.SHA256'}
if set(manifest) != files:
    fail.append(f'manifest/file set mismatch: {sorted(set(manifest) ^ files)[:5]}')
for rel, h in manifest.items():
    if (pkg / rel).exists() and sha((pkg / rel).read_bytes()) != h:
        fail.append(f'manifest hash mismatch {rel}')
zip_bytes = zpath.read_bytes()
zip_hash = sha(zip_bytes)
with zipfile.ZipFile(zpath) as z:
    names = {n.replace('\\', '/') for n in z.namelist() if not n.endswith('/')}
    if names != files | {'MANIFEST.SHA256'}:
        fail.append(f'zip/package file set mismatch: {sorted(names ^ (files | {"MANIFEST.SHA256"}))[:5]}')
    for n in z.namelist():
        if not n.endswith('/') and z.read(n) != (pkg / n.replace('\\', '/')).read_bytes():
            fail.append(f'zip member differs: {n}')
for r in reports:
    text = r.read_text(encoding='utf-8', errors='replace').upper()
    for label, h in (('executable', exe_hash), ('ZIP', zip_hash)):
        if h not in text:
            fail.append(f'{r} does not name the {label} SHA-256 {h}')
print(f'executable SHA-256 {exe_hash}')
print(f'ZIP SHA-256 {zip_hash}')
print(f'{len(manifest)} manifest entries; {len(reports)} reports checked')
if fail:
    for f in fail:
        print('FAIL ' + f)
    sys.exit(1)
print('PASS: identical clean-stage executables, packaged executable, manifest, ZIP contents and report hashes correspond')
