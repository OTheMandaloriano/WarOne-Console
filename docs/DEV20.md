# Cliente DEV20 x64

O instalador universal detecta V1 x86 ou DEV20 x64 pela identidade do `Game.exe`. A escolha explícita usa `-Alvo Legado` ou `-Alvo DEV20`; cada alvo só instala na pasta com arquitetura e hashes correspondentes.

Este alvo é separado do cliente legado de 2015. Ele compila uma DLL x64 para `GameClient\Bin64\Game.exe` e mantém a implementação antiga em `dll\compilar.bat`.

## Identidade validada

| Módulo | Versão | Tamanho da imagem | SHA-256 |
|---|---|---:|---|
| `Game.exe` | `1.22400.5519.45100` | `0x4D000` | `5359D542CB587F3F177F8C2EB4C5C0F44A36E93C3D8D90E74426988962102507` |
| `CrySystem.dll` | `1.22400.5519.45100` | `0xD90000` | `97E9A829C17B2B2CA11B92424FF643CE9A050D4E1A7687BE990441E1D6E7CC01` |
| `CryGame.dll` | `1.22400.5519.45100` | `0xF16000` | `3692C3D0F928B96F9107041EF160D67D5EC7D10CD7CEB91B3BFDF731FF663852` |
| `CryOnline.dll` | `1.0.0.1` | `0x162000` | `21269613210714CE2AADB75A01CA89AE44A525003C7A11435198152864B98704` |

O resolver compara PE x64, tamanho de imagem e hash dos arquivos. Em `CrySystem.dll`, confere ainda as assinaturas e os slots usados de `IConsole`; RVAs ficam em `dll\src\dev20_build.h`. Não são VAs de runtime.

## Console e painel

- O proxy x64 encaminha os exports restantes ao `d3d9.dll` do Windows e acompanha as interfaces D3D9/D3D9Ex que o jogo cria.
- O proxy só ativa no hash/build DEV20 e não em processos `-server`/`-dedicated`; não depende de `-uid` na linha de comando. O Masterserver continua autorizando `admin_cmd`.
- Antes de instalar hooks, o proxy se fixa até o fim do processo; isso mantém válidas as vtables e o callback admin que apontam para a DLL.
- `Present`, `Reset`, `PresentEx` e `ResetEx` são interceptados nas tabelas COM. A cópia preserva a contagem pública e percorre regiões adjacentes da mesma alocação, até 2.048 entradas executáveis, para manter métodos privados. O tamanho exato do tail continua desconhecido; cada hook registra se a instalação teve sucesso. O alvo antigo de 320 entradas e o assembly x86 não são usados.
- A aba Variáveis tem duas vistas pesquisáveis: CVars atuais, enumeradas por `IConsole::VisitVariables`, e nomes da árvore atual do `IConsole`. `?texto` pesquisa nomes no WarOne; selecione um nome e peça **Ajuda nativa**, ou digite `nome ?`, para executar a consulta pela IConsole e exibir a saída capturada pelo `IOutputPrintSink` na aba Console.
- O painel padrão tem 13 grupos e 118 controles, busca por rótulo/nome/comando e marca os candidatos não confirmados. `g_cheats` encaminhado ao dedicado não é um comando para desligar o anti-cheat; a DLL preserva as proteções `CHEAT` do jogo.
- A aba Cheats reúne as ações curadas e as CVars marcadas `CHEAT`; a Árvore do console expõe os nomes dinâmicos do `IConsole`. Os toasts dizem “enviado” e mostram a ação, sem afirmar sucesso antes da resposta/readback.
- O atalho padrão do WarOne é aspas/Ё e F1; F2/F3 não são atalhos do overlay. A origem de possíveis conflitos de F1 não foi encontrada nos PAKs ou em `online.cfg`. A WndProc consome as mensagens configuradas e agora também reserva essas teclas em `WM_INPUT`. O caminho `GetAsyncKeyState` ainda não é filtrado e DirectInput não está confirmado porque `DINPUT.dll` não carregou.
- O render D3D9, o WndProc ImGui e o ciclo `Reset` usam uma seção crítica recursiva compartilhada. Um erro SEH no overlay registra endereço e thread, desativa novos frames do overlay e deixa o Game seguir.
- O monitor distingue RAM física livre (`ullAvailPhys`) da margem de commit (`ullAvailPageFile`). `aviso_de_memoria` compara a margem de commit, não a RAM física; um valor baixo nessa métrica pode impedir novas alocações.
- A leitura e a execução usam `ICVar::GetString` e `IConsole::ExecuteString`; as mensagens síncronas do motor são capturadas por `IConsole::AddOutputPrintSink`. O WarOne usa execução silenciosa para não ecoar a linha na console nativa. O jogo mantém suas próprias regras, inclusive a proteção `CHEAT`.
- As listas de itens, caixas e conquistas são geradas do `XmppServer`, dos XMLs DEV20 e de `Portuguese.pak`; a busca pelo nome interno continua disponível quando o jogo não tem tradução.


## Diagnóstico de encerramentos

Em 2026-12-12, o WER registrou crashes distintos: `0xc0000409` em `ucrtbase.dll` após uma gravação de `cl_hack_recoil`, e `0xc0000005` em `cryaction.dll+0x5c4b8` durante a entrada em `bw_hideout`, com leitura de `0x10`. A desmontagem do segundo endereço mostra uma leitura em `[rdx+0x10]`, compatível com ponteiro base nulo. Isso identifica a falha imediata, mas não o objeto nem o chamador.

