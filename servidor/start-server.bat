@echo off
REM Sobe o servidor MediaMTX com a config do EduStream.
REM Se o mediamtx.exe nao estiver aqui, baixa automaticamente.
cd /d %~dp0
if not exist mediamtx.exe (
    powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0..\scripts\baixar-mediamtx.ps1"
    if not exist mediamtx.exe ( pause & exit /b 1 )
)
mediamtx.exe mediamtx.yml
