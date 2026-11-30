param([switch]$Test)
$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Force build | Out-Null
    $common = @('DungChung/TienIch.cpp','SanPham/SanPham.cpp','HoaDon/HoaDon.cpp','ThongKe/ThongKe.cpp','ChuongTrinh/LuuTru.cpp')
    $app = $common + @('ChuongTrinh/Demo.cpp','ChuongTrinh/main.cpp')
    $testFiles = $common + @('tests/TestMain.cpp','SanPham/TestSanPham.cpp','HoaDon/TestHoaDon.cpp','ThongKe/TestThongKe.cpp','ChuongTrinh/TestLuuTru.cpp')
    $includes = @('DungChung','SanPham','HoaDon','ThongKe','ChuongTrinh','tests')
    $gpp = Get-Command g++ -ErrorAction SilentlyContinue
    if ($gpp) {
        $flags = @('-std=c++17','-O2','-Wall','-Wextra','-Wpedantic') + ($includes | ForEach-Object { '-I' + $_ })
        & $gpp.Source @flags @app -o build/SieuThi.exe
        if ($LASTEXITCODE -ne 0) { throw 'Bien dich chuong trinh that bai' }
        if ($Test) {
            & $gpp.Source @flags @testFiles -o build/KiemThu.exe
            if ($LASTEXITCODE -ne 0) { throw 'Bien dich kiem thu that bai' }
        }
    } else {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        if (!(Test-Path -LiteralPath $vswhere)) { throw 'Can g++ C++17 hoac Visual Studio C++ Build Tools.' }
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if (!$vs) { throw 'Khong tim thay bo bien dich C++.' }
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars64.bat'
        $flags = '/nologo /std:c++17 /EHsc /utf-8 /W4 /O2 /Fo:build/ ' + (($includes | ForEach-Object { '/I' + $_ }) -join ' ')
        & $env:ComSpec /d /c ('call "' + $vcvars + '" >nul && cl ' + $flags + ' ' + ($app -join ' ') + ' /Fe:build/SieuThi.exe')
        if ($LASTEXITCODE -ne 0) { throw 'Bien dich chuong trinh that bai' }
        if ($Test) {
            & $env:ComSpec /d /c ('call "' + $vcvars + '" >nul && cl ' + $flags + ' ' + ($testFiles -join ' ') + ' /Fe:build/KiemThu.exe')
            if ($LASTEXITCODE -ne 0) { throw 'Bien dich kiem thu that bai' }
        }
    }
    if ($Test) {
        & ./build/KiemThu.exe
        if ($LASTEXITCODE -ne 0) { throw 'Co ca kiem thu that bai' }
    }
    Write-Host 'Da tao build/SieuThi.exe'
} finally { Pop-Location }
