# Cliente DEV20 x64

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
- O proxy liga após validar o hash/build DEV20 e os flags de servidor dedicado; não depende de `-uid` na linha de comando. O Masterserver continua sendo a autoridade de `admin_cmd`.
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

Até 2026-12-11 00:30, o log de Aplicativos registra 11 falhas `c0000409` em `ucrtbase.dll+0xA527E`, parâmetro 1 igual a `7` (`FAST_FAIL_FATAL_APP_EXIT`); também há registros `c0000374` e `c0000005`. O código fail-fast não prova falta de RAM, e os relatórios WER guardados contêm apenas `Report.wer`, sem pilha ou dump do crash. [Microsoft documenta `0xC0000409` como fail-fast](https://learn.microsoft.com/en-us/shows/inside/c0000409).

No snapshot de 2026-12-11 00:50, a margem de commit caiu a 1.000 MB, a RAM física a 602 MB e o Game reservava 1.863 MB de commit; às 00:51, a margem voltou a 2.780 MB. Isso demonstra pressão de memória nessa sessão, mas não identifica a causa das falhas WER. A build atual serializa Present, WndProc e Reset; a interface iniciou com três hooks D3D9 confirmados. Durante a depuração, x64dbg pausou repetidamente o Game em exceções de primeira chance de `gdi32full.dll`; depois de desanexado, o processo voltou a responder. Esse comportamento explica a sessão sem resposta sob o debugger, não os fail-fast anteriores.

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

Para simular a implantação, rode `python servidor\instalar_ponte_dev20.py --workspace <workspace>`. Com `--aplicar`, o instalador salva backups do PAK e dos arquivos do Masterserver, instala `Scripts\admin_ponte.lua` e `Scripts\WarOneTweaks.lua`, cria a pasta de troca e configura `admin_ponte.pasta`. `--remover --backup <pasta>` restaura os originais se os arquivos instalados não tiverem sido alterados. O instalador recusa aplicar enquanto Game.exe ou DedicatedServer.exe mantêm o PAK aberto.

Os PAKs contêm nomes de CVar e `cl_ds_command` em presets de testmode, não prova de registro no cliente de produção. Na captura de runtime enviada en una prueba, `?hack` lista `cl_hack_sway` (não `cl_hack_sway_h`) e `g_hack_magnet_offset` aparece em 10; o painel agora oferece o nome observado, mantém o antigo como candidato e inclui 4 e 10 para a distância. A busca textual não encontrou binds F1/F2/F3 nos PAKs/configs consultados. A câmera em F1 segue sem origem identificada. `r_GetScreenShot` segue candidato sem confirmação runtime. `test1` e `tu` agora aparecem no painel e em `/remote help`.

O mapa `XmppServer\Masterserver\scripts\admin_nomes_dev20.json` é gerado junto do pacote para evitar varrer o PAK e milhares de XMLs dentro do loop do Masterserver.

## Compilar e empacotar

No PowerShell:

```powershell
.\dll\compilar-dev20.bat
```

O resultado fica em `dll\saida\DEV20-x64\`: `d3d9.dll`, `ConsoleWarOne` com `dados.txt`, `painel.txt`, `config.txt` e `imagens.bin`, e `Servidor\AdminPonte` com `admin_ponte.lua`, `admin_ponte.js` e `WarOneTweaks.lua`. `GameData.pak` e `GameScriptsC_x64.pak` são ZIP padrão nesta build. Para regenerar só os dados:

```powershell
python .\ferramentas\gerar_dados_dev20.py --workspace <workspace> --verbose
```

O gerador de listas usa `<workspace>\XmppServer\Masterserver\cache_json\items.json`; o gerador de imagens lê `<workspace>\GameClient\Game\GameData.pak` diretamente como ZIP. A prévia cobre os ícones encontrados nos assets desta build.

## Estado da verificação

`dll\compilar-dev20.bat` compilou o PE x64 e empacotou dados, imagens e scripts. A DLL instalada em `Bin64` corresponde ao hash da build; o `config.txt` foi preservado. `idiomas.py`, `conferir.py` e `node --check` passaram. PVE/PVP foram reiniciados e carregaram 40 missões. Após a instalação da ponte, dois dedicados registraram `[AdminPonte] ponte ativa`; dois processos antigos terminaram e não permaneceram no ar. Ele confirmou `/remote help` com lista e toast. Falta testar `/remote pausar` e `/remote soltar` em uma partida e verificar o retorno de `sys_AI`.

