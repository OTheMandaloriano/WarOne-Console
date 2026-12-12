# Testa o instalador do Console WarOne numa pasta de jogo de mentira, sem tocar em jogo nenhum.
#
# Monta, numa pasta temporária, uma pasta de jogo solta e um kit de servidor de mentira (com os dois roteiros
# que o instalador altera), e passa por: simular, instalar, instalar de novo, atualizar, painel editado, d3d9.dll
# de outro programa, jogo aberto, alvo x64 ausente do manifesto e remover. Em cada remoção confere, byte a byte, que a pasta
# voltou a ser exatamente o que era antes.
#
# Precisa da DLL compilada (dll\saida\d3d9.dll) e do programa de teste (dll\saida\hospedeiro.exe), que faz o
# papel do Game.exe: rode antes dll\testes\rodar_teste.ps1.
#
#   powershell -File instalador\testes\testar_instalador.ps1
$ErrorActionPreference = 'Stop'
$raiz = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$instalador = "$raiz\instalador\Instalar-Console.ps1"
$dllDoConsole = "$raiz\dll\saida\d3d9.dll"
$hospedeiro = "$raiz\dll\saida\hospedeiro.exe"
foreach ($precisa in @($dllDoConsole, $hospedeiro, "$raiz\dll\dados\dados.txt", "$raiz\dll\dados\painel.txt", "$raiz\dll\dados\config.txt")) {
    if (-not (Test-Path -LiteralPath $precisa)) { "FALTA $precisa (rode antes dll\testes\rodar_teste.ps1)"; exit 1 }
}

$falhas = 0
function Conferir($condicao, $texto) {
    if ($condicao) { "  [ok] $texto" } else { "  [FALHOU] $texto"; $script:falhas++ }
}

# Tudo o que há numa pasta: caminho relativo e SHA-256 de cada arquivo, mais as pastas vazias.
function Retrato($pasta) {
    $linhas = @()
    foreach ($item in (Get-ChildItem -LiteralPath $pasta -Recurse -Force | Sort-Object FullName)) {
        $relativo = $item.FullName.Substring($pasta.Length)
        if ($item.PSIsContainer) { $linhas += "pasta $relativo" }
        else { $linhas += "$relativo $((Get-FileHash -LiteralPath $item.FullName -Algorithm SHA256).Hash)" }
    }
    return ($linhas -join "`n")
}

function Rodar([string[]]$argumentos) {
    $comManifesto = @($argumentos)
    if ($script:caminhoManifestoTeste) { $comManifesto += @('-ManifestoAlvos', $script:caminhoManifestoTeste) }
    $saida = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $instalador @comManifesto -SemPerguntar 2>&1 | Out-String
    return [PSCustomObject]@{ Codigo = $LASTEXITCODE; Texto = $saida }
}

