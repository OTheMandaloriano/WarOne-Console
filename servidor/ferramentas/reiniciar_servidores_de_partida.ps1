# Reinicia os servidores de partida que estão rodando, cada um com os MESMOS argumentos com que foi iniciado.
# Serve depois de reiniciar os Masterservers (um servidor de partida pode não se registrar de novo sozinho)
# e depois de mudar o admin_ponte.lua.
#
#   powershell -File reiniciar_servidores_de_partida.ps1              só mostra o que faria
#   powershell -File reiniciar_servidores_de_partida.ps1 -Aplicar     reinicia
#
# Não mostra a linha de comando de nenhum processo. Recusa se houver jogo aberto, a não ser com -ComJogoAberto
# (uma partida em andamento cai).
param(
    [switch]$Aplicar,
    [switch]$ComJogoAberto
)

$ErrorActionPreference = 'Stop'
$todos = Get-CimInstance Win32_Process
$servidores = @()
foreach ($p in $todos) {
    if ($p.Name -ne 'DedicatedServer.exe' -or -not $p.CommandLine) { continue }
    if ($p.CommandLine -match 'DedicatedServer\.exe"?\s+(.*)$') {
        $argumentos = $Matches[1].Trim()
        $porta = if ($argumentos -match '\+sv_port\s+(\d+)') { $Matches[1] } else { '?' }
        $recurso = if ($argumentos -match '\+online_masterserver_resource\s+(\S+)') { $Matches[1] } else { '?' }
        $servidores += [pscustomobject]@{
            Id         = $p.ProcessId
            Exe        = $p.ExecutablePath
            Pasta      = Split-Path $p.ExecutablePath
            Argumentos = $argumentos
            Porta      = $porta
            Recurso    = $recurso
        }
    }
}

if (-not $servidores) {
    Write-Output 'Nenhum servidor de partida em execução. Nada a fazer.'
    exit 0
}

$idsDeLancador = @($servidores | ForEach-Object { $_.Id })
$jogos = @($todos | Where-Object { $_.Name -eq 'Game.exe' -and ($idsDeLancador -notcontains $_.ParentProcessId) })

Write-Output ("Servidores de partida em execução: " + $servidores.Count)
foreach ($s in $servidores) {
    Write-Output ("  porta {0,-6} canal {1,-18} processo {2}" -f $s.Porta, $s.Recurso, $s.Id)
}
Write-Output ("Jogos abertos nesta máquina: " + $jogos.Count)

if ($jogos.Count -gt 0 -and -not $ComJogoAberto) {
    Write-Output 'PARADO: há jogo aberto. Feche o jogo antes, ou use -ComJogoAberto.'
    exit 2
}

if (-not $Aplicar) {
    Write-Output 'SIMULAÇÃO: nada foi reiniciado. Para reiniciar, rode de novo com -Aplicar.'
    exit 0
}

foreach ($s in $servidores) {
    # o jogo roda como filho do lançador: sai primeiro o filho, depois o lançador
    $filhos = @($todos | Where-Object { $_.ParentProcessId -eq $s.Id })
    foreach ($f in $filhos) {
        try { Stop-Process -Id $f.ProcessId -Force -Confirm:$false -ErrorAction Stop } catch {}
    }
    try { Stop-Process -Id $s.Id -Force -Confirm:$false -ErrorAction Stop } catch {}
}
Start-Sleep -Seconds 3

foreach ($s in $servidores) {
    Start-Process -FilePath $s.Exe -ArgumentList $s.Argumentos -WorkingDirectory $s.Pasta -WindowStyle Minimized
    Start-Sleep -Seconds 4
}

Start-Sleep -Seconds 6
$agora = Get-CimInstance Win32_Process
foreach ($s in $servidores) {
    $lancador = @($agora | Where-Object { $_.Name -eq 'DedicatedServer.exe' -and $_.CommandLine -match ('\+sv_port\s+' + $s.Porta + '\b') })
    $jogo = @($agora | Where-Object { $_.Name -eq 'Game.exe' -and ($lancador | ForEach-Object { $_.ProcessId }) -contains $_.ParentProcessId })
    Write-Output ("  porta {0,-6} canal {1,-18} lançador {2} | jogo {3}" -f $s.Porta, $s.Recurso, $(if ($lancador.Count -eq 1) { 'no ar' } else { 'NÃO SUBIU' }), $(if ($jogo.Count -eq 1) { 'no ar' } else { 'ainda não (' + $jogo.Count + ')' }))
}
Write-Output 'REINICIADOS.'
