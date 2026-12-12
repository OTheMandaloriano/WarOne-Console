# Monta um pacote universal: o instalador escolhe o alvo pela arquitetura e pelo hash do Game.exe.
# A DLL do jogo e as imagens extraídas do GameData.pak não entram no histórico do Git.
[CmdletBinding()]
param([string]$PastaSaida = '')

$ErrorActionPreference = 'Stop'
$raiz = Split-Path -Parent $PSScriptRoot
$manifestoPath = Join-Path $raiz 'instalador\alvos.json'
if (-not (Test-Path -LiteralPath $manifestoPath)) { throw 'Falta instalador\alvos.json.' }
$manifesto = Get-Content -LiteralPath $manifestoPath -Raw -Encoding UTF8 | ConvertFrom-Json
$pacotes = if ($PastaSaida) { [System.IO.Path]::GetFullPath($PastaSaida) } else { Join-Path $raiz 'pacotes' }

function Parar([string]$texto) { throw "PACOTE NÃO GERADO: $texto" }
function Sha([string]$caminho) { (Get-FileHash -LiteralPath $caminho -Algorithm SHA256).Hash.ToLowerInvariant() }

function ArquiteturaDoPe([string]$caminho) {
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

function ConferirDll([string]$alvo, [string]$caminho, [string]$arquitetura, [string]$versao) {
    if (-not (Test-Path -LiteralPath $caminho)) { Parar "falta a DLL $alvo em $caminho; compile esse alvo primeiro." }
    $info = [System.Diagnostics.FileVersionInfo]::GetVersionInfo($caminho)
    if ($info.ProductName -ne 'Console WarOne') { Parar "a DLL $alvo não se identifica como Console WarOne." }
    if ([string]$info.ProductVersion -ne $versao) { Parar "versão da DLL ${alvo}: $($info.ProductVersion), manifesto: $versao." }
    if ((ArquiteturaDoPe $caminho) -ne $arquitetura) { Parar "a arquitetura da DLL $alvo não é $arquitetura." }
    $dllTime = (Get-Item -LiteralPath $caminho).LastWriteTime
    $fontes = Get-ChildItem -LiteralPath (Join-Path $raiz 'dll\src') -File -Recurse
    $fonteNova = $fontes | Where-Object LastWriteTime -gt $dllTime | Select-Object -First 1
    if ($fonteNova) { Parar "$($fonteNova.Name) mudou depois da DLL $alvo; recompile os dois alvos." }
    return $info
}

$dllLegado = Join-Path $raiz 'dll\saida\d3d9.dll'
$dadosLegado = Join-Path $raiz 'dll\dados'
$pastaDev20 = Join-Path $raiz 'dll\saida\DEV20-x64\ConsoleWarOne'
$dllDev20 = Join-Path $raiz 'dll\saida\DEV20-x64\d3d9.dll'

$infoLegado = ConferirDll 'Legado x86' $dllLegado 'x86' $manifesto.targets.Legado.consoleVersion
$infoDev20 = ConferirDll 'DEV20 x64' $dllDev20 'x64' $manifesto.targets.DEV20.consoleVersion

foreach ($nome in @('dados.txt', 'painel.txt', 'config.txt')) {
    $legado = Join-Path $dadosLegado $nome
    $dev20 = Join-Path $pastaDev20 $nome
    if (-not (Test-Path -LiteralPath $legado)) { Parar "falta dll\dados\$nome do alvo Legado." }
    if (-not (Test-Path -LiteralPath $dev20)) { Parar "falta dll\saida\DEV20-x64\ConsoleWarOne\$nome." }
}

foreach ($alvo in @(
    @{ Nome = 'Legado'; Dll = $dllLegado },
    @{ Nome = 'DEV20'; Dll = $dllDev20 }
)) {
    $bytes = [System.IO.File]::ReadAllBytes($alvo.Dll)
    $comoTexto = [System.Text.Encoding]::GetEncoding(28591).GetString($bytes)
    $largo = [System.Text.Encoding]::Unicode.GetString($bytes)
    $proibidos = @($env:USERNAME, $env:COMPUTERNAME, ':\Users\') | Where-Object { $_ -and $_.Length -ge 4 }
    foreach ($termo in $proibidos) {
        if ($comoTexto.IndexOf($termo, [System.StringComparison]::OrdinalIgnoreCase) -ge 0 -or
            $largo.IndexOf($termo, [System.StringComparison]::OrdinalIgnoreCase) -ge 0) {
            Parar "a DLL $($alvo.Nome) contém um dado desta máquina; não empacotei."
        }
    }
}

New-Item -ItemType Directory -Path $pacotes -Force | Out-Null
$pacotes = (Resolve-Path -LiteralPath $pacotes).Path.TrimEnd('\')
$nome = "Console-WarOne-$($manifesto.packageVersion)"
$zip = Join-Path $pacotes "$nome.zip"
$shaPath = Join-Path $pacotes "$nome.sha256.txt"
if (Test-Path -LiteralPath $zip) { Parar "já existe $zip; arquive-o antes de gerar outro pacote com a mesma versão." }
if (Test-Path -LiteralPath $shaPath) { Parar "já existe $shaPath; arquive-o antes de gerar outro pacote com a mesma versão." }

$stage = Join-Path $pacotes ('.stage-' + [System.Guid]::NewGuid().ToString('N'))
$stageCompleto = [System.IO.Path]::GetFullPath($stage)
if (-not $stageCompleto.StartsWith($pacotes + '\', [System.StringComparison]::OrdinalIgnoreCase)) {
    Parar 'a pasta temporária saiu do diretório de pacotes.'
}
try {
    $legadoPackage = Join-Path $stage 'arquivos\legado-x86'
    $dev20Package = Join-Path $stage 'arquivos\dev20-x64'
    $pastasDoPacote = @(
        (Join-Path $stage 'instalador'),
        (Join-Path $legadoPackage 'ConsoleWarOne'),
        (Join-Path $dev20Package 'ConsoleWarOne'),
        (Join-Path $stage 'licencas')
    )
    New-Item -ItemType Directory -Path $pastasDoPacote -Force | Out-Null

    Copy-Item -LiteralPath (Join-Path $raiz 'INSTALAR.bat'), (Join-Path $raiz 'REMOVER.bat') -Destination $stage
    Copy-Item -LiteralPath (Join-Path $raiz 'instalador\Instalar-Console.ps1') -Destination (Join-Path $stage 'instalador')
    Copy-Item -LiteralPath $manifestoPath -Destination (Join-Path $stage 'instalador\alvos.json')
    Copy-Item -LiteralPath $dllLegado -Destination (Join-Path $legadoPackage 'd3d9.dll')
    Copy-Item -LiteralPath $dllDev20 -Destination (Join-Path $dev20Package 'd3d9.dll')
    foreach ($nomeArquivo in @('dados.txt', 'painel.txt', 'config.txt')) {
        Copy-Item -LiteralPath (Join-Path $dadosLegado $nomeArquivo) -Destination (Join-Path $legadoPackage "ConsoleWarOne\$nomeArquivo")
        Copy-Item -LiteralPath (Join-Path $pastaDev20 $nomeArquivo) -Destination (Join-Path $dev20Package "ConsoleWarOne\$nomeArquivo")
    }
    Copy-Item -LiteralPath (Join-Path $raiz 'instalador\LEIA-ME.txt') -Destination $stage
    Copy-Item -LiteralPath (Join-Path $raiz 'LICENSE') -Destination (Join-Path $stage 'licencas\console-warone.txt')
    Copy-Item -LiteralPath (Join-Path $raiz 'dll\terceiros\imgui\LICENSE.txt') -Destination (Join-Path $stage 'licencas\dear-imgui.txt')
    Copy-Item -LiteralPath (Join-Path $raiz 'dll\terceiros\fontawesome\LICENSE.txt') -Destination (Join-Path $stage 'licencas\font-awesome.txt')

    $versoes = [ordered]@{
        produto = 'Console WarOne'
        pacote = $manifesto.packageVersion
        alvos = [ordered]@{
            Legado = [ordered]@{ console = [string]$infoLegado.ProductVersion; jogo = [string]$manifesto.targets.Legado.gameVersion; arquitetura = 'x86' }
            DEV20 = [ordered]@{ console = [string]$infoDev20.ProductVersion; jogo = [string]$manifesto.targets.DEV20.gameVersion; arquitetura = 'x64' }
        }
    }
    [System.IO.File]::WriteAllText((Join-Path $stage 'versoes.json'), ($versoes | ConvertTo-Json -Depth 6), (New-Object System.Text.UTF8Encoding($false)))
    Compress-Archive -Path (Join-Path $stage '*') -DestinationPath $zip -CompressionLevel Optimal
    $sha = Sha $zip
    [System.IO.File]::WriteAllText($shaPath, "$sha  $nome.zip`r`n", (New-Object System.Text.UTF8Encoding($false)))

    Write-Host "PACOTE: pacotes\$nome.zip" -ForegroundColor Green
    Write-Host ("  tamanho: {0:N0} KB" -f ((Get-Item -LiteralPath $zip).Length / 1KB))
    Write-Host "  SHA-256: $sha"
    Write-Host "  V1:     Console WarOne $($infoLegado.ProductVersion), x86"
    Write-Host "  DEV20:  Console WarOne $($infoDev20.ProductVersion), x64"
} finally {
    if (Test-Path -LiteralPath $stage) {
        $limpar = [System.IO.Path]::GetFullPath($stage)
        if ($limpar.StartsWith($pacotes + '\.stage-', [System.StringComparison]::OrdinalIgnoreCase)) {
            Remove-Item -LiteralPath $stage -Recurse -Force -Confirm:$false
        }
    }
}
