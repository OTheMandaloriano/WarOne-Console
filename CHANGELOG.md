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

## [Não lançado]

### Adicionado

- Tela **Chances das caixas** no grupo Warbox do painel: escolhe-se a caixa e a tabela mostra cada prêmio com a chance original, a de agora e a média (1 em N). Mudar um prêmio ajusta os outros do grupo na mesma proporção, a garantia também se ajusta, e **Restaurar o original** desfaz. No servidor é o comando novo `chances`: o ajuste mora em `admin_chances.json`, vale na hora e não toca nos arquivos do emulador.
- O console acompanha o idioma: ao trocar a bandeira, as linhas que já estão escritas trocam junto, e as respostas dos comandos de administrador aparecem no idioma escolhido (73 respostas conhecidas; o texto do comando `ajuda` continua em português).
- Botão **Limpar** na aba Console, ao lado de Enviar.
- Imagem da arma, do item, da caixa ou da conquista nas listas do painel: aparece ao lado da lista quando o mouse passa por uma linha, e junto do ponteiro quando o campo já tem algo escolhido. As imagens vêm do arquivo `imagens.bin`, que cada instalação gera a partir dos arquivos do próprio jogo com `ferramentas\gerar_imagens.py` (o arquivo não acompanha o console). Na memória fica só o índice: a imagem é lida quando o mouse passa e só as 12 últimas ficam guardadas. A chave `imagens` do `config.txt` desliga.
- Troca de idioma pela própria janela: português, inglês, espanhol, russo e chinês, no botão com a bandeira no alto à direita. A escolha fica na chave `idioma` do `config.txt`. As respostas do servidor e os nomes dos itens continuam em português.
- Aviso de memória: o console mede a memória do Windows e avisa no alto da tela quando ela está perto de acabar, antes de o jogo fechar sozinho. A chave `aviso_de_memoria` do `config.txt` define o limite em megabytes (1500 por padrão; 0 desliga).
- O registro guarda a sessão anterior em `registro.anterior.log` e tem teto de 256 KB por sessão. Uma queda por exceção não tratada deixa uma linha com o código, o módulo, o endereço e a memória livre.
- Ícones (Font Awesome 6 Free, embutida na DLL) nas abas, nos grupos e nas ações.

### Mudado

- As imagens da documentação existem agora em cada um dos cinco idiomas: 16 telas por idioma, tiradas dentro do jogo com o console naquele idioma.
- A interface voltou a ser a da proposta visual. As letras saíam um quarto menores do que foi desenhado (a biblioteca mede a letra pela altura da linha, e a proposta pelo corpo): agora saem do tamanho certo. O título é desenhado, com a marca, a versão, o idioma e o botão de fechar; o aviso de abertura mostra as teclas como teclas; as listas têm a seta fina; o nome da variável fica embaixo do rótulo; o estado do envio (esperando, sem resposta) aparece junto do controle.
- A lista de missões diz o tipo por extenso (Cooperativa fácil, Sobrevivência, Treino, Cyber Horde), e a busca das listas recomeça vazia a cada abertura.
- O painel se ajusta a qualquer largura da janela: na janela estreita o trilho fica só com os ícones, o rótulo sobe para cima dos campos e o campo que não cabe desce de linha. O rodapé virou uma barra de estado em segmentos, com ícone e texto curto.
- Visual novo da janela: a aba Painel ganha um trilho de grupos, separados em Equipe e Meu jogo; botões sem campo levam o nome da ação; a linha que vai ser enviada aparece embaixo da entrega; `ban` e `@all` pedem confirmação; um rodapé mostra o estado do jogo e a memória livre.
- Contraste: a ação principal passa a ser âmbar com texto escuro, a aba ativa é marcada por um sublinhado e os campos têm borda. As cores e as medidas ficam em `dll/src/tema.h`.
- A seta do mouse foi conferida numa partida de verdade e saiu da lista de limitações.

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
