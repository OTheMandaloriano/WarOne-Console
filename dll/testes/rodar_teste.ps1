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
           'abrir;aba=0;seta=escondida;andar=1,1;esperar=0.2;mouse=400,300;andar=50,20;esperar=0.3;foto;seta=visivel;esperar=0.3;foto;seta=normal;fechar;esperar=5.5;foto;memoria=300;esperar=0.8;foto;memoria=-1;falha;esperar=0.3;idioma=ru;abrir;aba=1;esperar=0.4;foto;idioma=zh;esperar=0.4;foto;idioma=pt;seta=escondida;andar=1,1;esperar=0.3;mouse=200,840;esperar=0.4;foto;sobre=Entregar arma|1;esperar=0.5;foto;clique;esperar=0.6;digitar=ar01_shop;esperar=0.5;sobre=linha;esperar=0.5;foto;seta=normal;fechar;esperar=0.2'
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
# Imagens de mentira (quadriculados), só para conferir que a imagem da opção sob o mouse é lida e desenhada.
python "$dll\..\ferramentas\gerar_imagens.py" --teste --saida "$dll\saida\ConsoleWarOne\imagens.bin"
# Um registro de mentira, como se o jogo já tivesse aberto antes: tem de aparecer guardado como o anterior.
Set-Content ConsoleWarOne\registro.log 'marca da sessao anterior' -Encoding ascii

'=== com a conta da equipe (-uid 1): o console liga'
$env:WARONE_CONSOLE_TESTE = $roteiro
& .\hospedeiro.exe 1900 . -uid 1 2>&1 | Select-Object -Last 9
$codigo = $LASTEXITCODE
$env:WARONE_CONSOLE_TESTE = $null
python "$dll\testes\bmp_para_png.py" "$dll\saida\ConsoleWarOne"
Get-Content ConsoleWarOne\registro.log | Where-Object { $_ -match 'roteiro|dados:|painel:|imagens:|mouse:|ERRO|aviso|memoria:|falha:' }

'=== a seta do mouse e o aviso de abertura'
python "$dll\testes\conferir_seta.py" "$dll\saida\ConsoleWarOne" '6:450,320:sim' '7:450,320:nao'
if ($LASTEXITCODE -ne 0) { $codigo = 1 }
# A foto 5 é tirada logo depois de fechar, com o aviso das teclas ainda na tela; a 8, segundos depois, sem ele.
$com = (Get-Item ConsoleWarOne\foto_5.png -ErrorAction SilentlyContinue).Length
$sem = (Get-Item ConsoleWarOne\foto_8.png -ErrorAction SilentlyContinue).Length
if ($com -and $sem -and $sem -lt $com) { "  [ok] o aviso das teclas some sozinho (foto com o aviso: $com bytes; depois: $sem bytes)" }
else { "  [FALHOU] o aviso das teclas não sumiu (foto com o aviso: $com bytes; depois: $sem bytes)"; $codigo = 1 }

'=== o registro e o aviso de memória'
$anterior = Get-Content ConsoleWarOne\registro.anterior.log -ErrorAction SilentlyContinue
if ("$anterior" -match 'marca da sessao anterior') { '  [ok] o registro da sessão anterior ficou guardado em registro.anterior.log' }
else { '  [FALHOU] o registro da sessão anterior não foi guardado'; $codigo = 1 }
$registro = (Get-Content ConsoleWarOne\registro.log) -join "`n"
if ($registro -match 'memoria: de partida' -and $registro -match 'memoria: CRITICA' -and $registro -match 'memoria: boa') { '  [ok] o registro anota a memória de partida, a queda e a volta' }
else { '  [FALHOU] faltam no registro as linhas de memória (de partida, CRITICA e boa)'; $codigo = 1 }
if ($registro -match 'falha: excecao C0000005 \(leitura de 00000000\) em d3d9\.dll\+') { '  [ok] a linha de falha sai com o código, o módulo e o endereço' }
else { '  [FALHOU] a linha de falha não saiu como esperado'; $codigo = 1 }
# A foto 9 é tirada com a memória fingida em 300 MB e o console fechado: o aviso tem de estar na tela.
$comMemoria = (Get-Item ConsoleWarOne\foto_9.png -ErrorAction SilentlyContinue).Length
if ($comMemoria -and $sem -and $comMemoria -gt $sem) { "  [ok] o aviso de memória aparece na tela (foto com o aviso: $comMemoria bytes; sem: $sem bytes)" }
else { "  [FALHOU] o aviso de memória não apareceu (foto com o aviso: $comMemoria bytes; sem: $sem bytes)"; $codigo = 1 }

# As fotos 10 e 11 são a aba Painel em russo e em chinês: têm de existir e ser diferentes uma da outra.
$russo = (Get-Item ConsoleWarOne\foto_10.png -ErrorAction SilentlyContinue).Length
$chines = (Get-Item ConsoleWarOne\foto_11.png -ErrorAction SilentlyContinue).Length
if ($russo -and $chines -and $russo -ne $chines) { "  [ok] a troca de idioma redesenha o painel (russo: $russo bytes; chinês: $chines bytes)" }
else { "  [FALHOU] a troca de idioma não redesenhou o painel (russo: $russo bytes; chinês: $chines bytes)"; $codigo = 1 }

'=== a imagem da opção sob o mouse'
if ($registro -match 'imagens: 4 chaves e 3 imagens no indice' -and $registro -match 'imagens: primeira textura criada') { '  [ok] o índice das imagens é lido e a textura é criada quando o mouse passa' }
else { '  [FALHOU] o índice das imagens não foi lido ou nenhuma textura foi criada'; $codigo = 1 }
# A foto 12 é o painel sem o mouse em cima de nada; a 13, com o mouse no campo que tem um item escolhido; a 14,
# com a lista aberta e o mouse na primeira linha. As duas últimas têm de trazer a imagem a mais. Nesses passos o
# roteiro finge a seta escondida, que é o modo em que o mouse de verdade não mexe no ponteiro do console.
python "$dll\testes\conferir_imagem.py" "$dll\saida\ConsoleWarOne" 12 13 14
if ($LASTEXITCODE -ne 0) { $codigo = 1 }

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
