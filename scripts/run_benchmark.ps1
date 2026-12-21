$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $Root

New-Item -ItemType Directory -Force -Path "build", "results" | Out-Null

# Tìm trình biên dịch C++ khả dụng
$compiler = $null
$isMSVC = $false
if (Get-Command g++ -ErrorAction SilentlyContinue) {
    $compiler = "g++"
} elseif (Get-Command clang++ -ErrorAction SilentlyContinue) {
    $compiler = "clang++"
} elseif (Get-Command cl -ErrorAction SilentlyContinue) {
    $compiler = "cl"
    $isMSVC = $true
} else {
    Write-Error "Chua tim thay trinh bien dich C++ (g++, clang++ hoac cl.exe). Vui long cai MinGW-w64/MSYS2 hoac Visual Studio Build Tools."
}

Write-Host "Su dung trinh bien dich: $compiler" -ForegroundColor Cyan

if ($isMSVC) {
    & cl /std:c++17 /O2 /EHsc /W4 src\test_floyd_warshall.cpp /Fe:build\test_floyd_warshall.exe
    & cl /std:c++17 /O2 /EHsc /W4 src\floyd_warshall_cli.cpp /Fe:build\floyd_warshall_cli.exe
    & cl /std:c++17 /O2 /EHsc /W4 src\benchmark_floyd_warshall.cpp /Fe:build\benchmark_floyd_warshall.exe
} else {
    & $compiler -std=c++17 -O2 -Wall -Wextra src/test_floyd_warshall.cpp -o build/test_floyd_warshall.exe
    & $compiler -std=c++17 -O2 -Wall -Wextra src/floyd_warshall_cli.cpp -o build/floyd_warshall_cli.exe
    & $compiler -std=c++17 -O2 -Wall -Wextra src/benchmark_floyd_warshall.cpp -o build/benchmark_floyd_warshall.exe
}

Write-Host "`n--- 1. CHAY UNIT TEST ---" -ForegroundColor Yellow
& .\build\test_floyd_warshall.exe

# Kiểm tra bộ 40 tệp benchmark
$benchFiles = Get-ChildItem -Path "tests/benchmark" -Filter "*.txt" -ErrorAction SilentlyContinue
if (-not $benchFiles -or $benchFiles.Count -lt 40) {
    Write-Host "`n--- 2. SINH 40 BO DU LIEU BENCHMARK ---" -ForegroundColor Yellow
    if (Get-Command python -ErrorAction SilentlyContinue) {
        & python scripts/generate_tests.py
    } elseif (Get-Command py -ErrorAction SilentlyContinue) {
        & py scripts/generate_tests.py
    } else {
        Write-Error "Chua co 40 tep trong tests/benchmark va khong tim thay Python."
    }
}

Write-Host "`n--- 3. CHAY BENCHMARK FLOYD-WARSHALL (5 LAN/BO) ---" -ForegroundColor Yellow
& .\build\benchmark_floyd_warshall.exe --runs 5 --out "results/floyd_warshall_summary.csv"

if (Get-Command python -ErrorAction SilentlyContinue) {
    Write-Host "`n--- 4. KIEM TRA CHUAN CSV ---" -ForegroundColor Yellow
    & python scripts/validate_csv.py "results/floyd_warshall_summary.csv"
}

Write-Host "`nHOAN TAT! Ket qua luu tai results/floyd_warshall_summary.csv" -ForegroundColor Green
