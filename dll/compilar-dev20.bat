@echo off
rem Compila o alvo x64 para Warface DEV20. O alvo legado x86 permanece em compilar.bat.
setlocal
cd /d "%~dp0"

set "WORKSPACE=%~1"
if not defined WORKSPACE if exist "%~dp0..\..\GameClient\Bin64\Game.exe" for %%I in ("%~dp0..\..") do set "WORKSPACE=%%~fI"
if not defined WORKSPACE if exist "%~dp0..\GameClient\Bin64\Game.exe" for %%I in ("%~dp0..") do set "WORKSPACE=%%~fI"
if not defined WORKSPACE (
    echo USO: compilar-dev20.bat "pasta do workspace com GameClient e XmppServer"
    exit /b 2
)
for %%I in ("%WORKSPACE%") do set "WORKSPACE=%%~fI"
if not exist "%WORKSPACE%\GameClient\Bin64\Game.exe" (
    echo FALTA GameClient\Bin64\Game.exe em "%WORKSPACE%".
    exit /b 2
)

set "VCVARS="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
    for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
        if exist "%%I\VC\Auxiliary\Build\vcvarsall.bat" set "VCVARS=%%I\VC\Auxiliary\Build\vcvarsall.bat"
    )
)
if not defined VCVARS (
    for %%V in (18 2022 2019) do for %%E in (Community Professional Enterprise BuildTools) do (
        if not defined VCVARS if exist "%ProgramFiles%\Microsoft Visual Studio\%%V\%%E\VC\Auxiliary\Build\vcvarsall.bat" set "VCVARS=%ProgramFiles%\Microsoft Visual Studio\%%V\%%E\VC\Auxiliary\Build\vcvarsall.bat"
        if not defined VCVARS if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\%%V\%%E\VC\Auxiliary\Build\vcvarsall.bat" set "VCVARS=%ProgramFiles(x86)%\Microsoft Visual Studio\%%V\%%E\VC\Auxiliary\Build\vcvarsall.bat"
    )
)
if not defined VCVARS (
    echo FALTA o Visual Studio com ferramentas C++ x64 e MASM.
    exit /b 1
)
call "%VCVARS%" x64 >nul 2>nul
if errorlevel 1 (
    echo FALHOU ao abrir o ambiente x64 do Visual Studio.
    exit /b 1
)

if not exist saida\DEV20-x64\obj mkdir saida\DEV20-x64\obj
if not exist saida\DEV20-x64 mkdir saida\DEV20-x64

set "IMGUI=terceiros\imgui"
set "OBJ=saida\DEV20-x64\obj"
set "OUT=saida\DEV20-x64"
set "OPCOES=/nologo /O2 /MT /EHsc /std:c++20 /utf-8 /W3 /DNDEBUG /DWARONE_DEV20 /DIMGUI_IMPL_WIN32_DISABLE_GAMEPAD /D_CRT_SECURE_NO_WARNINGS /I%IMGUI% /Isrc /Iterceiros\iconfontcppheaders"

rc /nologo /Isrc /fo%OBJ%\versao_dev20.res src\versao_dev20.rc
if errorlevel 1 (
    echo FALHOU ao compilar os recursos DEV20.
    exit /b 1
)
ml64 /nologo /c /Fo%OBJ%\proxy64_thunks.obj src\proxy64_thunks.asm
if errorlevel 1 (
    echo FALHOU ao compilar os thunks MASM x64.
    exit /b 1
)

cl %OPCOES% /LD /Fo%OBJ%\ /Fe%OUT%\d3d9.dll ^
    src\proxy_dev20.cpp src\registro.cpp src\entrada.cpp src\motor_dev20.cpp src\dados.cpp src\painel.cpp src\interface.cpp src\roteiro.cpp src\vigia.cpp src\idiomas.cpp src\imagens.cpp src\logs_dev20.cpp ^
    %IMGUI%\imgui.cpp %IMGUI%\imgui_draw.cpp %IMGUI%\imgui_tables.cpp %IMGUI%\imgui_widgets.cpp ^
    %IMGUI%\imgui_impl_dx9.cpp %IMGUI%\imgui_impl_win32.cpp %OBJ%\proxy64_thunks.obj %OBJ%\versao_dev20.res ^
    /link /DEF:src\d3d9.def /MACHINE:X64 /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF user32.lib gdi32.lib bcrypt.lib version.lib dxguid.lib
if errorlevel 1 (
    echo FALHOU ao compilar a DLL DEV20 x64.
    exit /b 1
)

set "PACOTE=%OUT%\ConsoleWarOne"
if not exist "%PACOTE%" mkdir "%PACOTE%"
python ..\ferramentas\gerar_dados_dev20.py --workspace "%WORKSPACE%" --output "%PACOTE%\dados.txt"
set "CODIGO_DADOS=%ERRORLEVEL%"
if "%CODIGO_DADOS%"=="1" (
    echo FALHOU ao gerar os dados atuais do DEV20.
    exit /b 1
)
if "%CODIGO_DADOS%"=="2" echo AVISO: dados gerados sem localizacao completa; os nomes internos continuam disponiveis.
python ..\ferramentas\gerar_imagens.py "%WORKSPACE%\GameClient\Game\GameData.pak" --saida "%PACOTE%\imagens.bin" --dados "%PACOTE%\dados.txt"
if errorlevel 1 (
    echo FALHOU ao gerar as pre-visualizacoes. Instale as dependencias de ferramentas\requirements-dev20.txt.
    exit /b 1
)
copy /y dados\painel-dev20.txt "%PACOTE%\painel.txt" >nul
if errorlevel 1 (
    echo FALHOU ao copiar o painel DEV20.
    exit /b 1
)
copy /y dados\config.txt "%PACOTE%\config.txt" >nul
if errorlevel 1 (
    echo FALHOU ao copiar a configuracao do console.
    exit /b 1
)
set "PONTE=%OUT%\Servidor\AdminPonte"
if not exist "%PONTE%" mkdir "%PONTE%"
copy /y ..\servidor\jogo\Scripts\admin_ponte.lua "%PONTE%\admin_ponte.lua" >nul
if errorlevel 1 (
    echo FALHOU ao empacotar a ponte Lua do dedicado.
    exit /b 1
)
copy /y ..\servidor\jogo\Scripts\WarOneTweaks.lua "%PONTE%\WarOneTweaks.lua" >nul
if errorlevel 1 (
    echo FALHOU ao empacotar o wrapper DEV20 do script de inicializacao.
    exit /b 1
)
copy /y ..\servidor\emulador\scripts\admin_ponte.js "%PONTE%\admin_ponte.js" >nul
if errorlevel 1 (
    echo FALHOU ao empacotar a ponte do Masterserver.
    exit /b 1
)
echo COMPILADO: saida\DEV20-x64\d3d9.dll
echo PACOTE: saida\DEV20-x64\ConsoleWarOne
echo PONTE DO SERVIDOR: saida\DEV20-x64\Servidor\AdminPonte
exit /b 0
