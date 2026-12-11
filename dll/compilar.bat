@echo off
rem Compila o Console WarOne (d3d9.dll de 32 bits) com o Visual Studio instalado.
rem Precisa da carga de trabalho de C++ para desktop, com as ferramentas de 32 bits (x86).
rem
rem   compilar.bat          gera saida\d3d9.dll
rem   compilar.bat teste    gera junto saida\hospedeiro.exe, o programa de teste
rem
rem Este arquivo fica em ASCII: o cmd estraga letra com acento.
setlocal
cd /d "%~dp0"

rem Acha o Visual Studio pelo vswhere; sem ele, tenta as pastas conhecidas.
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
    echo FALTA o Visual Studio com as ferramentas de C++.
    exit /b 1
)
call "%VCVARS%" x86 >nul 2>nul
if errorlevel 1 (
    echo FALHOU ao abrir o ambiente do compilador de 32 bits.
    exit /b 1
)

if not exist saida\obj mkdir saida\obj

set "IMGUI=terceiros\imgui"
set "OPCOES=/nologo /O2 /MT /EHsc /utf-8 /W3 /DNDEBUG /DIMGUI_IMPL_WIN32_DISABLE_GAMEPAD /D_CRT_SECURE_NO_WARNINGS /I%IMGUI% /Isrc /Iterceiros\iconfontcppheaders"

rem Propriedades do arquivo d3d9.dll (nome do produto e o texto de src\versao.h).
rc /nologo /Isrc /fosaida\obj\versao.res src\versao.rc
if errorlevel 1 (
    echo FALHOU ao compilar as propriedades do arquivo.
    exit /b 1
)

cl %OPCOES% /LD /Fosaida\obj\ /Fesaida\d3d9.dll ^
    src\proxy.cpp src\registro.cpp src\entrada.cpp src\motor.cpp src\dados.cpp src\painel.cpp src\interface.cpp src\roteiro.cpp src\vigia.cpp src\idiomas.cpp src\imagens.cpp src\logs_dev20.cpp ^
    %IMGUI%\imgui.cpp %IMGUI%\imgui_draw.cpp %IMGUI%\imgui_tables.cpp %IMGUI%\imgui_widgets.cpp ^
    %IMGUI%\imgui_impl_dx9.cpp %IMGUI%\imgui_impl_win32.cpp saida\obj\versao.res ^
    /link /DEF:src\d3d9.def /MACHINE:X86 /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF user32.lib gdi32.lib
if errorlevel 1 (
    echo FALHOU ao compilar a DLL.
    exit /b 1
)

if /i "%~1"=="teste" (
    cl /nologo /O2 /MT /EHsc /utf-8 /W3 /D_CRT_SECURE_NO_WARNINGS /Fosaida\obj\ /Fesaida\hospedeiro.exe testes\hospedeiro.cpp ^
        /link /MACHINE:X86 /SUBSYSTEM:CONSOLE user32.lib gdi32.lib dinput8.lib dxguid.lib
    if errorlevel 1 (
        echo FALHOU ao compilar o programa de teste.
        exit /b 1
    )
)
echo COMPILADO.
exit /b 0
