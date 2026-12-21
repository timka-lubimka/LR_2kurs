$ErrorActionPreference = 'Stop'
$PSScriptRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $PSScriptRoot

$pgRoot = 'C:\msys64\ucrt64'
if (-not (Test-Path "$pgRoot\include\libpq-fe.h")) {
    throw 'Установите пакет mingw-w64-ucrt-x86_64-postgresql через pacman.'
}
& g++ -std=c++17 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8 -Iinclude "-I$pgRoot\include" src/main.cpp src/db.cpp src/catalog.cpp src/orders.cpp src/menu.cpp "-L$pgRoot\lib" -lpq -o lr6.exe
if ($LASTEXITCODE -ne 0) { throw 'Ошибка сборки' }
Write-Host 'Собрано: lr6.exe'
