param([switch]$Test)
$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Force build | Out-Null
    $common = @('DungChung/TienIch.cpp','SanPham/SanPham.cpp','HoaDon/HoaDon.cpp','ThongKe/ThongKe.cpp','ChuongTrinh/LuuTru.cpp')
    $app = $common + @('ChuongTrinh/Demo.cpp','ChuongTrinh/main.cpp')
    $gui = $common + @('GiaoDien/GiaoDien.cpp','SanPham/GiaoDienSanPham.cpp','HoaDon/GiaoDienHoaDon.cpp','ThongKe/GiaoDienThongKe.cpp')
    $testFiles = $common + @('tests/TestMain.cpp','SanPham/TestSanPham.cpp','HoaDon/TestHoaDon.cpp','ThongKe/TestThongKe.cpp','ChuongTrinh/TestLuuTru.cpp')
    $includes = @('DungChung','SanPham','HoaDon','ThongKe','ChuongTrinh','tests','GiaoDien')
    $gpp = Get-Command g++ -ErrorAction SilentlyContinue
    if ($gpp) {
        $flags = @('-std=c++17','-O2','-Wall','-Wextra','-Wpedantic') + ($includes | ForEach-Object { '-I' + $_ })
        & $gpp.Source @flags @app -o build/SieuThi.exe
        if ($LASTEXITCODE -ne 0) { throw 'Bien dich chuong trinh that bai' }
        & $gpp.Source @flags @gui -mwindows -lcomctl32 -lshell32 -lgdi32 -o build/SieuThiGiaoDien.exe
        if ($LASTEXITCODE -ne 0) { throw 'Bien dich giao dien that bai' }
        if ($Test) {
            & $gpp.Source @flags @testFiles -o build/KiemThu.exe
            if ($LASTEXITCODE -ne 0) { throw 'Bien dich kiem thu that bai' }
            & $gpp.Source @flags -DKIEM_THU_GIAO_DIEN @gui tests/TestGiaoDien.cpp -mwindows -lcomctl32 -lshell32 -lgdi32 -o build/KiemThuGiaoDien.exe
            if ($LASTEXITCODE -ne 0) { throw 'Bien dich kiem thu giao dien that bai' }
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
        & $env:ComSpec /d /c ('call "' + $vcvars + '" >nul && cl ' + $flags + ' ' + ($gui -join ' ') + ' /Fe:build/SieuThiGiaoDien.exe /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib comctl32.lib shell32.lib')
        if ($LASTEXITCODE -ne 0) { throw 'Bien dich giao dien that bai' }
        if ($Test) {
            & $env:ComSpec /d /c ('call "' + $vcvars + '" >nul && cl ' + $flags + ' ' + ($testFiles -join ' ') + ' /Fe:build/KiemThu.exe')
            if ($LASTEXITCODE -ne 0) { throw 'Bien dich kiem thu that bai' }
            & $env:ComSpec /d /c ('call "' + $vcvars + '" >nul && cl ' + $flags + ' /DKIEM_THU_GIAO_DIEN ' + ($gui -join ' ') + ' tests/TestGiaoDien.cpp /Fe:build/KiemThuGiaoDien.exe /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib comctl32.lib shell32.lib')
            if ($LASTEXITCODE -ne 0) { throw 'Bien dich kiem thu giao dien that bai' }
        }
    }
    if ($Test) {
        & ./build/KiemThu.exe
        if ($LASTEXITCODE -ne 0) { throw 'Co ca kiem thu that bai' }
        $guiTest = Start-Process -FilePath (Join-Path $PSScriptRoot 'build/KiemThuGiaoDien.exe') -WindowStyle Hidden -Wait -PassThru
        if ($guiTest.ExitCode -ne 0) { throw 'Kiem thu giao dien that bai, xem docs/KetQuaGiaoDien.tsv' }
        Write-Host 'Kiem thu giao dien: 15 PASS'
    }
    Write-Host 'Da tao build/SieuThiGiaoDien.exe (cua so) va build/SieuThi.exe (console)'
} finally { Pop-Location }
