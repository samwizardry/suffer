param(
    [string]$BuildDir = "out/build/win-x64-client-clang-debug",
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
    Write-Host "Configure and build the Clang preset first (to generate .pcm module files and compile_commands.json):" -ForegroundColor Yellow
    Write-Host "  cmake --preset win-x64-client-clang-debug"
    Write-Host "  cmake --build --preset win-x64-client-clang-debug"
    exit 1
}

$entries = Get-Content -Path $compileDbPath -Raw | ConvertFrom-Json
if (-not $entries -or $entries.Count -eq 0) {
    Write-Host "Error: '$compileDbPath' is empty." -ForegroundColor Red
    exit 1
}

# 3. Guard against MSVC compile_commands.json (.ifc modules are incompatible with clang-tidy)
$firstCmd = $entries[0].command
if (-not $firstCmd -and $entries[0].arguments) {
    $firstCmd = $entries[0].arguments[0]
}
if ($firstCmd -match '(^|[\\/\s"])cl(\.exe)?(["\s]|$)' -and $firstCmd -notmatch 'clang-cl') {
    Write-Host "Error: '$compileDbPath' was generated with MSVC cl.exe (.ifc modules)." -ForegroundColor Red
    Write-Host "clang-tidy cannot parse MSVC .ifc modules. Use the Clang preset instead:" -ForegroundColor Yellow
    Write-Host "  cmake --preset win-x64-client-clang-debug"
    Write-Host "  cmake --build --preset win-x64-client-clang-debug"
    Write-Host "  pwsh scripts/lint.ps1"
    exit 1
}

# 4. Verify Ninja generation and built Clang .pcm modules
$ninjaPath = Join-Path $BuildDir "build.ninja"
$hasPcm = [bool](Get-ChildItem -Path $BuildDir -Recurse -Filter "*.pcm" -ErrorAction SilentlyContinue | Select-Object -First 1)
if (-not (Test-Path $ninjaPath) -or -not $hasPcm) {
    Write-Host "Error: C++23 module artifacts (.pcm / build.ninja) were not found in '$BuildDir'." -ForegroundColor Red
    Write-Host "Note: VS bundled CMake 4.3.1 does not support clang-cl + MSVC STL 'import std;'." -ForegroundColor Yellow
    Write-Host "Configure and build using CMake 4.5+ (e.g. 'C:\Program Files\CMake\bin\cmake.exe'):" -ForegroundColor Yellow
    Write-Host "  Remove-Item -Recurse -Force `"$BuildDir`""
    Write-Host "  & `"C:\Program Files\CMake\bin\cmake.exe`" --preset win-x64-client-clang-debug"
    Write-Host "  & `"C:\Program Files\CMake\bin\cmake.exe`" --build --preset win-x64-client-clang-debug"
    exit 1
}

$hasModmap = [bool]($entries | Where-Object {
    $cmd = if ($_.command) { $_.command } elseif ($_.arguments) { $_.arguments -join ' ' } else { '' }
    $cmd -match '\.modmap\b|-fmodule-file'
} | Select-Object -First 1)

if (-not $hasModmap) {
    Write-Host "Error: '$compileDbPath' does not contain C++23 module map references (@*.modmap / -fmodule-file)." -ForegroundColor Red
    Write-Host "Ensure the preset was configured and built with CMake 4.5+ (e.g. 'C:\Program Files\CMake\bin\cmake.exe')." -ForegroundColor Yellow
    exit 1
}

# 5. Collect repo .cppm / .cpp files from compile_commands.json (skips std.ixx and disabled targets)
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path.Replace('\', '/')
$files = $entries |
    ForEach-Object { $_.file.Replace('\', '/') } |
    Where-Object {
        $_.StartsWith("$repoRoot/", [System.StringComparison]::OrdinalIgnoreCase) -and
        $_ -match '/(engine|apps|games)/.*\.(cppm|cpp)$'
    } |
    Sort-Object -Unique

if ($Filter) {
    $files = $files | Where-Object { $_ -like "*$Filter*" -or $_ -match $Filter }
}

$files = @($files)
if ($files.Count -eq 0) {
    Write-Host "No matching .cppm/.cpp files found in '$compileDbPath'." -ForegroundColor Yellow
    exit 0
}

$workerCount = [Math]::Max(1, $Jobs)
Write-Host "Running clang-tidy on $($files.Count) file(s) across $workerCount thread(s)..." -ForegroundColor Cyan

$pool = [runspacefactory]::CreateRunspacePool(1, $workerCount)
$pool.Open()
$tasks = foreach ($file in $files) {
    $ps = [powershell]::Create().AddScript({
        param($f, $b)
        $output = & clang-tidy -p $b --quiet $f 2>&1
        $code = $LASTEXITCODE
        [PSCustomObject]@{
            File     = $f
            ExitCode = $code
            Output   = if ($output) { (($output | ForEach-Object { $_.ToString() }) -join [Environment]::NewLine).Trim() } else { "" }
        }
    }).AddArgument($file).AddArgument($BuildDir)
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
