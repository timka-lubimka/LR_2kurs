@echo off
setlocal
cd /d "%~dp0"
if not exist bin mkdir bin
cd go
go build -o ..\bin\lr3-go.exe . || exit /b 1
cd ..
echo OK: bin\lr3-go.exe