No crash de 11:22, havia 1,6 GB de RAM física livre e o `Game.exe` usava 1,5 GB de commit, sem evidência de esgotamento de memória. Antes do erro, o jogo mostrou `no_masterserver`, recusou `cl_ds_command g_cheats 1/0` por falta de dedicado e iniciou o mapa local. O relatório WER arquivado não reteve dump nem pilha. A DLL proxy D3D9 estava carregada, mas os registros não provam que ela causou a falha.

## Comandos administrativos
O inventário completo das funções do painel, comandos administrativos, presets testmode e candidatos de CVars dos PAKs está no [catálogo da build DEV20](../catalogos/dev20/1.22400.5519.45100/catalogo.md). Ele separa nomes estáticos dos registros runtime; use a Árvore do console para a lista ativa da sessão.


O cliente usa o handler XMPP `admin_cmd` de `CryGame.dll`; o servidor continua decidindo o acesso. O dispatcher ativo é `XmppServer\Masterserver\modules\admin_cmd.js`.

| Comandos | Estado no backend ativo |
|---|---|
| `help`, `item`, `giveitem`, `caixas`, `premios`, `chances`, `findachievements`, `giveachievement`, `online`, `kick`, `ban`, `king` | Implementados no Masterserver |
| `observer`, `funmap` | Usam os protocolos nativos da sala e mantêm as validações de líder e estado da partida |
| `screen` | Envia pedido ao servidor dedicado; o XmppServer não armazena nem devolve a imagem |
| `test1` | Comando legado: tenta enviar `rg01_shop` e `rg01_zsd01_shop` ao perfil administrador; responde antes da confirmação da notificação |
| `tu` | Na sala atual, marca o perfil administrador como não pronto e incrementa a revisão da sala |
| `pausar`, `soltar` | `admin_cmd.js` grava pedidos para `admin_ponte.lua`; o Lua só aceita `sys_AI 0/1`, confirma o valor e libera a IA quando a missão muda. O instalador DEV20 mantém o bootstrap compilado: altera a constante `scripts/Tweaks.lua` do PAK para `scripts/WarOneTweaks.lua`; o wrapper carrega o Tweaks original e a ponte. |

Para simular a implantação, rode `python servidor\instalar_ponte_dev20.py --workspace <workspace>`. Use `--aplicar` para gravar com backup, ou `--remover --backup <pasta>` para restaurar. O workspace contém GameClient e XmppServer; a instalação recusa substituir arquivos se Game.exe ou DedicatedServer.exe mantiverem o PAK aberto.

Os PAKs contêm nomes de CVar e `cl_ds_command` em presets de testmode, não prova de registro no cliente de produção. Na captura de runtime enviada en una prueba, `?hack` lista `cl_hack_sway` (não `cl_hack_sway_h`) e `g_hack_magnet_offset` aparece em 10; o painel agora oferece o nome observado, mantém o antigo como candidato e inclui 4 e 10 para a distância. A busca textual não encontrou binds F1/F2/F3 nos PAKs/configs consultados. A câmera em F1 segue sem origem identificada. `r_GetScreenShot` segue candidato sem confirmação runtime. `test1` e `tu` agora aparecem no painel e em `/remote help`.

O mapa `XmppServer\Masterserver\scripts\admin_nomes_dev20.json` é gerado junto do pacote para evitar varrer o PAK e milhares de XMLs dentro do loop do Masterserver.

## Compilar e empacotar

Compile V1 e DEV20 antes de empacotar. `ferramentas/empacotar.ps1` monta o pacote universal `2.0.0-rc.3` com as duas DLLs separadas; `imagens.bin` e PAKs permanecem locais e não entram no ZIP.

No PowerShell:

```powershell
.\dll\compilar.bat
.\dll\compilar-dev20.bat "<workspace>"
powershell -File .\ferramentas\empacotar.ps1
```

O resultado fica em `dll\saida\DEV20-x64\`: `d3d9.dll`, `ConsoleWarOne` com `dados.txt`, `painel.txt`, `config.txt` e `imagens.bin`, e `Servidor\AdminPonte` com `admin_ponte.lua`, `admin_ponte.js` e `WarOneTweaks.lua`. `GameData.pak` e `GameScriptsC_x64.pak` são ZIP padrão nesta build. Para regenerar só os dados:

```powershell
python .\ferramentas\gerar_dados_dev20.py --workspace "<workspace>" --verbose
```

O gerador de listas lê `<workspace>/XmppServer/Masterserver/cache_json/items.json`; o gerador de imagens lê `<workspace>/GameClient/Game/GameData.pak` diretamente como ZIP. Os arquivos do jogo permanecem fora do repositório.

## Estado da verificação

O release candidate universal `2.0.0-rc.3` contém as DLLs V1 x86 e DEV20 x64. A publicação final fica pendente enquanto o crash em `cryaction.dll` não tiver dump e validação dentro do jogo. O build e o pacote são locais; não foram publicados no GitHub.

Os relatórios WER arquivados não conservaram os dumps temporários. Não há pilha no repositório; dumps de memória da máquina de desenvolvimento ficam fora do Git.
