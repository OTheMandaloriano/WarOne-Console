@echo off
rem Remove o Console WarOne e devolve a pasta do jogo ao que era antes. Dois cliques neste arquivo bastam.
rem
rem   REMOVER.bat                          procura a pasta do jogo e pergunta antes de apagar
rem   REMOVER.bat -Simular                 mostra o que seria feito, sem apagar nada
rem   REMOVER.bat -GuardarPainel           guarda o seu painel.txt ao lado deste arquivo antes de apagar
rem   REMOVER.bat -Jogo "D:\Pasta"         remove da pasta indicada
setlocal
set "ROTEIRO=%~dp0instalador\Instalar-Console.ps1"
if not exist "%ROTEIRO%" (
    echo Extraia o pacote inteiro para uma pasta antes de remover.
    echo.
    pause
    exit /b 1
)
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%ROTEIRO%" -Remover %*
set "CODIGO=%ERRORLEVEL%"
echo.
pause
exit /b %CODIGO%
