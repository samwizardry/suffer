param(
    [string]$BuildDir = "out/build/win-x64-client-debug"
)

$files = Get-ChildItem -Path engine, apps, games -Recurse -Include *.h, *.cpp |
    Where-Object { $_.Name -notin 'pch.h', 'CorePch.h' }

Write-Host "Running clang-tidy on $($files.Count) files across $([Environment]::ProcessorCount) threads..." -ForegroundColor Cyan

$pool = [runspacefactory]::CreateRunspacePool(1, [Environment]::ProcessorCount)
$pool.Open()
$jobs = foreach ($file in $files) {
    $ps = [powershell]::Create().AddScript({
        param($f, $b)
        $out = & clang-tidy -p $b --extra-arg=/TP --quiet $f 2>&1
        if ($out) { ($out | Out-String).Trim() }
    }).AddArgument($file.FullName).AddArgument($BuildDir)
    $ps.RunspacePool = $pool
    [PSCustomObject]@{ Pipe = $ps; Handle = $ps.BeginInvoke() }
}

$hasWarnings = $false
foreach ($job in $jobs) {
    $res = $job.Pipe.EndInvoke($job.Handle)
    $job.Pipe.Dispose()
    if ($res) {
        $hasWarnings = $true
        Write-Host $res
    }
}
$pool.Close()

if (-not $hasWarnings) {
    Write-Host "clang-tidy: 0 warnings!" -ForegroundColor Green
}