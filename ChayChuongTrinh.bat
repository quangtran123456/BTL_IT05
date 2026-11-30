@echo off
cd /d "%~dp0"
if not exist build\SieuThiGiaoDien.exe powershell -NoProfile -ExecutionPolicy Bypass -File build.ps1
if not exist build\SieuThiGiaoDien.exe (
    pause
    exit /b 1
)
start "" build\SieuThiGiaoDien.exe
