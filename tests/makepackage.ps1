param([Parameter(Mandatory)][string]$Stage,[Parameter(Mandatory)][string]$Name,[string[]]$Evidence=@())
# Assemble an academic package candidate from a verified stage.  The
# executable comes from the stage; launcher, guest batch, config and README
# from modern/; specifications from docs/; source from modern/src.  Writes
# MANIFEST.SHA256 (every packaged file) and build/<Name>.zip.  Never
# overwrites an existing candidate.
$ErrorActionPreference='Stop'
$root=(Get-Location).Path
$out=Join-Path $root "build/$Name"
$zip="$out.zip"
if ((Test-Path -LiteralPath $out) -or (Test-Path -LiteralPath $zip)) {throw "Candidate $Name already exists"}
foreach ($required in "$Stage/NEURO86.EXE",'modern/RUN_NEURO86.bat','modern/PACKAGE_README.md','modern/NEURO86.CONF','modern/RUNAPP.BAT') {
    if (!(Test-Path -LiteralPath $required)) {throw "Missing $required"}
}
New-Item -ItemType Directory "$out/dist","$out/docs","$out/source","$out/evidence" | Out-Null
Copy-Item -LiteralPath modern/RUN_NEURO86.bat "$out/RUN_NEURO86.bat"
Copy-Item -LiteralPath modern/PACKAGE_README.md "$out/README.md"
Copy-Item -LiteralPath "$Stage/NEURO86.EXE",modern/NEURO86.CONF,modern/RUNAPP.BAT -Destination "$out/dist"
Copy-Item docs/* "$out/docs"
Copy-Item modern/src/* "$out/source"
foreach ($e in $Evidence) {Copy-Item -LiteralPath $e "$out/evidence"}
$files=Get-ChildItem -LiteralPath $out -Recurse -File | Sort-Object FullName
$lines=foreach ($f in $files) {
    $rel=$f.FullName.Substring($out.Length+1).Replace('\','/')
    "$((Get-FileHash -LiteralPath $f.FullName -Algorithm SHA256).Hash)  $rel"
}
$lines | Set-Content -Encoding ascii "$out/MANIFEST.SHA256"
Compress-Archive -Path "$out/*" -DestinationPath $zip
"Candidate: $zip"
"ZIP SHA256: $((Get-FileHash -LiteralPath $zip -Algorithm SHA256).Hash)"
"EXE SHA256: $((Get-FileHash -LiteralPath "$out/dist/NEURO86.EXE" -Algorithm SHA256).Hash)"
"Files: $($files.Count)"
