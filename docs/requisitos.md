# EduStream — Requisitos

Sistema para o professor transmitir a aula ao vivo (vídeo da webcam + voz) e os alunos assistirem no computador deles.

## Atores
- **Professor**: inicia e encerra a aula, pode mutar o microfone.
- **Aluno**: conecta na aula e assiste.

## Requisitos funcionais

| ID | Descrição | Onde está |
|----|-----------|-----------|
| RF01 | O professor inicia e encerra a aula. | `edustream-tx` (abre = inicia, tecla `q` = encerra) |
| RF02 | O sistema captura vídeo da webcam e áudio do microfone. | `mfvideosrc` e `wasapisrc` no transmissor |
| RF03 | O vídeo e o áudio são codificados e enviados ao servidor. | `x264enc`, `opusenc`, `rtspclientsink` |
| RF04 | O aluno assiste à aula informando o IP do servidor. | `edustream-rx <ip>` |
| RF05 | Mais de um aluno pode assistir ao mesmo tempo. | MediaMTX replica o fluxo para cada aluno |
| RF06 | O professor pode mutar e desmutar o microfone. | tecla `m` (elemento `volume`) |
| RF07 | O aluno reconecta sozinho se a transmissão cair ou ainda não tiver começado. | laço de reconexão + 5 s sem frame no receptor |
| RF08 | Escolher o transporte da mídia (UDP ou TCP). | argumento `udp`/`tcp` (`protocols` do `rtspsrc`/`rtspclientsink`) |

## Requisitos não funcionais

| ID | Descrição | Como medir |
|----|-----------|------------|
| RNF01 | Latência ponta a ponta de no máximo 1 s em rede local. | cronômetro filmado (ver `testes.md`) |
| RNF02 | Pelo menos 25 fps em 640x480. | contador de FPS do receptor |
| RNF03 | Pelo menos 3 alunos ao mesmo tempo sem travar. | abrir vários receptores |
| RNF04 | Continuar reproduzindo com até 2% de perda de pacotes. | clumsy |
| RNF05 | Áudio e vídeo sem atraso perceptível entre eles. | teste da palma |

## Decisões e justificativas
- **H.264** para vídeo: suportado em praticamente tudo e o `x264enc` tem o modo `zerolatency`.
- **Opus** para áudio: feito para voz em tempo real, baixo atraso de codificação.
- **RTSP + RTP**: o RTSP controla a sessão (DESCRIBE, SETUP, PLAY, RECORD) e o RTP leva a mídia com número de sequência e timestamp, o que permite detectar perda e sincronizar áudio e vídeo (Kurose & Ross, cap. 9).
- **MediaMTX** como servidor: o professor envia um único fluxo e o servidor replica para os alunos; assim o upload do professor não cresce com o número de alunos.
- **Jitter buffer** (`latency` do `rtspsrc`): troca entre latência e tolerância à variação de atraso da rede.
- **UDP x TCP**: UDP tem menos atraso e uma perda só estraga um pedaço da imagem; TCP atravessa NAT/VPN com mais facilidade, mas retransmite o que perdeu e segura os pacotes seguintes (a imagem engasga). UDP é o padrão na rede local; TCP é a opção para redes diferentes.
- **Reconexão por falta de frames**: quando o servidor encerra a sessão, o `rtspsrc` às vezes tenta reconectar sozinho e fica parado sem avisar o programa. Por isso o receptor considera a conexão perdida após 5 s sem frame e recria o pipeline.
