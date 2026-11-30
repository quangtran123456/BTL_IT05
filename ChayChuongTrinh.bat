@echo off
cd /d "%~dp0"
if not exist build\SieuThi.exe powershell -NoProfile -ExecutionPolicy Bypass -File build.ps1
if not exist build\SieuThi.exe exit /b 1
build\SieuThi.exe
pause
