# Instala ou remove o Console WarOne na pasta do jogo.
#
# No uso normal quem chama este roteiro são o INSTALAR.bat e o REMOVER.bat da raiz. Direto pelo PowerShell:
#
#   Instalar-Console.ps1                      detecta a build e instala o alvo compatível
#   Instalar-Console.ps1 -Alvo Auto           detecta arquitetura e hash do Game.exe
#   Instalar-Console.ps1 -Alvo Legado         seleciona V1 x86 e valida a build
#   Instalar-Console.ps1 -Jogo "D:\Jogo\Bin64" escolhe a pasta do jogo explicitamente
#   Instalar-Console.ps1 -Alvo DEV20           seleciona o alvo x64, que ainda tem de combinar com o Game.exe
#   Instalar-Console.ps1 -Remover             remove e devolve a pasta do jogo ao que era antes
#   Instalar-Console.ps1 -Simular             só mostra o que faria, sem gravar nada (vale junto com -Remover)
#   Instalar-Console.ps1 -SemPerguntar        não pergunta nada (para ser chamado por outro roteiro)
#   Instalar-Console.ps1 -Remover -GuardarPainel    antes de apagar, guarda o painel.txt ao lado do INSTALAR.bat
#
# O que a instalação põe na pasta do executável do jogo (Bin32Release ou Bin64):
#   d3d9.dll                        a DLL do console
#   ConsoleWarOne\dados.txt         itens, caixas e conquistas das listas de escolha do painel
#   ConsoleWarOne\painel.txt        o painel padrão      (um arquivo que você editou não é trocado: o padrão
#   ConsoleWarOne\config.txt        a configuração padrão  novo fica ao lado, com .padrao no nome)
#   ConsoleWarOne\instalacao.json   o que foi instalado, para a remoção desfazer exatamente isso
# O console cria depois, na mesma pasta ConsoleWarOne, só o registro.log.
# A remoção apaga o d3d9.dll e a pasta ConsoleWarOne inteira, e mais nada.
#
# Se já existir um d3d9.dll de outra origem, ele é guardado em ConsoleWarOne\original e volta na remoção.
#
# Quando a pasta do jogo faz parte do kit do servidor (há _scripts\GERAR-MANIFESTO.ps1 e _scripts\EMPACOTAR.ps1
# dois níveis acima), a instalação acrescenta um bloco marcado a cada um desses dois roteiros, para a DLL e a
# pasta do console nunca entrarem no manifesto nem no pacote dos jogadores. A remoção tira o bloco.
param(
    [string]$Jogo = '',
    [ValidateSet('Auto', 'Legado', 'DEV20')]
    [string]$Alvo = 'Auto',
    [string]$ManifestoAlvos = '',
    [switch]$Remover,
    [switch]$Simular,
    [switch]$GuardarPainel,
    [switch]$SemPerguntar
)

$ErrorActionPreference = 'Stop'
Import-Module Microsoft.PowerShell.Utility -ErrorAction Stop
$Raiz = Split-Path -Parent $PSScriptRoot
$Produto = 'Console WarOne'
$ArquivoAlvos = if ($ManifestoAlvos) { $ManifestoAlvos } else { Join-Path $PSScriptRoot 'alvos.json' }
$Alvos = $null
if (Test-Path -LiteralPath $ArquivoAlvos) {
    $Alvos = Get-Content -LiteralPath $ArquivoAlvos -Raw -Encoding UTF8 | ConvertFrom-Json
} elseif (-not $Remover) {
    throw "Falta o manifesto de builds: $ArquivoAlvos"
}

function Dizer($texto, $cor = 'Gray') { Write-Host $texto -ForegroundColor $cor }

function Parar($texto, [switch]$JaMexeu) {
    Dizer ''
    if ($JaMexeu) { Dizer "PARADO: $texto" 'Red' } else { Dizer "PARADO: $texto Nada foi alterado." 'Red' }
    exit 1
}

function Sha($caminho) { (Get-FileHash -LiteralPath $caminho -Algorithm SHA256).Hash.ToLowerInvariant() }

