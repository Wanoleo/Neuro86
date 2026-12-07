param([string]$Candidate='build/rc01',[string]$OutputDirectory='build/Launcher QA')
$ErrorActionPreference='Stop'
$root=(Get-Location).Path
$base=Join-Path $root $OutputDirectory
if (Test-Path -LiteralPath $base) {throw 'Use a fresh launcher QA directory'}
New-Item -ItemType Directory $base | Out-Null
$results=@()
$oldTool=$env:DOSBOX_EXE
$oldUnattended=$env:NEURO86_UNATTENDED
try {
    $env:NEURO86_UNATTENDED='1'
    foreach ($case in 'missing-dist','missing-tool','relocated success','guest-failure') {
        $folder=Join-Path $base $case
        New-Item -ItemType Directory "$folder/dist" | Out-Null
        Copy-Item RUN_NEURO86.bat $folder
        $env:DOSBOX_EXE='C:\Program Files\DOSBox Staging\dosbox.exe'
        if ($case -ne 'missing-dist') {
            Copy-Item "$Candidate/NEURO86.EXE",packaging/NEURO86.CONF,packaging/RUNAPP.BAT "$folder/dist"
        }
        if ($case -eq 'missing-tool') {$env:DOSBOX_EXE=Join-Path $folder 'nonexistent.exe'}
        if ($case -eq 'relocated success') {
            Copy-Item "$Candidate/EXITKEYS.COM" "$folder/dist"
            # Test-only BIOS queue seeds Esc/Enter before the real no-argument application.
            $guest=Get-Content packaging/RUNAPP.BAT -Raw
            Set-Content -Encoding ascii "$folder/dist/RUNAPP.BAT" ("@echo off`r`nEXITKEYS`r`n"+$guest)
        }
        if ($case -eq 'guest-failure') {
            # DOS loads a headerless executable as COM: MOV AX,4C01h; INT 21h.
            # This is explicitly a failing test fixture, not the candidate application.
            [IO.File]::WriteAllBytes("$folder/dist/NEURO86.EXE",[byte[]](0xb8,0x01,0x4c,0xcd,0x21))
        }
        $p=Start-Process -FilePath $env:ComSpec -ArgumentList ('/d /c ""'+$folder+'\RUN_NEURO86.bat""') -WorkingDirectory "$root/tests" -WindowStyle Hidden -PassThru -RedirectStandardOutput "$folder/stdout.txt" -RedirectStandardError "$folder/stderr.txt"
        if (!$p.WaitForExit(30000)) {throw "Launcher timeout: $case"}
        $expected=if($case -eq 'relocated success'){0}else{1}
        if ($p.ExitCode -ne $expected) {throw "$case returned $($p.ExitCode), expected $expected"}
        if ($case -eq 'relocated success' -and !(Test-Path "$folder/dist/EXIT.OK")) {throw 'Missing fresh success marker'}
        if ($case -eq 'guest-failure' -and !(Test-Path "$folder/dist/EXIT.ERR")) {throw 'Missing guest failure marker'}
        $results += "$case : PASS, exit $($p.ExitCode)"
    }
} finally {
    $env:DOSBOX_EXE=$oldTool
    $env:NEURO86_UNATTENDED=$oldUnattended
}
$results
