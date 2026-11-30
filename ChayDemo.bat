@echo off
cd /d "%~dp0"
if not exist build\SieuThiGiaoDien.exe powershell -NoProfile -ExecutionPolicy Bypass -File build.ps1
if not exist build\SieuThiGiaoDien.exe exit /b 1
if not exist build\demo-gui mkdir build\demo-gui
if not exist build\demo-gui\SieuThi.txt copy data\SieuThi.txt build\demo-gui\SieuThi.txt >nul
start "" build\SieuThiGiaoDien.exe "%~dp0build\demo-gui\SieuThi.txt"
