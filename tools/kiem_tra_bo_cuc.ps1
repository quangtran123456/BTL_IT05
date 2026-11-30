# Xuat bang Microsoft Word roi dung Poppler tao anh tung trang de kiem tra.
param([string]$Poppler = 'pdftoppm')
$ErrorActionPreference = 'Stop'
$taskRoot = Split-Path -Parent $PSScriptRoot
$wordTask = New-Object -ComObject Word.Application
$wordTask.Visible = $false
$wordTask.DisplayAlerts = 0
try {
    foreach ($taskFile in Get-ChildItem -LiteralPath (Join-Path $taskRoot 'output/documents') -Filter *.docx) {
        $taskOutput = [IO.Path]::GetFullPath((Join-Path $taskRoot ('tmp/docx-render/' + $taskFile.BaseName)))
        New-Item -ItemType Directory -Force -Path $taskOutput | Out-Null
        $taskDoc = $wordTask.Documents.Open($taskFile.FullName,$false,$false)
        try {
            Write-Host ('Dang kiem tra ' + $taskFile.Name)
            $taskDoc.Fields.Update() | Out-Null
            $taskDoc.Repaginate()
            foreach ($taskToc in $taskDoc.TablesOfContents) { $taskToc.Update() }
            $taskDoc.Repaginate()
            $taskDoc.Save()
            $taskTempPdf = Join-Path $taskOutput ('render-' + [guid]::NewGuid().ToString('N') + '.pdf')
            & powershell -NoProfile -File (Join-Path $PSScriptRoot 'xuat_pdf_word.ps1') -Source $taskFile.FullName -Target $taskTempPdf
            if ($LASTEXITCODE -ne 0) { throw 'Xuat Word sang PDF that bai' }
            Write-Host ($taskFile.Name + ': ' + $taskDoc.ComputeStatistics(2) + ' trang')
        } finally { $taskDoc.Close(0) }
        Copy-Item -LiteralPath $taskTempPdf -Destination (Join-Path $taskOutput 'document.pdf') -Force
        Remove-Item -LiteralPath $taskTempPdf
        & $Poppler -r 100 -png (Join-Path $taskOutput 'document.pdf') (Join-Path $taskOutput 'page')
        if ($LASTEXITCODE -ne 0) { throw 'Render PDF that bai' }
    }
} finally { $wordTask.Quit() }