# A DLL do console se identifica nas propriedades do arquivo (nome do produto e versão).
function EhDoConsole($caminho) {
    try { return ([System.Diagnostics.FileVersionInfo]::GetVersionInfo($caminho).ProductName -eq $Produto) } catch { return $false }
}

function VersaoDe($caminho) {
    try { return [string][System.Diagnostics.FileVersionInfo]::GetVersionInfo($caminho).ProductVersion } catch { return '' }
}

function ArquiteturaDoExe($caminho) {
    $arquivo = [System.IO.File]::Open($caminho, 'Open', 'Read', 'ReadWrite')
    try {
        $leitor = New-Object System.IO.BinaryReader($arquivo)
        if ($arquivo.Length -lt 0x40) { return '' }
        $arquivo.Position = 0x3C
        $cabecalho = $leitor.ReadInt32()
        if ($cabecalho -lt 0x40 -or $cabecalho -gt ($arquivo.Length - 6)) { return '' }
        $arquivo.Position = $cabecalho
        if ($leitor.ReadUInt32() -ne 0x00004550) { return '' }
        switch ($leitor.ReadUInt16()) {
            0x014C { return 'x86' }
            0x8664 { return 'x64' }
            default { return '' }
        }
    } finally { $arquivo.Close() }
}

function Confirmar($pergunta) {
    if ($SemPerguntar) { return $true }
    $resposta = Read-Host "$pergunta Digite S e Enter para continuar, ou só Enter para desistir"
    return ($resposta -match '^\s*[sSyY]')
}

# ---- localizar arquivos: pacote universal ou árvore do repositório -------------------------------------------
function Primeiro($caminhos) { $caminhos | Where-Object { Test-Path -LiteralPath $_ } | Select-Object -First 1 }

