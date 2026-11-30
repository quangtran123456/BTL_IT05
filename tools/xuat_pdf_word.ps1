# Ket noi COM moi sau khi Word cap nhat truong va luu, tranh treo luc xuat PDF.
param([string]$Source, [string]$Target)
$ErrorActionPreference = 'Stop'
$taskWordExport = [Runtime.InteropServices.Marshal]::GetActiveObject('Word.Application')
if ($taskWordExport.ActiveDocument.FullName -ne $Source) { throw 'Sai tai lieu Word dang xuat' }
$taskWordExport.ActiveDocument.ExportAsFixedFormat([IO.Path]::GetFullPath($Target),17,$false)
