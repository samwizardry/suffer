param(
    [string]$BuildDir = "out/build/win-x64-client-debug",
    [string]$Filter = "",
    [int]$Jobs = [Environment]::ProcessorCount
)

$ErrorActionPreference = "Stop"

# 1. Check clang-tidy availability
if (-not (Get-Command clang-tidy -ErrorAction SilentlyContinue)) {
    Write-Host "Error: 'clang-tidy' was not found in PATH." -ForegroundColor Red
    Write-Host "Install 'C++ Clang Compiler for Windows' via Visual Studio Installer or LLVM, and ensure clang-tidy is in PATH." -ForegroundColor Yellow
    exit 1
}

# 2. Check compile_commands.json
$compileDbPath = Join-Path $BuildDir "compile_commands.json"
if (-not (Test-Path $compileDbPath)) {
    Write-Host "Error: '$compileDbPath' not found." -ForegroundColor Red
    Write-Host "Configure and build the preset first:" -ForegroundColor Yellow
    Write-Host "  cmake --preset win-x64-client-debug"
    Write-Host "  cmake --build --preset win-x64-client-debug"
    exit 1
}

$entries = Get-Content -Path $compileDbPath -Raw | ConvertFrom-Json
if (-not $entries -or $entries.Count -eq 0) {
    Write-Host "Error: '$compileDbPath' is empty." -ForegroundColor Red
    exit 1
}

# 3. Collect active .cpp files from compile_commands.json
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path.Replace('\', '/')
$cppFiles = @($entries |
    ForEach-Object { $_.file.Replace('\', '/') } |
    Where-Object {
        $_.StartsWith("$repoRoot/", [System.StringComparison]::OrdinalIgnoreCase) -and
        $_ -match '/(engine|apps|games)/.*\.cpp$'
    } |
    Sort-Object -Unique)

# 4. Collect .h files from the same active target directories
$activeDirs = $cppFiles |
    ForEach-Object {
        if ($_ -match "^$([regex]::Escape($repoRoot))/((?:engine|apps|games)/[^/]+)/") {
            "$repoRoot/$($Matches[1])"
        }
    } |
    Sort-Object -Unique

$headerFiles = @()
foreach ($dir in $activeDirs) {
    if (Test-Path $dir) {
        $headerFiles += Get-ChildItem -Path $dir -Recurse -Filter "*.h" |
            ForEach-Object { $_.FullName.Replace('\', '/') }
    }
}
$headerFiles = @($headerFiles | Sort-Object -Unique)

$files = @($cppFiles + $headerFiles | Sort-Object -Unique)
if ($Filter) {
    $files = @($files | Where-Object { $_ -like "*$Filter*" -or $_ -match $Filter })
}

if ($files.Count -eq 0) {
    Write-Host "No matching .h/.cpp files found." -ForegroundColor Yellow
    exit 0
}

$workerCount = [Math]::Max(1, $Jobs)
Write-Host "Running clang-tidy on $($files.Count) file(s) across $workerCount thread(s)..." -ForegroundColor Cyan

$pool = [runspacefactory]::CreateRunspacePool(1, $workerCount)
$pool.Open()
$tasks = foreach ($file in $files) {
    $isHeader = $file.EndsWith(".h", [System.StringComparison]::OrdinalIgnoreCase)
    $ps = [powershell]::Create().AddScript({
        param($f, $b, $hdr)
        if ($hdr) {
            $output = & clang-tidy -p $b --extra-arg=/TP --quiet $f 2>&1
        }
        else {
            $output = & clang-tidy -p $b --quiet $f 2>&1
        }
        $code = $LASTEXITCODE
        [PSCustomObject]@{
            File     = $f
            ExitCode = $code
            Output   = if ($output) { (($output | ForEach-Object { $_.ToString() }) -join [Environment]::NewLine).Trim() } else { "" }
        }
    }).AddArgument($file).AddArgument($BuildDir).AddArgument($isHeader)
    $ps.RunspacePool = $pool
    [PSCustomObject]@{ Pipe = $ps; Handle = $ps.BeginInvoke() }
}

$hasIssues = $false
try {
    foreach ($task in $tasks) {
        $res = $task.Pipe.EndInvoke($task.Handle)
        $task.Pipe.Dispose()
        if ($res.Output) {
            $hasIssues = $true
            Write-Host $res.Output
        }
        elseif ($res.ExitCode -ne 0) {
            $hasIssues = $true
            Write-Host "clang-tidy failed (exit $($res.ExitCode)): $($res.File)" -ForegroundColor Red
        }
    }
}
finally {
    $pool.Close()
    $pool.Dispose()
}

if ($hasIssues) {
    exit 1
}

Write-Host "clang-tidy: 0 warnings!" -ForegroundColor Green
exit 0
