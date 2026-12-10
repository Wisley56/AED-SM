# EduStream

Protótipo de transmissão de aula ao vivo (áudio + vídeo) para a AED de Sistemas Multimídia (PUC Goiás).

## Vídeo da apresentação

[![Assistir à apresentação do EduStream](video/miniatura.png)](video/apresentacao.mp4)

Clique na imagem para abrir o vídeo ([`video/apresentacao.mp4`](video/apresentacao.mp4), 9 min).

```
Professor (webcam + mic) --RTSP/RTP--> MediaMTX --RTSP/RTP--> Aluno(s)
     edustream-tx                       servidor              edustream-rx
```

- Vídeo H.264 (`x264enc`, modo `zerolatency`, 1 quadro-chave por segundo) e áudio Opus 64 kbit/s.
- Servidor MediaMTX repassa o fluxo do professor para quantos alunos conectarem.
- Transporte UDP (rede local) ou TCP (redes diferentes / VPN).
- O aluno reconecta sozinho se o professor cair ou ainda não tiver começado.

## Começo rápido
1. Instalar dependências: [docs/instalacao.md](docs/instalacao.md)
2. `compilar.bat`
3. `iniciar.bat` (servidor + professor + aluno neste PC)

Rodar cada parte separada, em vários PCs ou redes: [docs/como-rodar.md](docs/como-rodar.md) e [docs/tailscale.md](docs/tailscale.md).

## Estrutura
| Pasta / arquivo | Conteúdo |
|---|---|
| `src/transmissor/main.cpp` | Captura, codifica e publica no servidor; preview com FPS, mudo (`m`) e sair (`q`) |
| `src/receptor/main.cpp` | Recebe, decodifica, mostra vídeo com FPS e reconecta se cair |
| `src/comum/` | Mensagens do GStreamer (`Barramento`), `ContadorFps`, frame GStreamer → OpenCV (`FrameOpenCV`) |
| `servidor/` | Configuração do MediaMTX (o `.exe` é baixado pelos scripts) |
| `scripts/` | `compilar`, `iniciar`, `baixar-mediamtx`, `empacotar`, `simular-perda` |
| `docs/` | Requisitos, UML (PlantUML), testes e guias |
| `artigo/` | Artigo no modelo SBC |
| `video/` | Vídeo da apresentação e miniatura do README |

## Documentos
- [Requisitos](docs/requisitos.md)
- [Diagramas UML](docs/uml/) — abrir no https://www.plantuml.com/plantuml ou na extensão PlantUML do VS Code
- [Roteiro de testes e resultados](docs/testes.md)

## Tecnologias
C++17, GStreamer 1.28, OpenCV 4.14, MediaMTX 1.22, CMake, MSVC (Windows).
