# EduStream — Testes dos requisitos

Preencher as tabelas com os valores medidos. Anotar também a configuração usada:

- PC do professor: ______ (CPU, RAM, webcam)
- PC do aluno: ______
- Rede: ______ (Wi-Fi / cabo, mesma máquina ou LAN)
- Versões: GStreamer ______, OpenCV ______, MediaMTX ______

## Testes preliminares já feitos (05/12/2026, mesmo PC)
Rodados durante o desenvolvimento, servidor + professor + aluno no mesmo notebook (webcam integrada, Windows 11). Servem de referência; os testes oficiais abaixo devem ser repetidos pelo grupo.

| O que | Resultado |
|---|---|
| Servidor recebe as 2 trilhas | OK: log do MediaMTX "2 tracks (Opus, H264)" |
| Vídeo no aluno, 640x480, UDP | ~30 fps (29,4–30,1), 0 frames descartados |
| Áudio no aluno | OK (confirmado de ouvido) |
| 2 alunos ao mesmo tempo, TCP | OK, ~29,7 fps no aluno |
| Aluno aberto antes do professor | Fica tentando a cada 3 s (servidor responde 404) e entra quando a aula começa |
| Professor cai e volta | Aluno detectou (5 s sem frame), reconectou ~6 s depois que o professor voltou |

## T1 — Funcionamento básico (RF01–RF08)
1. `iniciar.bat` (abre servidor, professor e aluno)
2. Conferir vídeo e áudio; apertar `m` no professor e ver se o áudio some; apertar `q` e ver o aluno mostrar "Sem transmissao"; abrir o professor de novo (`.\iniciar.bat -Parte professor`) e ver o aluno voltar sozinho.
3. Repetir com servidor + professor num PC e aluno em outro PC (`.\iniciar.bat -Parte aluno -Ip <IP do servidor>`).
4. Repetir o passo 3 com `-Transporte tcp`.

| Item | OK? | Observação |
|------|-----|------------|
| Vídeo chega | | |
| Áudio chega | | |
| Mute funciona | | |
| Reconexão funciona | | |
| Funciona em 2 PCs | | |
| Funciona em TCP | | |

## T2 — Latência (RNF01)
Método: abrir um cronômetro com milissegundos na tela (ex.: site de cronômetro online), apontar a webcam para ele e deixar a janela do aluno do lado. Tirar print da tela: a diferença entre o cronômetro "real" e o que aparece na janela do aluno é a latência ponta a ponta. Fazer 5 prints para cada configuração e tirar a média.

| buffer (`latency`) | m1 | m2 | m3 | m4 | m5 | média (ms) |
|---|---|---|---|---|---|---|
| 0 ms | | | | | | |
| 200 ms | | | | | | |
| 500 ms | | | | | | |

Obs.: a latência inclui captura da webcam, codificação, rede, jitter buffer, decodificação e a tela.

## T3 — FPS (RNF02)
Rodar 1 minuto e anotar o FPS mostrado no receptor.

| Resolução | FPS no professor | FPS no aluno |
|---|---|---|
| 640x480 (`edustream-tx IP 640 480`) | | |
| 1280x720 (`edustream-tx IP 1280 720`) | | |

## T4 — Vários alunos (RNF03)
Abrir N receptores (`.\iniciar.bat -Parte aluno -Ip <IP> -Alunos N`, ou em PCs diferentes). Anotar CPU pelo Gerenciador de Tarefas.

| Alunos | CPU tx | CPU MediaMTX | FPS do último aluno | Travou? |
|---|---|---|---|---|
| 1 | | | | |
| 3 | | | | |
| 5 | | | | |

## T5 — Perda de pacotes (RNF04)
Usar o clumsy (github.com/jagt/clumsy) no PC do aluno com o filtro `udp` e a opção *Drop*. Como o RTSP pode cair para TCP, conferir no log do MediaMTX que a sessão está em UDP.

| Perda | O que aconteceu (artefatos, congelou, áudio picotou) |
|---|---|
| 1% | |
| 2% | |
| 5% | |

Explicação esperada: um pacote perdido estraga o pedaço do frame até o próximo I-frame (a cada 1 s por causa do `key-int-max=30`), por isso aparecem "borrões" que somem sozinhos.

## T6 — Sincronia áudio/vídeo (RNF05)
Bater palma na frente da câmera e observar no aluno se o som chega junto com a imagem. Repetir 3 vezes. Se possível, filmar a tela com o celular em câmera lenta.

| Tentativa | Percebeu atraso? |
|---|---|
| 1 | |
| 2 | |
| 3 | |

## T7 — Redes diferentes pelo Tailscale (RF08)
Servidor + professor em uma casa, aluno em outra, ligados pelo Tailscale ([tailscale.md](tailscale.md)). Medir a latência do mesmo jeito do T2 (buffer 200 ms) e comparar com a rede local.

| Rede | Transporte | Conectou? | Latência média (ms) | FPS | Observação (engasgos, borrões) |
|---|---|---|---|---|---|
| Mesma rede local | UDP | | | | |
| Mesma rede local | TCP | | | | |
| Tailscale | UDP | | | | |
| Tailscale | TCP | | | | |

Anotar como cada PC estava conectado (cabo, Wi-Fi, 4G) e se o Tailscale indicou conexão direta ou via *relay* (`tailscale status` mostra `direct` ou `relay`).
