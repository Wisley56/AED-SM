# Baixa o servidor MediaMTX (versão fixa) para a pasta servidor\.
# O .exe não fica no repositório porque é grande (~57 MB) e é de terceiros.
#
# Uso: .\scripts\baixar-mediamtx.ps1

$ErrorActionPreference = 'Stop'
$versao = 'v1.22.1'
$sha256 = '6E089BAB90E6BC95AC1493665935C27C6F0C317DF085785F14ED704C366B80A2'
$url = "https://github.com/bluenviron/mediamtx/releases/download/$versao/mediamtx_${versao}_windows_amd64.zip"

$servidor = Join-Path (Split-Path $PSScriptRoot -Parent) 'servidor'
$temp = Join-Path $env:TEMP "mediamtx_$versao"
New-Item -ItemType Directory -Force $temp | Out-Null
$zip = Join-Path $temp 'mediamtx.zip'

Write-Host "Baixando MediaMTX $versao..."
Invoke-WebRequest $url -OutFile $zip

# confere se o arquivo é exatamente o esperado
if ((Get-FileHash $zip -Algorithm SHA256).Hash -ne $sha256) { throw 'Hash do download nao confere, arquivo descartado.' }

Expand-Archive $zip $temp -Force
Copy-Item (Join-Path $temp 'mediamtx.exe') $servidor -Force   # o mediamtx.yml do projeto é mantido
Remove-Item $temp -Recurse -Force
Write-Host "Pronto: $servidor\mediamtx.exe" -ForegroundColor Green
