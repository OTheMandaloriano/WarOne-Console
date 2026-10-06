@echo off
rem Instala o Console WarOne na pasta do jogo. Dois cliques neste arquivo bastam.
rem
rem   INSTALAR.bat                         procura a pasta do jogo e pergunta antes de gravar
rem   INSTALAR.bat -Simular                mostra o que seria feito, sem gravar nada
rem   INSTALAR.bat -Jogo "D:\Pasta"        instala na pasta indicada
rem
rem Para desfazer: REMOVER.bat
setlocal
set "ROTEIRO=%~dp0instalador\Instalar-Console.ps1"
if not exist "%ROTEIRO%" (
    echo Extraia o pacote inteiro para uma pasta antes de instalar.
    echo.
    pause
    exit /b 1
)
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%ROTEIRO%" %*
set "CODIGO=%ERRORLEVEL%"
echo.
pause
exit /b %CODIGO%
