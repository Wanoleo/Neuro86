param([Parameter(Mandatory)][string]$Directory)
# Stage the complete modern regression, but assemble the application and
# every Mode 12 harness with the test-only /dSTACKPROBE watermark probe.
# Each DOS process appends "TAG USED SIZE" to \STACK.HW.  Not a release build.
$ErrorActionPreference='Stop'
& ./tests/stagemodern.ps1 $Directory
foreach ($name in 'build.bat','MORE12.BAT') {
    $path=Join-Path $Directory $name
    $text=Get-Content -Raw $path
    $count=([regex]::Matches($text,[regex]::Escape('T:\TASM /la '))).Count
    if ($count -lt 1) {throw "No TASM invocation in $name"}
    $text.Replace('T:\TASM /la ','T:\TASM /dSTACKPROBE /la ') | Set-Content -NoNewline -Encoding ascii $path
}
