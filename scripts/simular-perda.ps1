# Abre um aluno "de teste" que joga fora de propósito uma porcentagem dos pacotes
# de vídeo, para ver o que acontece com a imagem quando a rede perde pacotes.
# Precisa do servidor e do professor já rodando.
#
# Uso:  .\scripts\simular-perda.ps1 -Perda 5
#       .\scripts\simular-perda.ps1 -Perda 2 -Ip 100.104.249.101
param(
    [int]$Perda = 5,            # % de pacotes de vídeo descartados
    [string]$Ip = '127.0.0.1',
    [int]$Buffer = 200
)

$raiz = $env:GSTREAMER_1_0_ROOT_MSVC_X86_64
if (-not $raiz) { $raiz = [Environment]::GetEnvironmentVariable('GSTREAMER_1_0_ROOT_MSVC_X86_64', 'Machine') }
$gst = Join-Path $raiz 'bin\gst-launch-1.0.exe'

$prob = ($Perda / 100).ToString([Globalization.CultureInfo]::InvariantCulture)
Write-Host "Aluno de teste com $Perda% de perda nos pacotes de video (feche a janela ou Ctrl+C para sair)"

# Mesmo caminho do edustream-rx, mas com um "identity" antes do depayloader que
# descarta pacotes RTP ao acaso. O fpsdisplaysink mostra o FPS no canto da imagem.
& $gst rtspsrc location=rtsp://${Ip}:8554/aula latency=$Buffer protocols=udp name=src `
    src. ! application/x-rtp,media=video ! queue ! identity drop-probability=$prob ! `
    rtph264depay ! avdec_h264 ! videoconvert ! fpsdisplaysink sync=true `
    src. ! application/x-rtp,media=audio ! queue ! rtpopusdepay ! opusdec ! audioconvert ! autoaudiosink
