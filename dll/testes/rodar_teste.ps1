# Compila e roda o teste do Console WarOne fora do jogo.
#
# O programa de teste (hospedeiro.exe) imita o jeito como o jogo carrega o Direct3D e o DirectInput. O console é
# aberto por um roteiro, passa pelas abas, preenche campos do painel e fotografa. As fotos ficam em
# saida\ConsoleWarOne (foto_N.png). No fim, roda de novo sem a conta da equipe e como servidor de partida, para
# conferir que nesses casos a DLL fica inerte.
#
# O roteiro também confere a seta do mouse: com a seta do Windows escondida (o que o jogo faz dentro da partida)
# o console tem de desenhar a dele, no ponto certo; com a seta do Windows à mostra, não desenha nenhuma.
#
# O painel e a configuração padrão que a DLL cria na primeira vez são copiados para dados\painel.txt e
# dados\config.txt, que são os que o instalador leva.
#
#   powershell -File testes\rodar_teste.ps1 [-SemCompilar]
param(
    [switch]$SemCompilar
)
$roteiro = 'esperar=0.6;abrir;texto=pa;linha=cl_fov 80;linha=pausar;esperar=0.5;foto;aba=1;campo=Trocar a missão da sala|0|3;campo=Entregar arma|0|Fulano;campo=Entregar arma|1|mg07_gold01_shop;campo=Ver os prêmios e as chances|0|random_box_30;esperar=0.4;foto;aba=2;esperar=0.3;foto;aba=3;esperar=0.3;foto;fechar;esperar=0.3;foto;' +
           'abrir;aba=0;seta=escondida;andar=1,1;esperar=0.2;mouse=400,300;andar=50,20;esperar=0.3;foto;seta=visivel;esperar=0.3;foto;seta=normal;fechar;esperar=5.5;foto'
$dll = Split-Path -Parent $PSScriptRoot
if (-not $SemCompilar) {
    $saida = & cmd.exe /c "`"$dll\compilar.bat`" teste 2>&1" | Out-String
    $saida -split "`r?`n" | Where-Object { $_ -match 'error|warning C|FALHOU|FALTA|COMPILADO' } | Select-Object -First 40
    if ($saida -notmatch 'COMPILADO') { exit 1 }
}
Set-Location "$dll\saida"
if (Test-Path ConsoleWarOne) { Remove-Item ConsoleWarOne -Recurse -Force -Confirm:$false }
Remove-Item quadro_*.bmp, quadro_*.png -ErrorAction SilentlyContinue
New-Item -ItemType Directory ConsoleWarOne | Out-Null
Copy-Item "$dll\dados\dados.txt" ConsoleWarOne\dados.txt

'=== com a conta da equipe (-uid 1): o console liga'
$env:WARONE_CONSOLE_TESTE = $roteiro
& .\hospedeiro.exe 1400 . -uid 1 2>&1 | Select-Object -Last 9
$codigo = $LASTEXITCODE
$env:WARONE_CONSOLE_TESTE = $null
python "$dll\testes\bmp_para_png.py" "$dll\saida\ConsoleWarOne"
Get-Content ConsoleWarOne\registro.log | Where-Object { $_ -match 'roteiro|dados:|painel:|mouse:|ERRO|aviso' }

'=== a seta do mouse e o aviso de abertura'
python "$dll\testes\conferir_seta.py" "$dll\saida\ConsoleWarOne" '6:450,320:sim' '7:450,320:nao'
if ($LASTEXITCODE -ne 0) { $codigo = 1 }
# A foto 5 é tirada logo depois de fechar, com o aviso das teclas ainda na tela; a 8, segundos depois, sem ele.
$com = (Get-Item ConsoleWarOne\foto_5.png -ErrorAction SilentlyContinue).Length
$sem = (Get-Item ConsoleWarOne\foto_8.png -ErrorAction SilentlyContinue).Length
if ($com -and $sem -and $sem -lt $com) { "  [ok] o aviso das teclas some sozinho (foto com o aviso: $com bytes; depois: $sem bytes)" }
else { "  [FALHOU] o aviso das teclas não sumiu (foto com o aviso: $com bytes; depois: $sem bytes)"; $codigo = 1 }

# O painel e a configuração padrão desta compilação viram os de dados\ no repositório.
foreach ($nome in @('painel.txt', 'config.txt')) {
    $gerado = "$dll\saida\ConsoleWarOne\$nome"
    $guardado = "$dll\dados\$nome"
    if (-not (Test-Path $gerado)) { "FALHOU: a DLL não criou o $nome padrão"; $codigo = 1 }
    elseif (-not (Test-Path $guardado) -or (Get-FileHash $gerado).Hash -ne (Get-FileHash $guardado).Hash) {
        Copy-Item $gerado $guardado -Force
        "padrão: dados\$nome foi atualizado com o desta compilação"
    } else { "padrão: dados\$nome já é o desta compilação" }
}

'=== com outra conta (-uid 7): a DLL fica inerte'
$antes = (Get-Item ConsoleWarOne\registro.log).LastWriteTime
$env:WARONE_CONSOLE_TESTE = 'abrir;foto'
& .\hospedeiro.exe 240 . -uid 7 2>&1 | Select-Object -Last 2
if ($LASTEXITCODE -ne 0) { $codigo = 1 }
'=== como servidor de partida (-server): a DLL fica inerte'
& .\hospedeiro.exe 240 . -uid 1 -server 2>&1 | Select-Object -Last 2
if ($LASTEXITCODE -ne 0) { $codigo = 1 }
$env:WARONE_CONSOLE_TESTE = $null
$mexeu = (Get-Item ConsoleWarOne\registro.log).LastWriteTime -ne $antes
"registro tocado nos dois casos inertes: $mexeu (o esperado é False)"
if ($mexeu) { $codigo = 1 }
Remove-Item quadro_*.bmp -ErrorAction SilentlyContinue
exit $codigo
