# Instalação (para quem vai compilar)

Quem **só vai rodar** (por exemplo, ser aluno num teste) não precisa disso tudo: veja a seção "Só rodar" no final.

## 1. GStreamer (obrigatório para todos)

```powershell
winget install --id gstreamerproject.gstreamer -e
```

Instala a versão MSVC 64-bit em `C:\Program Files\gstreamer\1.0\msvc_x86_64` e cria a variável `GSTREAMER_1_0_ROOT_MSVC_X86_64`. **Feche e abra o terminal** depois.

Conferir:
```powershell
gst-inspect-1.0 x264enc
```
Se responder "No such element", reinstale escolhendo a instalação **Completa**, porque faltam plugins.

## 2. Compilador C++ (Build Tools do Visual Studio)

Se já tem Visual Studio com "Desenvolvimento para desktop com C++", pule este passo.

```powershell
winget install --id Microsoft.VisualStudio.BuildTools -e --override "--passive --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
```

Traz o compilador (MSVC), o CMake e o SDK do Windows. Precisa de uns **8–10 GB livres no C:**.

## 3. OpenCV 4.x

1. Baixar `opencv-4.14.0-windows.exe` em https://github.com/opencv/opencv/releases (seção *Assets*).
2. Executar e extrair para `D:\` (ou `C:\`); vai criar a pasta `opencv`.
3. Se extraiu em outro lugar que não `D:\opencv`, defina a variável (uma vez só):
   ```powershell
   [Environment]::SetEnvironmentVariable('OpenCV_DIR', 'C:\opencv\build', 'User')
   ```

## 4. Baixar o projeto e compilar

```powershell
git clone <url-do-repositorio>
```
```powershell
cd <pasta-do-repositorio>
```
```powershell
.\compilar.bat
```

O `compilar.bat` acha o Visual Studio sozinho e gera `build\Release\edustream-tx.exe` e `edustream-rx.exe`.

## 5. Servidor

O `mediamtx.exe` não fica no repositório; o `iniciar.bat` e o `servidor\start-server.bat` baixam automaticamente na primeira vez (versão fixa v1.22.1, com conferência de hash). Para baixar manualmente:

```powershell
.\scripts\baixar-mediamtx.ps1
```

## 6. Rodar
```powershell
.\iniciar.bat
```
Mais opções em [como-rodar.md](como-rodar.md).

## Só rodar (sem compilar)
1. Instalar o GStreamer (passo 1).
2. Pegar o `EduStream-windows.zip` que alguém do grupo gerou com `.\scripts\empacotar.ps1` (ou na aba *Releases* do GitHub), e extrair.
3. Dois cliques em `iniciar.bat` (ou os comandos de [como-rodar.md](como-rodar.md)).

## Problemas comuns
| Problema | Solução |
|---|---|
| `GStreamer nao instalado` | Fechar e abrir o terminal depois de instalar; se continuar, reinstalar o GStreamer. |
| `Nao achei um Visual Studio com C++` | Fazer o passo 2. |
| CMake: `Could not find OpenCV` | Conferir o caminho do passo 3 (`OpenCV_DIR` aponta para a pasta `build`). |
| Programa abre e fecha na hora | Falta DLL: rodar pelo `iniciar.bat`, que já ajusta o `PATH`. |
| PowerShell: "execução de scripts desabilitada" | Usar os `.bat`, que já liberam a execução só para eles. |
