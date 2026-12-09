# EduStream — Testes dos requisitos

## Ambiente
- Notebook Intel Core i5-1235U (12 threads), 40 GB RAM, webcam integrada, Windows 11.
- GStreamer 1.28.9, OpenCV 4.14.0, MediaMTX 1.22.1.
- Servidor, professor e alunos na mesma máquina (`127.0.0.1`), transporte UDP salvo indicação.
- Data: 05/12/2026 (funcionais e reconexão) e 09/12/2026 (RNF).

## T1 — Requisitos funcionais

| Item | Resultado |
|---|---|
| RF01 iniciar/encerrar | OK. Tecla `q` encerra; servidor registra `torn down` (TEARDOWN) |
| RF02/RF03 captura e envio | OK. Servidor: "2 tracks (Opus, H264)" |
| RF04 aluno conecta pelo IP | OK |
| RF05 vários alunos | OK (até 5 testados) |
| RF06 mudo | OK. Nível do áudio no aluno: ~−50 dB → −700 dB (silêncio) ~1 s após `m`; volta no segundo `m` |
| RF07 reconexão | OK. Aluno aberto antes do professor: tenta a cada 3 s (404) e entra quando a aula começa. Professor cai: aluno detecta em 5 s e reconecta ~6 s após o professor voltar |
| RF08 UDP/TCP | OK. 2 alunos em TCP a ~29,7 fps |

## T2 — Latência (RNF01)
**Método:** o transmissor escreve no vídeo o tempo de transmissão com milissegundos (`timeoverlay`). As janelas do professor (prévia) e do aluno ficam lado a lado e uma captura de tela mostra os dois tempos; a diferença é o atraso até o aluno. 5 capturas por configuração. Precisão de 1 quadro (~33 ms); o atraso interno da câmera não entra.

| buffer (`latency`) | m1 | m2 | m3 | m4 | m5 | média (ms) |
|---|---|---|---|---|---|---|
| 0 ms | 66 | 67 | 100 | 100 | 100 | **87** |
| 200 ms (padrão) | 233 | 300 | 300 | 300 | 267 | **280** |
| 500 ms | 567 | 534 | 533 | 567 | 533 | **547** |

Imagem de exemplo: `artigo/figuras/latencia.png` (31,233 s × 31,000 s = 233 ms).

## T3/T4 — Taxa de quadros, CPU e vários alunos (RNF02, RNF03)
**Método:** os programas imprimem o FPS a cada 5 s; CPU = tempo de processador de cada processo em 20 s ÷ 12 threads (% da máquina toda).

| Cenário | CPU professor | CPU servidor | CPU alunos (soma) | FPS captura | FPS por aluno |
|---|---|---|---|---|---|
| 1 aluno, 640x480 | 5,9% | 0,8% | 3,2% | 29,8 | 30,1 |
| 1 aluno, 1280x720 | 12,6% | 0,9% | 9,4% | 30,1 | 30,0 |
| 1 aluno, 1280x720 (repetição) | 13,2% | 0,9% | 6,8% | 30,2 | 30,0 |
| 3 alunos, 640x480 | 6,3% | 1,5% | 15,0% | 30,3 | 29,9 / 30,0 / 30,2 |
| 5 alunos, 640x480 | 8,1% | 2,9% | 29,8% | 29,0 | leituras entre 25 e 58 (maioria ~30) |

Observações:
- Uma primeira execução em 1280x720 deu 23,5 fps no aluno; as duas seguintes, 30,0.
- Com 5 alunos houve entrega irregular (quadros atrasados chegando em rajada) porque tudo rodava no mesmo notebook; nenhum aluno travou.

## T5 — Perda de pacotes (RNF04)
**Método:** receptor de teste igual ao do aluno no `gst-launch`, com `identity drop-probability=<p>` nos pacotes RTP de vídeo antes do `rtph264depay`.

| Perda | FPS (fpsdisplaysink) | Imagem |
|---|---|---|
| 0% | 29,7 | normal |
| 1% | 30,1 | normal, borrões raros |
| 2% | 30,0 | pequenos rastros/borrões, mais visíveis nos dígitos do tempo; sem congelar |
| 5% | 29,9 | mais rastros nos dígitos; imagem contínua, sem congelar |

## T6 — Sincronia áudio/vídeo (RNF05)
Palmas em frente à câmera, observando a janela do aluno com som: **som e imagem juntos, sem atraso perceptível**.

## T7 — Redes diferentes pelo Tailscale (não realizado)
Fica como próximo passo. Roteiro em [tailscale.md](tailscale.md).

| Rede | Transporte | Conectou? | Latência média (ms) | FPS | Observação |
|---|---|---|---|---|---|
| Tailscale | UDP | | | | |
| Tailscale | TCP | | | | |
