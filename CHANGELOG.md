<!-- idiomas -->
<p align="right">
<a href="CHANGELOG.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="docs/idiomas/en/CHANGELOG.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="docs/idiomas/es/CHANGELOG.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="docs/idiomas/ru/CHANGELOG.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="docs/idiomas/zh/CHANGELOG.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Histórico de mudanças

O formato segue o [Keep a Changelog](https://keepachangelog.com/pt-BR/1.1.0/) e as versões seguem o
[versionamento semântico](https://semver.org/lang/pt-BR/).

## [Unreleased]

### Documentado

- README e guias agora apresentam V1 e DEV20, oferecem páginas de consulta de itens e Warbox nos cinco idiomas e explicam que os nomes do jogo continuam em português.
- Segurança distingue a validação de conta da V1, a validação de build DEV20 e a autorização de comandos no Masterserver; a licença MIT recebeu resumos informativos localizados.
- Código de conduta e política de segurança agora descrevem a distribuição comunitária pública e o canal privado de relato de vulnerabilidades nos cinco idiomas.
- A matriz de compatibilidade e o estado do projeto agora distinguem a V1 estável do DEV20 RC3 e explicam por que builds desconhecidas são recusadas.

## [2.0.0-rc.3] - 2026-12-12

### Corrigido

- Toggles remotos distinguem estado ligado, desligado, pendente e sem leitura; pedidos sem confirmação saem do estado pendente e a consulta automática não polui o console com timeouts internos.
- Marcador de estado pendente dos toggles agora contrasta com o trilho âmbar; consultas de chances usam o prefixo reservado corretamente e não passam pela busca de comandos nativos.
- Toggles sem readback mantêm uma bolinha apagada à esquerda e o rótulo **Sem leitura**; pedidos pendentes usam trilho escuro, borda âmbar e bolinha clara.
- Readback do dedicado remove o rótulo `estado :` antes de interpretar os valores; respostas de chances agora carregam um único token de correlação.
- Prefixo interno de chances foi separado para impedir que `\x01c` seja compilado como um único byte; o marcador pendente do toggle agora usa trilho escuro e pino claro.
- Enumeração de `IConsole` não se repete a cada 15 segundos; WER registrou fast-fail dois segundos após a última enumeração, sem dump que prove causalidade.
- A aba Logs combina linhas novas de `Game.log` com a saída nativa do `IConsole`, permite filtrar por origem/nível e conserva um buffer limitado.
- O inventário DEV20 é relido após `admin_cmd` ficar pronto, ao abrir Painel/Cheats/Variáveis e uma vez quando a sala local responde; ausências são descritas como falta no inventário atual. Toggles remotos explicam quando ainda não há sala ou dedicado.
- O estado sem sala agora informa que o Masterserver não associou a sessão a uma sala; o toggle permanece bloqueado para evitar enviar comandos a um dedicado não vinculado.
- Busca do painel alinhada à coluna dos controles, com ícone e campo integrados.
- Instalador universal detecta V1 x86 ou DEV20 x64 por arquitetura e hash; `-Alvo` permite escolha explícita. O empacotador gera um ZIP com ambas as DLLs separadas e omite PAKs e `imagens.bin`.
- Valor positivo de `cl_hack_recoil` bloqueado após o fechamento do `Game.exe`; a imortalidade agora identifica o readback como estado da CVar no dedicado, sem afirmar efeito no jogador. Toasts passam a exibir o detalhe de retorno.
- `cl_ds_command` com CVar remota só é enviado após leitura recente de uma sala/dedicado; toggles remotos ficam desabilitados enquanto o estado é desconhecido ou antigo.
- O pacote universal e o instalador detectam V1 x86 ou DEV20 x64 pelo manifesto; uma pasta recebe somente a DLL compatível, e o pacote omite PAKs e `imagens.bin`.

### Limitações

- O cliente identifica a proxy D3D9 como `CHEAT: library_location`; WarOne não suprime esse aviso nem altera a verificação do jogo.

## [2.0.0] - 2026-12-10

### Adicionado

- Alvo x64 separado para Warface DEV20 `1.22400.5519.45100`, com identidade PE, hashes, tamanhos e RVAs validados em `dll/src/dev20_build.h`.
- Enumeração dinâmica de CVars por `IConsole::VisitVariables`, lista de comandos pela árvore atual do console e execução por `IConsole::ExecuteString`; as proteções `CHEAT` do jogo continuam ativas.
- Handler XMPP `admin_cmd` do DEV20 ligado ao console e ao callback de resposta, preservando a autorização do Masterserver.
- Build e pacote x64 em `dll/saida/DEV20-x64`, com catálogos DEV20 e `imagens.bin` gerado do `GameData.pak` padrão ZIP.
- Painel DEV20 com busca por rótulo/CVar/comando, aba Cheats e árvore `IConsole` pesquisável, 13 grupos e 118 controles; toasts curtos distinguem comandos enfileirados de sucesso confirmado. O atalho padrão mantém aspas/Ё e F1.
- Catálogo Markdown por build em `catalogos/dev20/1.22400.5519.45100/`, com ações do painel, comandos Masterserver, presets testmode e 1.823 nomes únicos de CVar candidatos dos PAKs; a lista runtime fica identificada separadamente.

### Corrigido
- Inicialização/render do overlay serializados entre Present, WndProc e Reset dos dispositivos D3D9; falha SEH registra endereço/thread e desativa novas tentativas do overlay.
- Present em múltiplos dispositivos D3D9, WndProc ImGui e Reset agora compartilham uma seção crítica recursiva; uma falha SEH no overlay registra endereço/thread e desativa novas tentativas de renderização.
- Toasts agora limitam a largura à tela, quebram o texto e distinguem fila, envio, confirmação, recusa, falha local e timeout; o painel só inicia a espera administrativa quando o dispatcher local está pronto e associa a resposta ao comando correspondente.
- O aviso de chances separa falha de envio local de ausência de resposta do servidor; os motivos de incompatibilidade dos callbacks `admin_cmd` aparecem individualmente no registro.
- A validação de `admin_cmd` agora confere os campos `this` capturado e os invocadores em `+0x60`, `+0x68`, `+0x98` e `+0xA0`; `+0x50` e `+0x88` são campos internos dos wrappers, não o `this`.

- `giveitem` usa os handlers DEV20 de moedas, chaves e `meta_game`; tipos sem handler são recusados e não geram falso sucesso. A forma `d` deixou de ser inferida só pelo XML, e caixas/pacotes aceitam contagem de aberturas validada.
- `pausar` e `soltar` usam a ponte local com confirmação de `sys_AI`, serialização por servidor e restauração ao trocar de missão. O instalador DEV20 preserva o bootstrap Lua compilado do PAK e integra `WarOneTweaks.lua`, que carrega o Tweaks original e depois a ponte.
- Respostas administrativas são associadas ao nome do comando antes do parser; pedidos repetidos do mesmo comando ficam serializados e timeout alheio não limpa outra pendência.
- O proxy DEV20 não depende de `-uid` local: valida build/hash e deixa a autorização administrativa no Masterserver. A inicialização da WndProc não faz mais consulta síncrona ao título da janela dentro de `Present`.
- A cópia de vtable percorre regiões adjacentes da mesma alocação até um limite de 2.048 entradas executáveis e registra se cada hook de dispositivo foi instalado.
- A prontidão local de `admin_cmd` é verificada a cada 500 ms, com o motivo da falha no registro; pedidos administrativos aguardam 15 segundos.
- `funmap` só consome o cabeçalho e as linhas numéricas da lista; respostas de erro do servidor agora aparecem no console e não apagam a lista.

### Limitações

- Uma validação de runtime confirmou `admin_cmd pronto` e que `/remote help` retorna a lista com toast. Ações administrativas que alteram estado ainda precisam de validação individual.
- `pausar` e `soltar` usam `admin_ponte.js` + Lua, com confirmação de `sys_AI`. O instalador reversível DEV20 altera uma constante Lua 5.1 no PAK para carregar `WarOneTweaks.lua`, que preserva o Tweaks original e depois carrega a ponte. Dois logs de dedicados confirmaram o carregamento; o efeito real de `sys_AI` ainda precisa de teste em partida. `screen` só envia o pedido e o backend não devolve nem armazena a imagem.
- A lista PvE depende do documento `warface.cache` com `_id: "missions_pve"`; se o cache estiver vazio, o Masterserver precisa receber a lista antes de `funmap` preencher o menu. Os comandos em **Em observação**, `?hack` e o apóstrofo da munição infinita permanecem sem validação independente.

## [Não lançado]

### Adicionado

- Tela **Chances das caixas** no grupo Warbox do painel: escolhe-se a caixa e a tabela mostra cada prêmio com a chance original, a de agora e a média (1 em N). Mudar um prêmio ajusta os outros do grupo na mesma proporção, a garantia também se ajusta, e **Restaurar o original** desfaz. No servidor é o comando novo `chances`: o ajuste mora em `admin_chances.json`, vale na hora e não toca nos arquivos do emulador.
- O console acompanha o idioma: ao trocar a bandeira, as linhas que já estão escritas trocam junto, e as respostas dos comandos de administrador aparecem no idioma escolhido (73 respostas conhecidas; o texto do comando `ajuda` continua em português).
- Botão **Limpar** na aba Console, ao lado de Enviar.
- Imagem da arma, do item, da caixa ou da conquista nas listas do painel: aparece ao lado da lista quando o mouse passa por uma linha, e junto do ponteiro quando o campo já tem algo escolhido. As imagens vêm do arquivo `imagens.bin`, que cada instalação gera a partir dos arquivos do próprio jogo com `ferramentas\gerar_imagens.py` (o arquivo não acompanha o console). Na memória fica só o índice: a imagem é lida quando o mouse passa e só as 12 últimas ficam guardadas. A chave `imagens` do `config.txt` desliga.
- Troca de idioma pela própria janela: português, inglês, espanhol, russo e chinês, no botão com a bandeira no alto à direita. A escolha fica na chave `idioma` do `config.txt`. As respostas do servidor e os nomes dos itens continuam em português.
- Vigia de memória: o console separa RAM física livre da margem de commit do Windows; `aviso_de_memoria` monitora a margem para novas alocações, não a RAM física.
- O registro guarda a sessão anterior em `registro.anterior.log` e tem teto de 256 KB por sessão. Uma queda por exceção não tratada deixa uma linha com código, módulo, endereço, margem de commit e RAM física disponível.
- Ícones (Font Awesome 6 Free, embutida na DLL) nas abas, nos grupos e nas ações.

### Mudado

- As imagens da documentação existem agora em cada um dos cinco idiomas: 16 telas por idioma, tiradas dentro do jogo com o console naquele idioma.
- A interface voltou a ser a da proposta visual. As letras saíam um quarto menores do que foi desenhado (a biblioteca mede a letra pela altura da linha, e a proposta pelo corpo): agora saem do tamanho certo. O título é desenhado, com a marca, a versão, o idioma e o botão de fechar; o aviso de abertura mostra as teclas como teclas; as listas têm a seta fina; o nome da variável fica embaixo do rótulo; o estado do envio (esperando, sem resposta) aparece junto do controle.
- A lista de missões diz o tipo por extenso (Cooperativa fácil, Sobrevivência, Treino, Cyber Horde), e a busca das listas recomeça vazia a cada abertura.
- O painel se ajusta a qualquer largura da janela: na janela estreita o trilho fica só com os ícones, o rótulo sobe para cima dos campos e o campo que não cabe desce de linha. O rodapé virou uma barra de estado em segmentos, com ícone e texto curto.
- Visual novo da janela: a aba Painel ganha um trilho de grupos, separados em Equipe e Meu jogo; botões sem campo levam o nome da ação; a linha que vai ser enviada aparece embaixo da entrega; `ban` e `@all` pedem confirmação; o rodapé mostra o estado do jogo e a margem de commit.
- Contraste: a ação principal passa a ser âmbar com texto escuro, a aba ativa é marcada por um sublinhado e os campos têm borda. As cores e as medidas ficam em `dll/src/tema.h`.
- A seta do mouse foi conferida numa partida de verdade e saiu da lista de limitações.
- Console e Logs agora calculam a quebra de linha pela escala da fonte e largura real do painel; Logs descontam o prefixo do nível e atualizam os rótulos ao trocar idioma.
- A entrega mostra um resumo legível do jogador e do item, sem expor a sintaxe do comando na prévia. Filtros de item usam listas XML dependentes e opções maiores; SED aparece como compatibilidade sem dados até existir mapeamento confirmado.
- Labels do painel foram encurtados e traduzidos nos cinco idiomas. Toggles sem readback autoritativo permanecem como pedido pendente e não exibem sucesso confirmado.
- Tooltips agora quebram linha dentro da janela e a ajuda de memória ficou curta. Toggles remotos sem leitura usam `?` no estado desconhecido; pedidos de ligar ou desligar recebem o mesmo destaque.
- Os toggles remotos agora consultam, em leitura somente, uma whitelist de CVars no dedicado pela ponte Lua; o painel passa a mostrar Ligado/Desligado após o readback. A busca do painel ganhou ícone dentro do campo e alinhamento único.
- Respostas administrativas sem prefixo de status agora encerram apenas o pedido pendente do mesmo comando e geram toast genérico de resposta; o WarOne não os trata como sucesso.
- No alvo DEV20, o painel ganhou filtros dinâmicos por classe, `item_category`, `root_type`, slots e relações XML; toggles locais aguardam readback e Magnet usa slider. Ações em validação recebem alerta, e rótulos longos quebram linha.
- A saída do console quebra linhas longas; a aba Logs separa até 512 linhas recentes de `GameClient\\Game.log`. A saída do `DedicatedServer.exe` é outro processo e não está incluída.
- Chances das caixas agora usam ID por consulta e só confirmam depois de receber todos os blocos esperados. O handler do Masterserver foi atualizado no disco; os processos ativos não foram reiniciados nesta alteração.
- Variáveis marcadas `CHEAT` continuam protegidas pelo jogo e aparecem como somente leitura.

## [1.1.0] - 2026-10-06

Primeira versão publicada neste repositório. Junta o console (a DLL) e os comandos de administrador do
servidor, que antes eram dois projetos separados.

### Adicionado

**Console**

- Painel com **listas de escolha com busca**: 350 armas, 171 equipamentos, 922 itens no total, 27 caixas e
  432 conquistas se escolhem pelo nome. Só o apelido do jogador e os valores são digitados.
- **Lista de missões vinda do servidor**, pedida em silêncio quando a lista é aberta: nada aparece no chat.
- Controle `entrega` no painel, que monta os quatro campos do `giveitem` e já sugere a forma de entrega com
  que a loja vende o item.
- Campos entre chaves na linha de um botão: `{apelido}` para digitar, `{caixa:caixas}` para escolher numa
  lista pronta e `{modo:a=Fácil,b=Difícil}` para escolher entre opções escritas ali.
- A DLL **só liga nas contas da equipe**. Em qualquer outra conta, e nos servidores de partida, ela só
  repassa o Direct3D: não desenha, não lê teclado e não grava arquivo.
- Configuração `seta_do_mouse` (`auto`, `console`, `sistema`) e `aviso_segundos`.
- A DLL se identifica nas propriedades do arquivo (produto Console WarOne, com a versão).

**Comandos do servidor**

- Comando `premios`: os prêmios de qualquer caixa e a chance de cada um, pelos pesos que o sorteio usa.
- A pasta dos pedidos da ponte fica fora do manifesto e do pacote dos jogadores.

**Instalação e ferramentas**

- `INSTALAR.bat` e `REMOVER.bat`: instalam e removem com dois cliques. A remoção devolve a pasta do jogo ao
  que era, byte a byte.
- O instalador guarda um `d3d9.dll` de outro programa e devolve na remoção, não troca painel nem
  configuração editados, e recusa jogo aberto e jogo de 64 bits.
- Testes do instalador (37 verificações) e conferência de higiene do repositório.
- README e guias em cinco idiomas: português, inglês, espanhol, russo e chinês.
- Roteiro de teste dentro do jogo, com o jogo travado para teclado e mouse enquanto roda.

### Mudado

- Os arquivos do console na pasta do jogo ficam todos numa pasta só, `ConsoleWarOne`, ao lado do
  executável. Antes ficavam soltos.
- O **aviso das teclas** aparece no alto da tela quando o jogo abre e **some sozinho** em 5 segundos. Antes
  ficava na tela o tempo todo.
- As listas do jogo só são copiadas quando mudam, e não a cada quadro.
- Os dois instaladores escrevem nos roteiros do kit com blocos marcados, e um não depende do outro.

### Corrigido

- **A seta do mouse sumia com o console aberto.** O tamanho da seta desenhada pelo console acompanha a
  escala da interface, e a biblioteca arredonda esse tamanho para baixo: com a tela abaixo de 1000 pontos
  de altura a escala é menor que 1 e o tamanho virava zero. A seta era desenhada, mas com tamanho nenhum.
  Agora ela nunca fica menor que o normal, e no saguão quem aparece é a própria seta do Windows.
- O movimento do mouse que move a seta do console não chegava: o jogo lê o mouse pelo estado do
  dispositivo, e o console só olhava a fila. Com a seta do Windows escondida, a do console não andava.
- A missão escolhida no painel se perdia enquanto a lista nova estava chegando do servidor.
- O arquivo de login da conta 1 do kit trazia a senha de antes da troca de senhas, e o jogo fechava com
  "conta ou senha incorreta".
- Os textos do jogo com meia-risca viram hífen nas listas: a fonte do painel e o chat não têm esse sinal.

### Segurança

- O `d3d9.dll` e a pasta `ConsoleWarOne` entram na lista do que nunca vai para os jogadores, no manifesto e
  no pacote do cliente.
- Nenhum comando é mandado ao servidor só por o painel estar na tela: a lista de missões é pedida quando a
  pessoa abre a lista.

### Conhecido

- A seta do mouse dentro de uma partida de verdade não foi conferida. Foi conferido, dentro do jogo, o caso
  equivalente com a seta escondida por simulação.
- A lista completa está no [README](README.md#limitacoes).

## [1.0.0] - 2026-10-06

Versão de trabalho, não publicada.

### Adicionado

- Console na tela do jogo, aberto com a tecla das aspas ou com F1, em quatro abas: Console, Painel,
  Variáveis e Ajuda.
- Leitura das 1.749 variáveis do console do jogo, com o valor de agora e a marca das 231 protegidas.
- Comandos de administrador pelo console, pelo mesmo caminho do chat, com a resposta do servidor na tela.
- Painel definido em arquivo de texto, com botão, caixa de marcar, barra, lista e campo de texto.
- No servidor: `pausar` e `soltar` (a ponte com o servidor de partida), `ajuda` com descrição e exemplos de
  cada comando, `item`, `caixas`, as respostas dos comandos traduzidas do russo e os nomes em português de
  itens, conquistas e missões.

[1.1.0]: https://github.com/OTheMandaloriano/WarOne-Console/releases/tag/v1.1.0
[2.0.0-rc.3]: https://github.com/OTheMandaloriano/WarOne-Console/releases/tag/v2.0.0-rc.3
