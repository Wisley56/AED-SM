# Abre as partes do EduStream, cada uma na sua própria janela.
#
# Exemplos:
#   .\scripts\iniciar.ps1                                   -> servidor + professor + aluno neste PC
#   .\scripts\iniciar.ps1 -Parte servidor                   -> só o servidor
#   .\scripts\iniciar.ps1 -Parte professor -Ip 192.168.0.10 -> professor mandando pro servidor desse IP
#   .\scripts\iniciar.ps1 -Parte aluno -Ip 192.168.0.10 -Buffer 500
#   .\scripts\iniciar.ps1 -Parte aluno -Alunos 3            -> 3 alunos (teste de vários alunos)
#   .\scripts\iniciar.ps1 -Transporte tcp ...               -> redes diferentes / VPN

param(
    [ValidateSet('tudo', 'servidor', 'professor', 'aluno')]
    [string]$Parte = 'tudo',
    [string]$Ip = '127.0.0.1',      # IP do computador onde roda o servidor
    [int]$Buffer = 200,             # jitter buffer do aluno, em ms
    [int]$Largura = 640,
    [int]$Altura = 480,
    [ValidateSet('udp', 'tcp')]
    [string]$Transporte = 'udp',
    [int]$Alunos = 1                # quantas janelas de aluno abrir
)

$projeto = Split-Path $PSScriptRoot -Parent
$bin = "$projeto\build\Release"
$servidor = "$projeto\servidor"

# compila se ainda não tiver os .exe (só quando vai abrir professor ou aluno)
if ($Parte -ne 'servidor' -and -not (Test-Path "$bin\edustream-rx.exe")) {
    Write-Host 'Executaveis nao encontrados, compilando...'
    & "$PSScriptRoot\compilar.ps1"
}

# PATH com as DLLs do GStreamer e do OpenCV, passado pra cada janela
$gstRaiz = $env:GSTREAMER_1_0_ROOT_MSVC_X86_64
if (-not $gstRaiz) { $gstRaiz = [Environment]::GetEnvironmentVariable('GSTREAMER_1_0_ROOT_MSVC_X86_64', 'Machine') }
if (-not $gstRaiz) { throw 'GStreamer nao instalado neste PC (instale o runtime MSVC 64-bit).' }
$gst = $gstRaiz.TrimEnd('\') + '\bin'
$opencv = if ($env:OpenCV_DIR) { "$env:OpenCV_DIR\x64\vc16\bin" } else { 'D:\opencv\build\x64\vc16\bin' }
$path = "$gst;$opencv;$bin"

function Abrir-Janela([string]$titulo, [string]$pasta, [string]$comando) {
    $script = "`$Host.UI.RawUI.WindowTitle = '$titulo'; `$env:Path = '$path;' + `$env:Path; Set-Location '$pasta'; $comando"
    Start-Process powershell -ArgumentList '-NoExit', '-NoProfile', '-Command', $script | Out-Null
    Write-Host "Aberto: $titulo"
}

if ($Parte -in 'tudo', 'servidor') {
    if (-not (Test-Path "$servidor\mediamtx.exe")) { & "$PSScriptRoot\baixar-mediamtx.ps1" }
    Abrir-Janela 'EduStream - SERVIDOR' $servidor '.\mediamtx.exe mediamtx.yml'
    if ($Parte -eq 'tudo') { Start-Sleep 2 }
}

if ($Parte -in 'tudo', 'professor') {
    Abrir-Janela 'EduStream - PROFESSOR' $bin ".\edustream-tx.exe $Ip $Largura $Altura $Transporte"
    if ($Parte -eq 'tudo') { Start-Sleep 3 }
}

if ($Parte -in 'tudo', 'aluno') {
    for ($i = 1; $i -le $Alunos; $i++) {
        Abrir-Janela "EduStream - ALUNO $i" $bin ".\edustream-rx.exe $Ip $Buffer $Transporte"
    }
}