$base = Join-Path $env:TEMP ("console-warone-teste-" + [System.Guid]::NewGuid().ToString('N').Substring(0, 8))
New-Item -ItemType Directory -Path $base | Out-Null
$script:caminhoManifestoTeste = Join-Path $base 'alvos-teste.json'
$conteudoManifestoTeste = [ordered]@{
    packageVersion = 'teste'
    targets = [ordered]@{
        Legado = [ordered]@{
            packageFolder = 'legado-x86'
            architecture = 'x86'
            gameVersion = 'hospedeiro de teste'
            gameSha256 = (Get-FileHash -LiteralPath $hospedeiro -Algorithm SHA256).Hash.ToLowerInvariant()
            consoleVersion = [string][System.Diagnostics.FileVersionInfo]::GetVersionInfo($dllDoConsole).ProductVersion
            gameBin = 'Bin32Release'
        }
    }
}
[System.IO.File]::WriteAllText($script:caminhoManifestoTeste, ($conteudoManifestoTeste | ConvertTo-Json -Depth 5), (New-Object System.Text.UTF8Encoding($false)))
try {
    # ---- uma pasta de jogo solta: <base>\Jogo\Bin32Release ------------------------------------------------
    $solto = "$base\Jogo\Bin32Release"
    New-Item -ItemType Directory -Path $solto | Out-Null
    Copy-Item -LiteralPath $hospedeiro -Destination "$solto\Game.exe"
    Set-Content -LiteralPath "$solto\outro_arquivo.cfg" -Value 'r_width = 1280' -Encoding ascii

    '1. Pasta de jogo solta'
    $antes = Retrato "$base\Jogo"
    $r = Rodar @('-Jogo', "$base\Jogo", '-Simular')
    Conferir ($r.Codigo -eq 0 -and $r.Texto -match 'SIMULA') 'a simulação termina sem erro'
    Conferir ((Retrato "$base\Jogo") -eq $antes) 'a simulação não grava nada'

    $r = Rodar @('-Jogo', "$base\Jogo")
    Conferir ($r.Codigo -eq 0 -and $r.Texto -match 'INSTALADO') 'a instalação termina sem erro'
    Conferir ((Get-FileHash "$solto\d3d9.dll").Hash -eq (Get-FileHash $dllDoConsole).Hash) 'o d3d9.dll instalado é o do console'
    Conferir ((Test-Path "$solto\ConsoleWarOne\dados.txt") -and (Test-Path "$solto\ConsoleWarOne\painel.txt") -and (Test-Path "$solto\ConsoleWarOne\config.txt") -and (Test-Path "$solto\ConsoleWarOne\instalacao.json")) 'dados, painel, configuração e ficha da instalação estão na pasta ConsoleWarOne'
    Conferir ($r.Texto -match 'Alvo detectado: Legado x86') 'detecta V1 pelo PE e confirma o hash de teste'
    $ficha = Get-Content "$solto\ConsoleWarOne\instalacao.json" -Raw -Encoding UTF8 | ConvertFrom-Json
    Conferir ($ficha.produto -eq 'Console WarOne' -and $ficha.versao -match '^\d+\.\d+\.\d+$') "a ficha traz o produto e a versão ($($ficha.versao))"

    $r = Rodar @('-Jogo', $solto)
    Conferir ($r.Codigo -eq 0 -and $r.Texto -match 'Nada a fazer') 'instalar de novo a mesma versão não faz nada'

    # O jogo de mentira carrega o console de dentro da pasta instalada. As imagens de quadro que o programa de
    # teste grava vão para outra pasta, para não sujar a do jogo.
    $quadros = "$base\quadros"
    New-Item -ItemType Directory -Path $quadros | Out-Null
    $env:WARONE_CONSOLE_TESTE = 'esperar=0.2;abrir;esperar=0.2;fechar'
    Push-Location $solto
    & .\Game.exe 240 $quadros -uid 1 2>&1 | Out-Null
    $codigoDoJogo = $LASTEXITCODE
    Pop-Location
    $env:WARONE_CONSOLE_TESTE = $null
    Conferir ($codigoDoJogo -eq 0 -and (Test-Path "$solto\ConsoleWarOne\registro.log")) 'o jogo de mentira abre com o console instalado e o console escreve o registro'
    Conferir (@(Get-ChildItem -LiteralPath $solto -Force | Where-Object { $_.Name -notin @('Game.exe', 'outro_arquivo.cfg', 'd3d9.dll', 'ConsoleWarOne') }).Count -eq 0) 'o console não criou nada fora da pasta ConsoleWarOne'
    Conferir ((Get-FileHash "$solto\ConsoleWarOne\config.txt").Hash -eq (Get-FileHash "$raiz\dll\dados\config.txt").Hash -and (Get-FileHash "$solto\ConsoleWarOne\painel.txt").Hash -eq (Get-FileHash "$raiz\dll\dados\painel.txt").Hash) 'a DLL não reescreve a configuração nem o painel que o instalador pôs'

    # Jogo aberto: a remoção se recusa.
    $aberto = Start-Process -FilePath "$solto\Game.exe" -ArgumentList '4000', $quadros, '-uid', '1' -WorkingDirectory $solto -PassThru -WindowStyle Hidden
    Start-Sleep -Milliseconds 1500
    $r = Rodar @('-Jogo', $solto, '-Remover')
    Conferir ($r.Codigo -eq 1 -and $r.Texto -match 'jogo est. aberto') 'com o jogo aberto a remoção se recusa'
    Conferir (Test-Path "$solto\d3d9.dll") 'e não apaga nada'
    Stop-Process -Id $aberto.Id -Force -Confirm:$false
    $aberto.WaitForExit(5000) | Out-Null

    $r = Rodar @('-Jogo', $solto, '-Remover', '-Simular')
    Conferir ($r.Codigo -eq 0 -and (Test-Path "$solto\d3d9.dll")) 'a simulação da remoção não apaga nada'
    $r = Rodar @('-Jogo', $solto, '-Remover')
    Conferir ($r.Codigo -eq 0 -and $r.Texto -match 'REMOVIDO') 'a remoção termina sem erro'
    Conferir ((Retrato "$base\Jogo") -eq $antes) 'depois da remoção a pasta é idêntica, byte a byte, ao que era antes da instalação'
    $r = Rodar @('-Jogo', $solto, '-Remover')
    Conferir ($r.Codigo -eq 0 -and $r.Texto -match 'Nada a fazer') 'remover de novo não faz nada'

    ''
    '2. Painel editado e atualização'
    Rodar @('-Jogo', $solto) | Out-Null
    Add-Content -LiteralPath "$solto\ConsoleWarOne\painel.txt" -Value 'nota | linha minha' -Encoding UTF8
    $meu = (Get-FileHash "$solto\ConsoleWarOne\painel.txt").Hash
    # uma "versão anterior": a ficha diz que a DLL e o painel padrão eram outros
    $ficha = Get-Content "$solto\ConsoleWarOne\instalacao.json" -Raw -Encoding UTF8 | ConvertFrom-Json
    $ficha.padroes.'painel.txt' = 'x'
    Set-Content -LiteralPath "$solto\ConsoleWarOne\instalacao.json" -Value ($ficha | ConvertTo-Json -Depth 5) -Encoding UTF8
    $r = Rodar @('-Jogo', $solto)
    Conferir ($r.Codigo -eq 0 -and (Get-FileHash "$solto\ConsoleWarOne\painel.txt").Hash -eq $meu) 'o painel editado não é trocado numa atualização'
    Conferir (Test-Path "$solto\ConsoleWarOne\painel.padrao.txt") 'e o painel padrão novo fica ao lado, em painel.padrao.txt'
    # painel sem edição, mas de um padrão antigo: é trocado
    Set-Content -LiteralPath "$solto\ConsoleWarOne\painel.txt" -Value 'nota | painel de uma versao antiga' -Encoding UTF8
    $ficha.padroes.'painel.txt' = (Get-FileHash "$solto\ConsoleWarOne\painel.txt").Hash.ToLowerInvariant()
    Set-Content -LiteralPath "$solto\ConsoleWarOne\instalacao.json" -Value ($ficha | ConvertTo-Json -Depth 5) -Encoding UTF8
    $r = Rodar @('-Jogo', $solto)
    Conferir ((Get-FileHash "$solto\ConsoleWarOne\painel.txt").Hash -eq (Get-FileHash "$raiz\dll\dados\painel.txt").Hash) 'o painel padrão antigo, sem edição, é trocado pelo novo'
    Conferir (-not (Test-Path "$solto\ConsoleWarOne\painel.padrao.txt")) 'e o painel.padrao.txt que sobrava é apagado'
    # a configuração segue a mesma regra do painel
    Add-Content -LiteralPath "$solto\ConsoleWarOne\config.txt" -Value 'opacidade = 0.8' -Encoding UTF8
    $minha = (Get-FileHash "$solto\ConsoleWarOne\config.txt").Hash
    $r = Rodar @('-Jogo', $solto)
    Conferir ($r.Codigo -eq 0 -and (Get-FileHash "$solto\ConsoleWarOne\config.txt").Hash -eq $minha -and (Test-Path "$solto\ConsoleWarOne\config.padrao.txt")) 'a configuração editada também não é trocada, e a padrão fica ao lado'
    Rodar @('-Jogo', $solto, '-Remover') | Out-Null
    Conferir ((Retrato "$base\Jogo") -eq $antes) 'depois da remoção a pasta volta a ser idêntica'

    ''
    '3. Já havia um d3d9.dll de outro programa'
    [System.IO.File]::WriteAllBytes("$solto\d3d9.dll", [byte[]](1..200))
    $antesComOutro = Retrato "$base\Jogo"
    $r = Rodar @('-Jogo', $solto)
    Conferir ($r.Codigo -eq 0 -and $r.Texto -match 'guardar em ConsoleWarOne\\original') 'a instalação guarda o d3d9.dll que existia'
    Conferir ((Get-FileHash "$solto\d3d9.dll").Hash -eq (Get-FileHash $dllDoConsole).Hash) 'e põe o do console no lugar'
    $r = Rodar @('-Jogo', $solto, '-Remover')
    Conferir ($r.Codigo -eq 0 -and (Retrato "$base\Jogo") -eq $antesComOutro) 'a remoção devolve o d3d9.dll de antes, idêntico'
    # outro programa troca o d3d9.dll depois da instalação: a remoção não apaga o que não é dela
    Rodar @('-Jogo', $solto) | Out-Null
    [System.IO.File]::WriteAllBytes("$solto\d3d9.dll", [byte[]](5..100))
    $r = Rodar @('-Jogo', $solto, '-Remover')
    Conferir ($r.Codigo -eq 1 -and (Test-Path "$solto\d3d9.dll") -and (Test-Path "$solto\ConsoleWarOne")) 'se outro programa trocou o d3d9.dll depois, a remoção para e não apaga nada'
    Remove-Item -LiteralPath "$solto\d3d9.dll", "$solto\ConsoleWarOne" -Recurse -Force -Confirm:$false

    ''
    '4. Jogo que não serve'
    $de64 = "$base\De64\Bin64"
    New-Item -ItemType Directory -Path $de64 | Out-Null
    Copy-Item -LiteralPath "$env:SystemRoot\System32\notepad.exe" -Destination "$de64\Game.exe"
    $r = Rodar @('-Jogo', $de64)
    Conferir ($r.Codigo -eq 1 -and $r.Texto -match 'manifesto não define o alvo DEV20' -and -not (Test-Path "$de64\d3d9.dll")) 'num Game.exe x64 sem alvo DEV20 no manifesto a instalação se recusa'
    $r = Rodar @('-Jogo', "$base\NaoExiste")
    Conferir ($r.Codigo -eq 1) 'numa pasta sem Game.exe a instalação se recusa'

    ''
    '5. Kit do servidor de mentira'
    $kit = "$base\Kit"
    $binDoKit = "$kit\Warface\Bin32Release"
    New-Item -ItemType Directory -Path $binDoKit, "$kit\_scripts" | Out-Null
    Copy-Item -LiteralPath $hospedeiro -Destination "$binDoKit\Game.exe"
    # Os dois roteiros, só com os trechos que importam, em ASCII e CRLF como os de verdade.
    $manifesto = "`$forasDeSerie = @(`r`n    'ddraw.dll',`r`n    'imgui.ini'`r`n)`r`n`$pastasDeFora = @('_logs', 'USER', 'Profiles')`r`n`r`n" +
                 "'nomes=' + (`$forasDeSerie -join ',')`r`n'pastas=' + (`$pastasDeFora -join ',')`r`n"
    $pacote = "`$ClienteForaPorNome = @(`r`n    'ddraw.dll'`r`n)`r`n`r`n`$ClienteForaPastas = @(`r`n    'USER',`r`n    '_logs'`r`n)`r`n`r`n" +
              "'nomes=' + (`$ClienteForaPorNome -join ',')`r`n'pastas=' + (`$ClienteForaPastas -join ',')`r`n"
    [System.IO.File]::WriteAllText("$kit\_scripts\GERAR-MANIFESTO.ps1", $manifesto, [System.Text.Encoding]::ASCII)
    [System.IO.File]::WriteAllText("$kit\_scripts\EMPACOTAR.ps1", $pacote, [System.Text.Encoding]::ASCII)
    $antesDoKit = Retrato $kit

    $r = Rodar @('-Jogo', $kit)
    Conferir ($r.Codigo -eq 0 -and $r.Texto -match 'Kit do servidor') 'a instalação reconhece o kit'
    foreach ($nome in @('GERAR-MANIFESTO.ps1', 'EMPACOTAR.ps1')) {
        $bytes = [System.IO.File]::ReadAllBytes("$kit\_scripts\$nome")
        $texto = [System.Text.Encoding]::ASCII.GetString($bytes)
        Conferir (@($bytes | Where-Object { $_ -gt 127 }).Count -eq 0 -and ($texto -replace "`r`n", '') -notmatch "[`r`n]") "$nome continua em ASCII e CRLF"
        $saida = (& powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$kit\_scripts\$nome" 2>&1 | Out-String)
        Conferir ($saida -match 'nomes=.*d3d9\.dll' -and $saida -match 'pastas=.*ConsoleWarOne') "$nome roda e passa a deixar de fora o d3d9.dll e a pasta ConsoleWarOne"
    }
    # A ponte de administrador põe o bloco dela no mesmo lugar, depois: a remoção do console não mexe nele.
    $blocoDaPonte = "# >>> Ponte de administrador: estado do servidor de partida, nunca vai para os jogadores`r`n`$pastasDeFora += 'admin_ponte'`r`n# <<< Ponte de administrador`r`n"
    $comOsDois = [System.IO.File]::ReadAllText("$kit\_scripts\GERAR-MANIFESTO.ps1").Replace("`$pastasDeFora = @('_logs', 'USER', 'Profiles')`r`n", "`$pastasDeFora = @('_logs', 'USER', 'Profiles')`r`n$blocoDaPonte")
    [System.IO.File]::WriteAllText("$kit\_scripts\GERAR-MANIFESTO.ps1", $comOsDois, [System.Text.Encoding]::ASCII)
    $r = Rodar @('-Jogo', $kit, '-Remover')
    $depois = [System.IO.File]::ReadAllText("$kit\_scripts\GERAR-MANIFESTO.ps1")
    Conferir ($r.Codigo -eq 0 -and $depois.Contains($blocoDaPonte) -and -not $depois.Contains('Console WarOne')) 'a remoção tira só o bloco do console e deixa o da ponte'
    [System.IO.File]::WriteAllText("$kit\_scripts\GERAR-MANIFESTO.ps1", $depois.Replace($blocoDaPonte, ''), [System.Text.Encoding]::ASCII)
    Conferir ((Retrato $kit) -eq $antesDoKit) 'sem os dois blocos o kit é idêntico, byte a byte, ao que era antes'
    $r = Rodar @('-Jogo', $kit)
    $r = Rodar @('-Jogo', $kit, '-Remover')
    Conferir ($r.Codigo -eq 0 -and $r.Texto -match 'SHA-256 conferido' -and (Retrato $kit) -eq $antesDoKit) 'instalar e remover no kit devolve os dois roteiros idênticos (SHA-256 conferido)'
}
finally {
    Get-Process -Name Game -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$base*" } | Stop-Process -Force -Confirm:$false -ErrorAction SilentlyContinue
    Remove-Item -LiteralPath $base -Recurse -Force -Confirm:$false -ErrorAction SilentlyContinue
}

''
if ($falhas -eq 0) { 'RESULTADO: tudo certo'; exit 0 }
"RESULTADO: $falhas falha(s)"
exit 1
