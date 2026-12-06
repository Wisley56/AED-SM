# Como rodar o EduStream

## 1. As três partes

| Parte | Programa | Onde roda | O que faz |
|---|---|---|---|
| Servidor | `servidor\mediamtx.exe` | 1 computador (pode ser o do professor) | Recebe o fluxo do professor e repassa a cada aluno |
| Professor | `build\Release\edustream-tx.exe` | PC com webcam e microfone | Captura, comprime e envia ao servidor |
| Aluno | `build\Release\edustream-rx.exe` | Qualquer PC (vários ao mesmo tempo) | Recebe e mostra o vídeo e toca o áudio |

Professor e aluno **nunca falam direto entre si**: os dois só precisam alcançar o **IP do servidor** (porta 8554).

## 2. Compilar (uma vez só)

Dois cliques em `compilar.bat` (ou `.\scripts\compilar.ps1`).

- Gera `build\Release\edustream-tx.exe` e `edustream-rx.exe` e copia a DLL do OpenCV para a mesma pasta.
- Os `.exe` **ficam salvos**: não precisa compilar a cada execução, só quando mudar algum `.cpp`.
- Rodar o programa não gera `.exe`; quem gera é a compilação.

## 3. Jeito rápido: tudo no mesmo PC

Dois cliques em `iniciar.bat`. Abre 3 janelas de terminal (SERVIDOR, PROFESSOR, ALUNO 1) e as janelas de vídeo.

Para fechar: tecla `q` na janela de vídeo do professor e do aluno, e `Ctrl+C` (ou fechar) na janela do servidor.

## 4. Rodando cada parte separada

Abra um PowerShell na pasta do projeto (`D:\Projetos_Externos\AED-SM`). Se o PowerShell bloquear scripts, use o `iniciar.bat` com os mesmos parâmetros (ex.: `.\iniciar.bat -Parte servidor`).

### 4.1 Servidor
```powershell
.\scripts\iniciar.ps1 -Parte servidor
```
Na primeira vez o Windows pergunta sobre o firewall: **permita em redes privadas**. A janela deve mostrar `[RTSP] listener opened on :8554`.

Descobrir o IP do servidor (para os outros PCs):
```powershell
ipconfig
```
Use o "Endereço IPv4" do adaptador em uso (Wi-Fi ou Ethernet), ex.: `192.168.0.10`.

### 4.2 Professor
```powershell
.\scripts\iniciar.ps1 -Parte professor -Ip 192.168.0.10
```
Opções: `-Largura 1280 -Altura 720` (resolução) e `-Transporte tcp`.
Na janela de preview: `m` muta/desmuta, `q` encerra a aula.
Se o servidor estiver no mesmo PC, `-Ip 127.0.0.1` (é o padrão).

### 4.3 Aluno
```powershell
.\scripts\iniciar.ps1 -Parte aluno -Ip 192.168.0.10
```
Opções: `-Buffer 500` (jitter buffer em ms), `-Alunos 3` (abre 3 alunos, para o teste de vários alunos), `-Transporte tcp`.
O aluno pode ser aberto antes do professor: fica em "Conectando..." e entra sozinho quando a aula começar.

### 4.4 Sem script (direto pelo .exe)
```powershell
$env:Path = "C:\Program Files\gstreamer\1.0\msvc_x86_64\bin;$env:Path"
```
```powershell
.\build\Release\edustream-tx.exe 192.168.0.10 640 480 udp
```
```powershell
.\build\Release\edustream-rx.exe 192.168.0.10 200 udp
```
Ordem dos argumentos — professor: `ip largura altura transporte`; aluno: `ip buffer transporte`.

## 5. Computadores e redes diferentes

### Mesma rede (mesmo Wi-Fi/roteador) — o caso mais simples
1. PC A: servidor + professor (`iniciar.bat`, ou `-Parte servidor` e `-Parte professor`).
2. PC B: aluno com o IP do PC A (`-Parte aluno -Ip <IP do PC A>`).
3. Se não conectar: no PC A, a rede precisa estar como **Privada** no Windows e o firewall liberado para o `mediamtx.exe` (porta 8554 TCP e 8000–8001 UDP). Wi-Fi de faculdade/empresa às vezes bloqueia comunicação entre aparelhos ("isolamento de cliente"); nesse caso use o roteador do celular (hotspot) com os dois PCs conectados nele.

### Redes diferentes (ex.: um em casa, outro no 4G)
Não funciona direto, porque o roteador de cada casa (NAT) esconde os PCs. Duas saídas:

- **VPN de malha (recomendado): Tailscale, ZeroTier ou Radmin VPN.** Instala nos PCs, entra na mesma conta/rede e cada PC ganha um IP virtual (Tailscale: `100.x.x.x`). Depois é igual à mesma rede, usando esse IP. Use `-Transporte tcp` se a imagem não chegar. Passo a passo em [tailscale.md](tailscale.md).
- **Redirecionamento de portas no roteador** do PC do servidor (porta 8554 TCP para o IP local dele) e usar o IP público. Use `-Transporte tcp` no professor e nos alunos, porque UDP não atravessa o NAT de quem está recebendo. Depende de ter acesso ao roteador e de o provedor não usar CGNAT.

**UDP x TCP**: UDP tem menos atraso e é o certo na rede local. TCP passa por roteador/VPN mais fácil, mas quando um pacote se perde ele é retransmitido e segura os seguintes (a imagem "engasga" em vez de borrar). Isso é um bom ponto para comentar no artigo.

## 6. Rodar o aluno em outro PC (o que copiar)

O outro PC precisa de:
1. **GStreamer runtime** MSVC 64-bit (instalador do site do GStreamer, modo Complete), ou pelo terminal:
   ```powershell
   winget install --id gstreamerproject.gstreamer -e
   ```
2. **Visual C++ Redistributable** 2015–2022 x64 (normalmente já existe).
3. Os executáveis: quem compilou roda `.\scripts\empacotar.ps1` e manda o `dist\EduStream-windows.zip` (ou publica na aba *Releases* do GitHub). Quem recebe extrai e usa o `iniciar.bat` de dentro dele.

Não precisa de Visual Studio nem OpenCV instalados no PC do aluno.

## 7. Mensagens que podem aparecer

| Mensagem | Significado |
|---|---|
| `Failed to load module ... giolibproxy.dll` | Aviso do GStreamer sobre proxy; inofensivo. |
| Servidor: `no stream is available on path 'aula'` | Aluno tentou entrar antes do professor; ele tenta de novo a cada 3 s. |
| Aluno: `5 s sem receber video` | Professor caiu ou fechou; o aluno reconecta sozinho. |
| Aluno: `Not Found (404)` | Mesma coisa: ainda não tem aula no servidor. |
| Professor: `Falha ao iniciar a transmissao` | Servidor não está aberto ou o IP está errado. |
| Aluno preso em "Conectando..." em outro PC | Firewall, IP errado ou redes diferentes (ver seção 5). |
