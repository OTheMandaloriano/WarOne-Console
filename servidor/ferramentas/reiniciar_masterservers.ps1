# Reinicia os Masterservers que estão rodando, cada um com os MESMOS argumentos com que foi iniciado.
# Serve para fazer valer uma mudança nos arquivos do emulador sem derrubar o resto (banco, XMPP, servidores
# de partida). Os servidores de partida se registram de novo sozinhos, de tempos em tempos.
#
#   powershell -File reiniciar_masterservers.ps1 -Kit "<kit>"              só mostra o que faria
#   powershell -File reiniciar_masterservers.ps1 -Kit "<kit>" -Aplicar     reinicia
#
# Não mostra a linha de comando de nenhum processo. Recusa se houver jogo aberto, a não ser com -ComJogoAberto
# (quem está conectado cai e o que não foi salvo no último minuto se perde).
param(
    [string]$Kit = $env:WARONE_LEGACY_KIT,
    [switch]$Aplicar,
    [switch]$ComJogoAberto
)

$ErrorActionPreference = 'Stop'
if (-not $Kit) { throw 'Informe -Kit ou defina WARONE_LEGACY_KIT.' }
$pastaMaster = Join-Path $Kit 'IgEmulator\Masterserver'
$pastaLogs = Join-Path $Kit '_logs'
$carimbo = Get-Date -Format 'yyyyMMdd-HHmm'

$todos = Get-CimInstance Win32_Process
$masters = @()
foreach ($p in $todos) {
    if ($p.Name -ne 'node.exe' -or -not $p.CommandLine) { continue }
    if ($p.CommandLine -match 'index\.js\s+(.*\bresource=(\S+).*)$') {
        $masters += [pscustomobject]@{
            Id         = $p.ProcessId
            Exe        = $p.ExecutablePath
            Argumentos = $Matches[1].Trim()
            Recurso    = $Matches[2]
            Nome       = 'ms_' + ($Matches[2] -replace '_\d+$', '')
            PaiId      = $p.ParentProcessId
        }
    }
}

if (-not $masters) {
    Write-Output 'Nenhum Masterserver em execução. Nada a fazer.'
    exit 0
}

# Jogo aberto = Game.exe que não é filho de um DedicatedServer.exe
$idsDeLancador = @($todos | Where-Object { $_.Name -eq 'DedicatedServer.exe' } | ForEach-Object { $_.ProcessId })
$jogos = @($todos | Where-Object { $_.Name -eq 'Game.exe' -and ($idsDeLancador -notcontains $_.ParentProcessId) })

Write-Output ("Masterservers em execução: " + $masters.Count)
foreach ($m in $masters) {
    Write-Output ("  {0,-22} processo {1,-6} registro {2}.log" -f $m.Recurso, $m.Id, $m.Nome)
}
Write-Output ("Jogos abertos nesta máquina: " + $jogos.Count)

if ($jogos.Count -gt 0 -and -not $ComJogoAberto) {
    Write-Output 'PARADO: há jogo aberto. Feche o jogo e espere 75 segundos (o perfil é gravado a cada minuto), ou use -ComJogoAberto.'
    exit 2
}

if (-not $Aplicar) {
    Write-Output 'SIMULAÇÃO: nada foi reiniciado. Para reiniciar, rode de novo com -Aplicar.'
    exit 0
}

foreach ($m in $masters) {
    # O Masterserver pode ter sido iniciado por um cmd que segura o redirecionamento do registro: ele sai junto.
    Stop-Process -Id $m.Id -Force -Confirm:$false
    $pai = $todos | Where-Object { $_.ProcessId -eq $m.PaiId -and $_.Name -eq 'cmd.exe' }
    if ($pai) {
        try { Stop-Process -Id $pai.ProcessId -Force -Confirm:$false -ErrorAction Stop } catch {}
    }
}
Start-Sleep -Seconds 2

foreach ($m in $masters) {
    $registro = Join-Path $pastaLogs ($m.Nome + '.log')
    $erros = Join-Path $pastaLogs ($m.Nome + '.err')
    if ((Test-Path $registro) -and (Get-Item $registro).Length -gt 0) {
        Move-Item $registro (Join-Path $pastaLogs ($m.Nome + '.ate-' + $carimbo + '.log')) -Force
    }
    $linha = '/c ""{0}" index.js {1} > "{2}" 2> "{3}""' -f $m.Exe, $m.Argumentos, $registro, $erros
    Start-Process -FilePath 'cmd.exe' -ArgumentList $linha -WorkingDirectory $pastaMaster -WindowStyle Hidden
    Start-Sleep -Milliseconds 700
}

Start-Sleep -Seconds 8
$agora = Get-CimInstance Win32_Process -Filter "Name='node.exe'"
foreach ($m in $masters) {
    $vivo = @($agora | Where-Object { $_.CommandLine -match ('\bresource=' + [regex]::Escape($m.Recurso) + '\b') })
    $registro = Join-Path $pastaLogs ($m.Nome + '.log')
    $tamanho = if (Test-Path $registro) { (Get-Item $registro).Length } else { 0 }
    $erro = Join-Path $pastaLogs ($m.Nome + '.err')
    $tamanhoErro = if (Test-Path $erro) { (Get-Item $erro).Length } else { 0 }
    Write-Output ("  {0,-22} {1} | registro {2} bytes | erros {3} bytes" -f $m.Recurso, $(if ($vivo.Count -eq 1) { 'no ar' } else { 'NÃO SUBIU (' + $vivo.Count + ')' }), $tamanho, $tamanhoErro)
}
Write-Output 'REINICIADOS.'
