# Compila o EduStream (gera build\Release\edustream-tx.exe e edustream-rx.exe).
# Só precisa rodar de novo quando o código mudar.
#
# Uso: .\scripts\compilar.ps1

$ErrorActionPreference = 'Stop'
$projeto = Split-Path $PSScriptRoot -Parent

# 1) carrega o ambiente do compilador do Visual Studio (cl.exe, cmake, SDK do Windows)
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'Nao achei um Visual Studio com C++ instalado.' }
& "$vs\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64 -SkipAutomaticLocation | Out-Null

# 2) onde está o OpenCV
if (-not $env:OpenCV_DIR) { $env:OpenCV_DIR = 'D:\opencv\build' }
# (terminal aberto antes de instalar o GStreamer não tem a variável; busca na do sistema)
if (-not $env:GSTREAMER_1_0_ROOT_MSVC_X86_64) {
    $env:GSTREAMER_1_0_ROOT_MSVC_X86_64 = [Environment]::GetEnvironmentVariable('GSTREAMER_1_0_ROOT_MSVC_X86_64', 'Machine')
}
if (-not $env:GSTREAMER_1_0_ROOT_MSVC_X86_64) { throw 'GStreamer nao instalado (falta GSTREAMER_1_0_ROOT_MSVC_X86_64).' }

# 3) configura e compila
cmake -S $projeto -B "$projeto\build"
cmake --build "$projeto\build" --config Release
if ($LASTEXITCODE -ne 0) { throw 'Erro de compilacao.' }

# 4) copia a DLL do OpenCV pro lado dos .exe (assim a pasta Release pode ir pra outro PC)
Copy-Item "$env:OpenCV_DIR\x64\vc16\bin\opencv_world*.dll" "$projeto\build\Release\" -Exclude '*d.dll' -Force

Write-Host "`nPronto: $projeto\build\Release" -ForegroundColor Green
