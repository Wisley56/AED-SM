@echo off
REM Atalho pra dar dois cliques: abre servidor + professor + aluno neste PC.
REM Aceita os mesmos parametros do scripts\iniciar.ps1, ex.:
REM   iniciar.bat -Parte aluno -Ip 192.168.0.10
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0scripts\iniciar.ps1" %*
