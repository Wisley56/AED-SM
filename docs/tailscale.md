# Testar entre casas diferentes com Tailscale

O Tailscale cria uma rede privada entre os computadores do grupo: cada um ganha um IP `100.x.x.x` e o EduStream funciona como se todos estivessem no mesmo Wi-Fi. O plano gratuito permite até 3 usuários.

## Quem roda o servidor (uma pessoa)
1. Instalar e entrar na conta:
   ```powershell
   winget install --id Tailscale.Tailscale -e
   ```
   Abrir o Tailscale (ícone perto do relógio) e clicar em **Log in**.
2. Convidar o grupo: https://login.tailscale.com/admin/users → **Invite users**.
3. Ver o IP do servidor:
   ```powershell
   tailscale ip -4
   ```
4. Liberar o firewall (PowerShell **como administrador**, uma vez só):
   ```powershell
   New-NetFirewallRule -DisplayName "EduStream RTSP" -Direction Inbound -Protocol TCP -LocalPort 8554 -Action Allow
   ```
   ```powershell
   New-NetFirewallRule -DisplayName "EduStream RTP" -Direction Inbound -Protocol UDP -LocalPort 8000-8001 -Action Allow
   ```
5. Abrir servidor e professor:
   ```powershell
   .\iniciar.bat -Parte servidor
   ```
   ```powershell
   .\iniciar.bat -Parte professor
   ```

## Quem é aluno
1. Instalar o Tailscale (comando acima), aceitar o convite e fazer login.
2. Testar se enxerga o servidor (troque pelo IP do passo 3):
   ```powershell
   tailscale ping 100.x.x.x
   ```
   ```powershell
   Test-NetConnection 100.x.x.x -Port 8554
   ```
   O primeiro tem que responder `pong`; o segundo `TcpTestSucceeded : True` (com o servidor aberto).
3. Abrir o aluno:
   ```powershell
   .\iniciar.bat -Parte aluno -Ip 100.x.x.x
   ```
   Se ficar em "Conectando..." ou sem imagem, usar TCP:
   ```powershell
   .\iniciar.bat -Parte aluno -Ip 100.x.x.x -Transporte tcp
   ```

## Observações
- O `winget` diferencia maiúsculas no `--id`: é `Tailscale.Tailscale`.
- PCs de empresa podem ter antivírus/firewall próprio (ex.: ESET) bloqueando conexões de entrada mesmo com a regra do Windows. Nesse caso, quem roda o servidor deve ser outro PC.
- Para o artigo: anotar como cada um estava conectado (cabo, Wi-Fi, 4G) e comparar a latência pelo Tailscale com a da rede local, em UDP e TCP.