# ---- achar a pasta do executável do jogo ---------------------------------------------------------------------
# Aceita Bin32Release, Bin64, GameClient, a pasta que contém o jogo ou uma pasta acima dela.
function PastaDoExecutavel($caminho) {
    if (-not $caminho) { return $null }
    $caminho = $caminho.Trim().Trim('"').TrimEnd('\')
    if (-not $caminho) { return $null }
    $mae = Split-Path -Parent $caminho
    foreach ($tentativa in @(
        $caminho,
        "$caminho\Bin32Release",
        "$caminho\Bin64",
        "$caminho\GameClient\Bin32Release",
        "$caminho\GameClient\Bin64",
        "$caminho\Warface\Bin32Release",
        "$caminho\Warface\Bin64",
        $mae
    )) {
        if ($tentativa -and (Test-Path -LiteralPath "$tentativa\Game.exe")) { return (Resolve-Path -LiteralPath $tentativa).Path.TrimEnd('\') }
    }
    return $null
}

function ProcurarJogo {
    $tentar = @()
    # 1. o pacote pode ter sido extraído dentro da pasta do jogo
    $pasta = $Raiz
    for ($i = 0; $i -lt 5 -and $pasta; $i++) { $tentar += $pasta; $pasta = Split-Path -Parent $pasta }
    # 2. os lugares de costume, em qualquer disco
    foreach ($disco in (Get-PSDrive -PSProvider FileSystem -ErrorAction SilentlyContinue | Where-Object { $_.Used -gt 0 })) {
        foreach ($nome in @('Level Up Local 3', 'WarOne', 'Jogos\WarOne', 'Games\WarOne', 'GameClient')) { $tentar += ($disco.Root + $nome) }
    }
    $achadas = @()
    foreach ($t in $tentar) {
        $pasta = PastaDoExecutavel $t
        if ($pasta -and ($achadas -notcontains $pasta)) { $achadas += $pasta }
    }
    return ,$achadas
}

$bin = $null
if ($Jogo) {
    $bin = PastaDoExecutavel $Jogo
    if (-not $bin) { Parar "não achei o Game.exe em '$Jogo'." }
} else {
    $achadas = ProcurarJogo
    if ($achadas.Count -eq 1) { $bin = $achadas[0] }
    elseif ($achadas.Count -gt 1) {
        if ($SemPerguntar) { Parar 'achei mais de uma pasta de jogo. Diga qual com -Jogo "pasta".' }
        Dizer 'Achei mais de uma pasta de jogo:' 'Yellow'
        for ($i = 0; $i -lt $achadas.Count; $i++) { Dizer ("  {0}. {1}" -f ($i + 1), $achadas[$i]) }
        $numero = 0
        if ([int]::TryParse((Read-Host 'Digite o número da pasta e Enter'), [ref]$numero) -and $numero -ge 1 -and $numero -le $achadas.Count) { $bin = $achadas[$numero - 1] }
        else { Parar 'número inválido.' }
    }
    if (-not $bin -and -not $SemPerguntar) {
        Dizer 'Não achei a pasta do jogo sozinho. Escolha a pasta que contém o Game.exe' 'Yellow'
        Dizer '(Bin32Release para V1 ou Bin64 para DEV20).' 'Yellow'
        Add-Type -AssemblyName System.Windows.Forms
        $janela = New-Object System.Windows.Forms.FolderBrowserDialog
        $janela.Description = 'Escolha a pasta do jogo (Bin32Release para V1 ou Bin64 para DEV20)'
        $janela.ShowNewFolderButton = $false
        $dona = New-Object System.Windows.Forms.Form -Property @{ TopMost = $true }
        if ($janela.ShowDialog($dona) -eq [System.Windows.Forms.DialogResult]::OK) {
            $bin = PastaDoExecutavel $janela.SelectedPath
            if (-not $bin) { Parar "não achei o Game.exe em '$($janela.SelectedPath)'." }
        }
        $dona.Dispose()
    }
}
if (-not $bin) { Parar 'não achei a pasta do jogo. Diga qual com -Jogo "pasta".' }

$exe = Join-Path $bin 'Game.exe'
$dll = Join-Path $bin 'd3d9.dll'
$pasta = Join-Path $bin 'ConsoleWarOne'
$registro = Join-Path $pasta 'instalacao.json'
$guardados = Join-Path $pasta 'original'
$painel = Join-Path $pasta 'painel.txt'

# ---- o kit do servidor, quando a pasta do jogo faz parte dele -------------------------------------------------
# Os dois roteiros do kit são ASCII, sem marca de ordem de bytes e com CRLF. O bloco que entra segue igual, e
# fica logo depois da lista de pastas que o roteiro já deixa de fora. A ponte de administrador (servidor\) põe
# o bloco dela do mesmo jeito, no mesmo lugar: um não depende do outro, em qualquer ordem.
$inicioDoBloco = '# >>> Console WarOne: ferramenta da equipe, nunca vai para os jogadores'
$fimDoBloco = '# <<< Console WarOne'
$blocosDoKit = @(
    @{ Arquivo = '_scripts\GERAR-MANIFESTO.ps1'
       Ancora  = '(?m)^\$pastasDeFora = @\([^\r\n]*\)\r\n'
       Bloco   = "$inicioDoBloco`r`n`$forasDeSerie += 'd3d9.dll'`r`n`$pastasDeFora += 'ConsoleWarOne'`r`n$fimDoBloco`r`n" },
    @{ Arquivo = '_scripts\EMPACOTAR.ps1'
       Ancora  = '(?ms)^\$ClienteForaPastas = @\(.*?^\)\r\n'
       Bloco   = "$inicioDoBloco`r`n`$ClienteForaPorNome += 'd3d9.dll'`r`n`$ClienteForaPastas += 'ConsoleWarOne'`r`n$fimDoBloco`r`n" }
)
$kit = Split-Path -Parent $bin
if ($kit) { $kit = Split-Path -Parent $kit }
$ehKit = $false
if ($kit) { $ehKit = @($blocosDoKit | Where-Object { -not (Test-Path -LiteralPath (Join-Path $kit $_.Arquivo)) }).Count -eq 0 }

# Leitura e gravação byte a byte (Latin-1), para não mexer em nada além do bloco.
function LerTexto($caminho) { [System.IO.File]::ReadAllText($caminho, [System.Text.Encoding]::GetEncoding(28591)) }
function GravarTexto($caminho, $texto) { [System.IO.File]::WriteAllText($caminho, $texto, [System.Text.Encoding]::GetEncoding(28591)) }

function ComBloco($texto, $bloco) {
    if ($texto.Contains($bloco.Bloco)) { return $texto }
    $achado = [regex]::Match($texto, $bloco.Ancora)
    if (-not $achado.Success) { return $null }
    return $texto.Insert($achado.Index + $achado.Length, $bloco.Bloco)
}

# O jogo de quem joga está aberto? Os servidores de partida também se chamam Game.exe, mas são filhos do
# DedicatedServer.exe e não carregam o Direct3D: não contam. Um Game.exe sem caminho legível conta, por cautela.
# Vale também se o d3d9.dll da pasta está preso por algum programa, que é o que impede a troca de verdade.
function JogoAberto {
    $todos = @(Get-CimInstance Win32_Process -Filter "Name='Game.exe' or Name='DedicatedServer.exe'" -ErrorAction SilentlyContinue)
    $lancadores = @($todos | Where-Object { $_.Name -eq 'DedicatedServer.exe' } | ForEach-Object { $_.ProcessId })
    $clientes = @($todos | Where-Object { $_.Name -eq 'Game.exe' -and ($lancadores -notcontains $_.ParentProcessId) })
    if (@($clientes | Where-Object { -not $_.ExecutablePath -or $_.ExecutablePath -eq $exe }).Count -gt 0) { return $true }
    if (Test-Path -LiteralPath $dll) {
        try { ([System.IO.File]::Open($dll, 'Open', 'ReadWrite', 'None')).Close() }
        catch [System.UnauthorizedAccessException] { return $false }     # falta de permissão é outro problema, tratado na gravação
        catch { return $true }
    }
    return $false
}

$anterior = $null
if (Test-Path -LiteralPath $registro) {
    try { $anterior = Get-Content -LiteralPath $registro -Raw -Encoding UTF8 | ConvertFrom-Json } catch { $anterior = $null }
}

Dizer ''
Dizer $Produto 'White'
Dizer "Pasta do jogo: $bin"
if ($ehKit) { Dizer "Kit do servidor: $kit" }
Dizer ''

# ================================================== REMOVER ==================================================
if ($Remover) {
    $temDll = Test-Path -LiteralPath $dll
    $temPasta = Test-Path -LiteralPath $pasta
    $nossa = $temDll -and (EhDoConsole $dll)
    $kitSem = @{}
    if ($ehKit) {
        foreach ($bloco in $blocosDoKit) {
            $texto = LerTexto (Join-Path $kit $bloco.Arquivo)
            if ($texto.Contains($bloco.Bloco)) { $kitSem[$bloco.Arquivo] = $texto.Replace($bloco.Bloco, '') }
        }
    }
    if (-not $nossa -and -not $temPasta -and $kitSem.Count -eq 0) {
        Dizer 'O console não está instalado nesta pasta. Nada a fazer.' 'Green'
        exit 0
    }
    if ($temDll -and -not $nossa -and $temPasta) {
        Parar ('o d3d9.dll desta pasta não é o do console (outro programa o trocou depois da instalação) e eu não ' +
               'apago arquivo que não é meu. Para tirar só o que é do console, apague a pasta ConsoleWarOne à mão.')
    }
    $voltaOriginal = Test-Path -LiteralPath (Join-Path $guardados 'd3d9.dll')

    Dizer 'A remoção vai:'
    if ($nossa) { Dizer "  apagar d3d9.dll (console $(VersaoDe $dll))" }
    if ($voltaOriginal) { Dizer '  devolver o d3d9.dll que existia antes da instalação' }
    if ($temPasta) { Dizer '  apagar a pasta ConsoleWarOne (configuração, painel, dados e registro)' }
    foreach ($relativo in $kitSem.Keys) { Dizer "  tirar o bloco do console de $relativo" }
    if ($temPasta -and (Test-Path -LiteralPath $painel) -and -not $GuardarPainel) {
        Dizer '  Se você editou o painel.txt e quer guardar uma cópia, desista e rode: REMOVER.bat -GuardarPainel' 'DarkGray'
    }
    if ($Simular) { Dizer ''; Dizer 'SIMULAÇÃO: nada foi gravado.' 'Yellow'; exit 0 }
    if (JogoAberto) { Parar 'o jogo está aberto. Feche o jogo e rode de novo.' }
    Dizer ''
    if (-not (Confirmar 'Remover o console desta pasta?')) { Parar 'você desistiu.' }

    try {
        if ($GuardarPainel -and (Test-Path -LiteralPath $painel)) {
            $destino = Join-Path $Raiz 'painel_guardado.txt'
            Copy-Item -LiteralPath $painel -Destination $destino -Force
            Dizer "O seu painel foi guardado em $destino"
        }
        if ($nossa) { Remove-Item -LiteralPath $dll -Force -Confirm:$false }
        if ($voltaOriginal) { Copy-Item -LiteralPath (Join-Path $guardados 'd3d9.dll') -Destination $dll -Force }
        foreach ($relativo in $kitSem.Keys) {
            $caminho = Join-Path $kit $relativo
            GravarTexto $caminho $kitSem[$relativo]
            $antes = if ($anterior -and $anterior.kit) { $anterior.kit.$relativo } else { $null }
            if ($antes -and (Sha $caminho) -eq $antes) { Dizer "  $relativo voltou a ser idêntico ao de antes da instalação (SHA-256 conferido)" }
            elseif ($antes) { Dizer "  ${relativo}: o bloco saiu; o resto do arquivo mudou depois da instalação e foi mantido" 'Yellow' }
            if ((LerTexto $caminho).Contains($inicioDoBloco)) { Dizer "  AVISO: ainda há um bloco do console editado à mão em $relativo. Confira." 'Yellow' }
        }
        if ($temPasta) { Remove-Item -LiteralPath $pasta -Recurse -Force -Confirm:$false }
    } catch {
        Parar ("não consegui terminar a remoção: $($_.Exception.Message) Se for falta de permissão, clique com o botão " +
               'direito no REMOVER.bat e escolha Executar como administrador.') -JaMexeu
    }
    Dizer ''
    Dizer 'REMOVIDO. A pasta do jogo voltou ao que era antes do console.' 'Green'
    exit 0
}

# ================================================== INSTALAR ==================================================
if (-not (Test-Path -LiteralPath $exe)) { Parar 'não achei Game.exe na pasta escolhida.' }
$arquitetura = ArquiteturaDoExe $exe
$alvoDetectado = switch ($arquitetura) {
    'x86' { 'Legado' }
    'x64' { 'DEV20' }
    default { '' }
}
if (-not $alvoDetectado) { Parar 'Game.exe não é PE x86 ou x64 reconhecido pelo instalador.' }
if ($Alvo -ne 'Auto' -and $Alvo -ne $alvoDetectado) {
    Parar "Alvo pedido $Alvo não combina com Game.exe $arquitetura; a build detectada é $alvoDetectado."
}
$alvoFinal = $alvoDetectado
$definicaoAlvo = $Alvos.targets.$alvoFinal
if (-not $definicaoAlvo) { Parar "o manifesto não define o alvo $alvoFinal." }
$shaJogo = Sha $exe
if ($shaJogo -ne $definicaoAlvo.gameSha256.ToLowerInvariant()) {
    Parar "Game.exe é $arquitetura, mas o SHA-256 não corresponde à build $($definicaoAlvo.gameVersion)."
}
if ($definicaoAlvo.modules) {
    foreach ($modulo in $definicaoAlvo.modules.PSObject.Properties) {
        $caminhoModulo = Join-Path $bin $modulo.Name
        if (-not (Test-Path -LiteralPath $caminhoModulo)) { Parar "falta o módulo validado $($modulo.Name) para DEV20." }
        if ((Sha $caminhoModulo) -ne ([string]$modulo.Value).ToLowerInvariant()) {
            Parar "$($modulo.Name) não corresponde à build DEV20 validada."
        }
    }
}
if ($Alvo -ne 'Auto' -and $Alvo -ne $alvoFinal) { Parar 'o alvo pedido não corresponde à build detectada.' }

if ($alvoFinal -eq 'Legado') {
    $pastaAlvo = $definicaoAlvo.packageFolder
    $origemDll = Primeiro @(
        "$Raiz\arquivos\$pastaAlvo\d3d9.dll",
        "$Raiz\arquivos\d3d9.dll",
        "$Raiz\dll\saida\d3d9.dll"
    )
    $origemDados = Primeiro @(
        "$Raiz\arquivos\$pastaAlvo\ConsoleWarOne\dados.txt",
        "$Raiz\arquivos\ConsoleWarOne\dados.txt",
        "$Raiz\dll\dados\dados.txt"
    )
    $editaveis = @(
        @{ Nome = 'painel.txt'; OQueE = 'o painel'; Origem = (Primeiro @("$Raiz\arquivos\$pastaAlvo\ConsoleWarOne\painel.txt", "$Raiz\arquivos\ConsoleWarOne\painel.txt", "$Raiz\dll\dados\painel.txt")) },
        @{ Nome = 'config.txt'; OQueE = 'a configuração'; Origem = (Primeiro @("$Raiz\arquivos\$pastaAlvo\ConsoleWarOne\config.txt", "$Raiz\arquivos\ConsoleWarOne\config.txt", "$Raiz\dll\dados\config.txt")) }
    )
} else {
    $pastaAlvo = $definicaoAlvo.packageFolder
    $origemDll = Primeiro @("$Raiz\arquivos\$pastaAlvo\d3d9.dll", "$Raiz\dll\saida\DEV20-x64\d3d9.dll")
    $origemDados = Primeiro @("$Raiz\arquivos\$pastaAlvo\ConsoleWarOne\dados.txt", "$Raiz\dll\saida\DEV20-x64\ConsoleWarOne\dados.txt")
    $editaveis = @(
        @{ Nome = 'painel.txt'; OQueE = 'o painel'; Origem = (Primeiro @("$Raiz\arquivos\$pastaAlvo\ConsoleWarOne\painel.txt", "$Raiz\dll\saida\DEV20-x64\ConsoleWarOne\painel.txt")) },
        @{ Nome = 'config.txt'; OQueE = 'a configuração'; Origem = (Primeiro @("$Raiz\arquivos\$pastaAlvo\ConsoleWarOne\config.txt", "$Raiz\dll\saida\DEV20-x64\ConsoleWarOne\config.txt")) }
    )
}
if (-not $origemDll) { Parar "não achei a DLL do alvo $alvoFinal; compile e empacote esse alvo antes de instalar." }
if (-not $origemDados) { Parar "não achei dados.txt do alvo $alvoFinal." }
if (-not (EhDoConsole $origemDll)) { Parar "o arquivo $origemDll não é a DLL do console." }
$versao = VersaoDe $origemDll
if ($versao -ne $definicaoAlvo.consoleVersion) {
    Parar "a DLL encontrada é $versao, mas o manifesto espera $($definicaoAlvo.consoleVersion) para $alvoFinal."
}
$nova = Sha $origemDll

$situacao = 'nova'
if (Test-Path -LiteralPath $dll) {
    if ((Sha $dll) -eq $nova) { $situacao = 'igual' }
    elseif (EhDoConsole $dll) { $situacao = 'troca' }
    else { $situacao = 'alheia' }
}
$dadosIguais = (Test-Path -LiteralPath (Join-Path $pasta 'dados.txt')) -and ((Sha (Join-Path $pasta 'dados.txt')) -eq (Sha $origemDados))

# O painel e a configuração: o padrão novo só entra se o arquivo não existe, ou se o que está lá é o padrão de
# antes, sem edição. Um arquivo editado fica como está, e o padrão desta versão vai ao lado, para comparar.
$padroesDeAntes = @{}
if ($anterior -and $anterior.padroes) { foreach ($p in $anterior.padroes.PSObject.Properties) { $padroesDeAntes[$p.Name] = $p.Value } }
foreach ($e in $editaveis) {
    $e.Acao = 'nada'
    $e.Sha = ''
    if (-not $e.Origem) { continue }
    $e.Sha = Sha $e.Origem
    $atual = Join-Path $pasta $e.Nome
    if (-not (Test-Path -LiteralPath $atual)) { $e.Acao = 'copiar' }
    elseif ((Sha $atual) -eq $e.Sha) { $e.Acao = 'nada' }
    elseif ($padroesDeAntes[$e.Nome] -and (Sha $atual) -eq $padroesDeAntes[$e.Nome]) { $e.Acao = 'trocar' }
    else { $e.Acao = 'manter' }
}

$kitNovo = @{}
if ($ehKit) {
    foreach ($bloco in $blocosDoKit) {
        $caminho = Join-Path $kit $bloco.Arquivo
        if (@([System.IO.File]::ReadAllBytes($caminho) | Where-Object { $_ -gt 127 }).Count -gt 0) { Parar "$($bloco.Arquivo) não é mais ASCII; não mexo sem conferir à mão." }
        $texto = LerTexto $caminho
        $comBloco = ComBloco $texto $bloco
        if ($null -eq $comBloco) { Parar "não achei em $($bloco.Arquivo) a lista de pastas que ficam de fora, onde o bloco do console entra." }
        if ($comBloco -ne $texto) { $kitNovo[$bloco.Arquivo] = $comBloco }
    }
}

Dizer "Alvo detectado: $alvoFinal $arquitetura, Warface $($definicaoAlvo.gameVersion)"
Dizer "Console WarOne $versao, SHA-256 de Game.exe confirmado."
Dizer "A instalação da versão $versao vai:"
switch ($situacao) {
    'nova'   { Dizer '  copiar d3d9.dll (arquivo novo)' }
    'igual'  { Dizer '  manter o d3d9.dll (já é o desta versão)' }
    'troca'  { Dizer "  trocar o d3d9.dll do console $(VersaoDe $dll) pelo da versão $versao" }
    'alheia' { Dizer '  guardar em ConsoleWarOne\original o d3d9.dll que já existe (de outro programa) e pôr o do console' 'Yellow' }
}
Dizer $(if ($dadosIguais) { '  manter ConsoleWarOne\dados.txt (já é o desta versão)' } else { '  copiar ConsoleWarOne\dados.txt (itens, caixas e conquistas das listas de escolha)' })
foreach ($e in $editaveis) {
    switch ($e.Acao) {
        'copiar' { Dizer "  copiar ConsoleWarOne\$($e.Nome) ($($e.OQueE) padrão)" }
        'trocar' { Dizer "  trocar ConsoleWarOne\$($e.Nome) pelo padrão desta versão (o atual é o padrão antigo, sem edição)" }
        'manter' { Dizer "  manter o seu $($e.Nome), que foi editado, e deixar o padrão desta versão ao lado, em $($e.Nome -replace '\.txt$', '.padrao.txt')" }
    }
}
foreach ($relativo in $kitNovo.Keys) { Dizer "  acrescentar a $relativo o bloco que deixa a DLL e a pasta do console fora do que vai para os jogadores" }
if ($ehKit -and $kitNovo.Count -eq 0) { Dizer '  manter os roteiros do kit (o bloco do console já está neles)' }
$semMudancaNosEditaveis = @($editaveis | Where-Object { $_.Acao -ne 'nada' }).Count -eq 0
if ($situacao -eq 'igual' -and $dadosIguais -and $semMudancaNosEditaveis -and $kitNovo.Count -eq 0 -and $anterior) {
    Dizer ''; Dizer 'O console já está instalado nesta pasta, nesta versão. Nada a fazer.' 'Green'; exit 0
}
if ($Simular) { Dizer ''; Dizer 'SIMULAÇÃO: nada foi gravado.' 'Yellow'; exit 0 }
if ($situacao -ne 'igual' -and (JogoAberto)) { Parar 'o jogo está aberto. Feche o jogo e rode de novo.' }
Dizer ''
if (-not (Confirmar 'Instalar o console nesta pasta?')) { Parar 'você desistiu.' }

try {
    New-Item -ItemType Directory -Path $pasta -Force | Out-Null
    $marcasDoKit = @{}
    if ($anterior -and $anterior.kit) { foreach ($p in $anterior.kit.PSObject.Properties) { $marcasDoKit[$p.Name] = $p.Value } }
    if ($situacao -eq 'alheia') {
        New-Item -ItemType Directory -Path $guardados -Force | Out-Null
        Copy-Item -LiteralPath $dll -Destination (Join-Path $guardados 'd3d9.dll') -Force
        if ((Sha (Join-Path $guardados 'd3d9.dll')) -ne (Sha $dll)) { Parar 'a cópia do d3d9.dll que já existia não conferiu.' -JaMexeu }
    }
    Copy-Item -LiteralPath $origemDados -Destination (Join-Path $pasta 'dados.txt') -Force
    $padroes = [ordered]@{}
    foreach ($e in $editaveis) {
        if (-not $e.Origem) { continue }
        $padroes[$e.Nome] = $e.Sha
        $padraoAoLado = Join-Path $pasta ($e.Nome -replace '\.txt$', '.padrao.txt')
        if ($e.Acao -eq 'copiar' -or $e.Acao -eq 'trocar') { Copy-Item -LiteralPath $e.Origem -Destination (Join-Path $pasta $e.Nome) -Force }
        if ($e.Acao -eq 'manter') { Copy-Item -LiteralPath $e.Origem -Destination $padraoAoLado -Force }
        elseif (Test-Path -LiteralPath $padraoAoLado) { Remove-Item -LiteralPath $padraoAoLado -Force -Confirm:$false }
    }
    foreach ($relativo in $kitNovo.Keys) {
        $caminho = Join-Path $kit $relativo
        if (-not $marcasDoKit.ContainsKey($relativo)) { $marcasDoKit[$relativo] = Sha $caminho }
        GravarTexto $caminho $kitNovo[$relativo]
    }
    if ($situacao -ne 'igual') { Copy-Item -LiteralPath $origemDll -Destination $dll -Force }
    if ((Sha $dll) -ne $nova) { Parar 'a DLL copiada não conferiu com a do pacote. Rode o REMOVER.bat e tente de novo.' -JaMexeu }

    $ficha = [ordered]@{
        produto       = $Produto
        alvo          = $alvoFinal
        versao        = $versao
        versao_jogo   = [string]$definicaoAlvo.gameVersion
        game_sha256   = $shaJogo
        instalado_em  = (Get-Date -Format 'yyyy-MM-dd HH:mm:ss')
        dll_sha256    = $nova
        dados_sha256  = (Sha $origemDados)
        padroes       = $padroes
        havia_d3d9    = (Test-Path -LiteralPath (Join-Path $guardados 'd3d9.dll'))
        kit           = $marcasDoKit
    }
    [System.IO.File]::WriteAllText($registro, ($ficha | ConvertTo-Json -Depth 5), (New-Object System.Text.UTF8Encoding($false)))
} catch {
    Parar ("não consegui terminar a instalação: $($_.Exception.Message) Se for falta de permissão, clique com o botão " +
           'direito no INSTALAR.bat e escolha Executar como administrador. Para desfazer o que entrou, rode o REMOVER.bat.') -JaMexeu
}

Dizer ''
Dizer "INSTALADO: Console WarOne $versao. Vale na próxima vez que o jogo abrir." 'Green'
Dizer 'No jogo, abra e feche com a tecla das aspas (embaixo do Esc) ou com F1.'
Dizer 'O console só liga quando o jogo é aberto com uma conta da equipe; nas outras contas ele fica desligado.'
exit 0
