# Gera dist\EduStream-windows.zip com os executáveis já compilados,
# pra quem só quer rodar (não precisa de Visual Studio nem OpenCV).
# Quem recebe só instala o GStreamer e roda o iniciar.bat.
#
# Uso: .\scripts\empacotar.ps1   (rode o compilar antes)

$ErrorActionPreference = 'Stop'
$projeto = Split-Path $PSScriptRoot -Parent
$release = "$projeto\build\Release"
if (-not (Test-Path "$release\edustream-rx.exe")) { throw 'Compile antes (compilar.bat).' }

$pasta = "$projeto\dist\EduStream"
Remove-Item "$projeto\dist" -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force "$pasta\build\Release", "$pasta\scripts", "$pasta\servidor", "$pasta\docs" | Out-Null

# mesma estrutura de pastas do projeto, assim o iniciar.ps1 funciona igual
Copy-Item "$release\*.exe", "$release\opencv_world*.dll" "$pasta\build\Release\"
Copy-Item "$PSScriptRoot\iniciar.ps1", "$PSScriptRoot\baixar-mediamtx.ps1" "$pasta\scripts\"
Copy-Item "$projeto\servidor\mediamtx.yml", "$projeto\servidor\start-server.bat" "$pasta\servidor\"
Copy-Item "$projeto\iniciar.bat" $pasta
Copy-Item "$projeto\docs\como-rodar.md", "$projeto\docs\tailscale.md" "$pasta\docs\"

Compress-Archive $pasta "$projeto\dist\EduStream-windows.zip" -Force
Write-Host "Pronto: $projeto\dist\EduStream-windows.zip" -ForegroundColor Green
