$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Force build/obj | Out-Null
    $sources = @(
        'DungChung/TienIch.cpp',
        'SanPham/SanPham.cpp',
        'HoaDon/HoaDon.cpp',
        'ThongKe/ThongKe.cpp',
        'ChuongTrinh/LuuTru.cpp',
        'GiaoDien/GiaoDien.cpp',
        'SanPham/GiaoDienSanPham.cpp',
        'HoaDon/GiaoDienHoaDon.cpp',
        'ThongKe/GiaoDienThongKe.cpp'
    )
    $includes = @('DungChung', 'SanPham', 'HoaDon', 'ThongKe', 'ChuongTrinh', 'GiaoDien')
    $gpp = Get-Command g++ -ErrorAction SilentlyContinue
    if ($gpp) {
        $flags = @('-std=c++17', '-O2', '-Wall', '-Wextra', '-Wpedantic', '-static') + ($includes | ForEach-Object { '-I' + $_ })
        & $gpp.Source @flags @sources -mwindows -lcomctl32 -lshell32 -lgdi32 -o build/SieuThiGiaoDien.exe
    } else {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        if (!(Test-Path -LiteralPath $vswhere)) { throw 'Can g++ C++17 hoac Visual Studio C++ Build Tools.' }
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if (!$vs) { throw 'Khong tim thay bo bien dich C++.' }
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars64.bat'
        $flags = '/nologo /std:c++17 /EHsc /utf-8 /W4 /WX /O2 /MT /Fo:build/obj/ ' + (($includes | ForEach-Object { '/I' + $_ }) -join ' ')
        & $env:ComSpec /d /c ('call "' + $vcvars + '" >nul && cl ' + $flags + ' ' + ($sources -join ' ') + ' /Fe:build/SieuThiGiaoDien.exe /link /MANIFEST:EMBED /SUBSYSTEM:WINDOWS user32.lib gdi32.lib comctl32.lib shell32.lib')
    }
    if ($LASTEXITCODE -ne 0) { throw 'Bien dich that bai. Hay dong chuong trinh neu EXE dang chay.' }
    Write-Host 'Da tao build/SieuThiGiaoDien.exe'
} finally { Pop-Location }
