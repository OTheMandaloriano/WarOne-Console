# Monta o pacote de versão do Console WarOne: a pasta que a equipe extrai para instalar.
#
#   powershell -File ferramentas\empacotar.ps1
#
# O pacote sai em pacotes\Console-WarOne-<versão>.zip, com o SHA-256 ao lado. Dentro dele:
#
#   INSTALAR.bat, REMOVER.bat, LEIA-ME.txt
#   instalador\Instalar-Console.ps1
#   arquivos\d3d9.dll
#   arquivos\ConsoleWarOne\dados.txt, painel.txt, config.txt
#   licencas\console-warone.txt, dear-imgui.txt
#
# A versão vem das propriedades do d3d9.dll compilado (que vêm de dll\src\versao.h). Antes de montar, confere
# que a DLL é mais nova que o código, que os arquivos de dados são os que a DLL cria e que a DLL não carrega
# nenhum dado desta máquina. Rode antes dll\testes\rodar_teste.ps1.
$ErrorActionPreference = 'Stop'
$raiz = Split-Path -Parent $PSScriptRoot
$dll = "$raiz\dll\saida\d3d9.dll"

function Parar($texto) { Write-Host "PARADO: $texto" -ForegroundColor Red; exit 1 }

if (-not (Test-Path -LiteralPath $dll)) { Parar 'falta dll\saida\d3d9.dll. Rode dll\testes\rodar_teste.ps1.' }
$info = [System.Diagnostics.FileVersionInfo]::GetVersionInfo($dll)
if ($info.ProductName -ne 'Console WarOne') { Parar 'o d3d9.dll de dll\saida não é o do console.' }
$versao = $info.ProductVersion

# A DLL tem de ser mais nova que todo o código dela.
$fonteMaisNova = Get-ChildItem -LiteralPath "$raiz\dll\src" -File | Sort-Object LastWriteTime -Descending | Select-Object -First 1
if ($fonteMaisNova.LastWriteTime -gt (Get-Item -LiteralPath $dll).LastWriteTime) {
    Parar "o código mudou depois da compilação ($($fonteMaisNova.Name)). Rode dll\testes\rodar_teste.ps1."
}

# O painel e a configuração do pacote têm de ser os que esta DLL cria (o teste da DLL deixa os dois iguais).
foreach ($nome in @('painel.txt', 'config.txt')) {
    $criado = "$raiz\dll\saida\ConsoleWarOne\$nome"
    $guardado = "$raiz\dll\dados\$nome"
    if (-not (Test-Path -LiteralPath $guardado)) { Parar "falta dll\dados\$nome. Rode dll\testes\rodar_teste.ps1." }
    if ((Test-Path -LiteralPath $criado) -and (Get-FileHash $criado).Hash -ne (Get-FileHash $guardado).Hash) {
        Parar "dll\dados\$nome não é o que esta DLL cria. Rode dll\testes\rodar_teste.ps1."
    }
}
if (-not (Test-Path -LiteralPath "$raiz\dll\dados\dados.txt")) { Parar 'falta dll\dados\dados.txt.' }

# A DLL vai para outras máquinas: não pode carregar o usuário, o nome desta máquina nem caminho de pasta de usuário.
$bytes = [System.IO.File]::ReadAllBytes($dll)
$comoTexto = [System.Text.Encoding]::GetEncoding(28591).GetString($bytes)
$largo = [System.Text.Encoding]::Unicode.GetString($bytes)
$proibidos = @($env:USERNAME, $env:COMPUTERNAME, ':\Users\') | Where-Object { $_ -and $_.Length -ge 4 }
foreach ($termo in $proibidos) {
    if ($comoTexto.IndexOf($termo, [System.StringComparison]::OrdinalIgnoreCase) -ge 0 -or
        $largo.IndexOf($termo, [System.StringComparison]::OrdinalIgnoreCase) -ge 0) {
        Parar 'o d3d9.dll carrega um dado desta máquina (usuário, nome da máquina ou caminho de pasta de usuário). Não empacotei.'
    }
}

$nome = "Console-WarOne-$versao"
$pacotes = "$raiz\pacotes"
$palco = "$pacotes\$nome"
if (Test-Path -LiteralPath $palco) { Remove-Item -LiteralPath $palco -Recurse -Force -Confirm:$false }
New-Item -ItemType Directory -Path "$palco\instalador", "$palco\arquivos\ConsoleWarOne", "$palco\licencas" -Force | Out-Null

Copy-Item -LiteralPath "$raiz\INSTALAR.bat", "$raiz\REMOVER.bat" -Destination $palco
Copy-Item -LiteralPath "$raiz\instalador\LEIA-ME.txt" -Destination $palco
Copy-Item -LiteralPath "$raiz\instalador\Instalar-Console.ps1" -Destination "$palco\instalador"
Copy-Item -LiteralPath $dll -Destination "$palco\arquivos"
foreach ($arquivo in @('dados.txt', 'painel.txt', 'config.txt')) {
    Copy-Item -LiteralPath "$raiz\dll\dados\$arquivo" -Destination "$palco\arquivos\ConsoleWarOne"
}
Copy-Item -LiteralPath "$raiz\LICENSE" -Destination "$palco\licencas\console-warone.txt"
Copy-Item -LiteralPath "$raiz\dll\terceiros\imgui\LICENSE.txt" -Destination "$palco\licencas\dear-imgui.txt"

$zip = "$pacotes\$nome.zip"
if (Test-Path -LiteralPath $zip) { Remove-Item -LiteralPath $zip -Force -Confirm:$false }
Compress-Archive -Path $palco -DestinationPath $zip -CompressionLevel Optimal
Remove-Item -LiteralPath $palco -Recurse -Force -Confirm:$false

$sha = (Get-FileHash -LiteralPath $zip -Algorithm SHA256).Hash.ToLowerInvariant()
[System.IO.File]::WriteAllText("$pacotes\$nome.sha256.txt", "$sha  $nome.zip`r`n", (New-Object System.Text.UTF8Encoding($false)))

Write-Host ''
Write-Host "PACOTE: pacotes\$nome.zip" -ForegroundColor Green
Write-Host ("  tamanho: {0:N0} KB" -f ((Get-Item -LiteralPath $zip).Length / 1KB))
Write-Host "  SHA-256: $sha"
Write-Host "  DLL:     Console WarOne $versao, $((Get-FileHash -LiteralPath $dll -Algorithm SHA256).Hash.ToLowerInvariant())"
exit 0
