# Proposta visual v01 do Console WarOne

Situação: **integrada a pedido** de quem cuida do servidor, em 7 de outubro de 2026. A direção visual foi avaliada em jogo antes de comentar a proposta: a direção continua aberta a ajustes (as divergências estão no fim). As imagens desta pasta são **mockups especificados**
(HTML desenhado nas medidas do console), não são capturas do produto.

- Commit analisado: `c318ba6` (7 de outubro de 2026). O código confere com a tabela de partida do pedido:
  nada mudou em `AplicarEstilo()`, `CarregarFontes()`, `COR_DESTAQUE` e `CORES_DAS_LINHAS`.
- Referência das imagens: jogo em 1600 por 900, escala 0,90, janela de 1184 por 576.
- Fonte editável: [console-v01.html](console-v01.html). Uma tela só: `console-v01.html?tela=NOME&fundo=neutro`
  (ou `fundo=jogo`).

## 1. O que entendi do pedido

Evoluir a identidade que já existe (grafite azulado, âmbar, Segoe UI e Consolas), sem trocar. Melhorar a
hierarquia, a leitura dos grupos e dos estados, e documentar um sistema visual pequeno. Primeiro mostrar;
integrar só depois da aprovação. O comportamento de hoje não muda, e um `painel.txt` antigo continua abrindo.

## 2. Imagens desta entrega

| Arquivo | O que mostra | Tipo | Medida |
|---|---|---|---|
| `painel-equipe-v01-mockup.png` | Aba Painel: comandos de administrador, entrega de item, ação de risco | mockup especificado | 1232 x 624 (janela 1184 x 576, margem 24) |
| `painel-ajustes-v01-mockup.png` | Aba Painel: barra, caixa de marcar, lista e variável protegida | mockup especificado | 1232 x 624 |
| `console-v01-mockup.png` | Aba Console: seis cores de linha, campo de entrada e sugestões | mockup especificado | 1232 x 624 |
| `estados-v01-mockup.png` | Seis estados de sistema | mockup especificado | 1232 x 586 |
| `prancha-v01-mockup.png` | Paleta, tipografia, ícones, estados dos controles, tabela e texto corrido | mockup especificado | 1232 x 1164 |
| `warbox-v01-mockup.png` | **Função nova pedida**: chances das caixas pelo painel. Números de demonstração | mockup especificado | 1232 x 624 |
| `painel-equipe-v01-mockup-sobre-o-jogo.jpg` | A aba Painel sobre um quadro real do saguão, opacidade 0,94 | mockup sobre captura real | 1600 x 900 |
| `console-v01-mockup-sobre-o-jogo.jpg` | A aba Console sobre o mesmo quadro | mockup sobre captura real | 1600 x 900 |

O quadro do saguão (`design/referencias/fundo-jogo-saguao.jpg`) é captura real: foi tirado pelo roteiro de
teste, dentro do jogo, com o console fechado, em 7 de outubro de 2026. A janela desenhada por cima é mockup.

## 3. Diagnóstico breve

| Fato verificado | Onde | Evidência |
|---|---|---|
| O texto claro sobre o âmbar não passa de 4,5:1 | `ImGuiCol_ButtonHovered`, `ImGuiCol_TabActive` | 2,47:1 no botão sob o mouse (`#D1851F`) e 3,33:1 na aba ativa (`#B3701A`) |
| A dica dentro dos campos fica abaixo de 4,5:1 | `ImGuiCol_TextDisabled` sobre `ImGuiCol_FrameBg` | 4,06:1 (`#808A99` sobre `#262B36`) |
| A borda do campo não chega a 3:1 | `ImGuiCol_Border` | `#3D4554` dá cerca de 1,8:1 contra a janela |
| Nove grupos numa rolagem só, misturando ação no servidor com ajuste do próprio jogo | `DesenharPainel()`, `CollapsingHeader` por grupo | `dll/dados/painel.txt`: 5 grupos de equipe e 4 de ajustes |
| Quase todo botão se chama "Executar", "Enviar" ou "Aplicar" | `interface.cpp`, desenho da linha `botao` | 16 dos 37 controles são botões, e as 3 linhas de entrega também terminam num botão |
| A linha que vai ser enviada só aparece na dica do botão Entregar | linha `entrega` | precisa parar o mouse em cima para ver |
| `ban` e `giveitem @all` saem com um clique, sem confirmação | linha `botao` | `/remote ban {apelido}` no grupo Jogadores |
| O estado do jogo só aparece como texto amarelo no alto, quando há problema | `Motor_Estado()` | não há lugar fixo para estado |
| Cores e medidas são números soltos | `AplicarEstilo()`, `COR_DESTAQUE`, `CORES_DAS_LINHAS` | não há definição central |

Lacunas que afetam a proposta:

- Não medi o tempo de quadro com o console aberto. Entra no protótipo, antes e depois.
- A largura dos rótulos foi desenhada para o português. Russo precisa de conferência no protótipo.
- A legibilidade sobre uma **partida** (imagem mais clara e em movimento) não foi avaliada: só sobre o saguão.

## 4. Inventário das funções de hoje

| Função existente | Local atual | Objetivo do usuário | Controle atual | Grupo proposto | Dependências e estados | Evidência |
|---|---|---|---|---|---|---|
| Pausar e soltar inimigos | Painel, Partida | Parar a IA para testar o mapa | 2 botões "Executar" | Equipe, Partida (grade de ações) | Servidor de partida; enviado, respondido, sem resposta | `painel.txt` linhas de `/remote pausar` e `soltar` |
| Trocar a missão da sala | Painel, Partida | Escolher a missão pelo nome | Lista com busca e "Enviar" | Equipe, Partida | Lista pedida ao servidor ao abrir; chegando, pronta, vazia | `{missão:missoes}` |
| Virar dono da sala, jogadores conectados | Painel, Partida | Assumir a sala; ver quantos estão no servidor | 2 botões "Executar" | Equipe, Partida (grade de ações) | Resposta do servidor | `/remote king`, `/remote online` |
| Entregar arma, equipamento, qualquer item | Painel, Itens | Dar um item a um jogador | Linha `entrega` com 4 campos | Equipe, Itens | Lista de 922 itens; forma sugerida pela loja | `entrega` |
| Dar experiência, GP, Crown | Painel, Itens | Dar moeda ou experiência | Botão com 2 campos | Equipe, Itens | Resposta do servidor | `giveitem ... q {quantidade}` |
| Prêmios e chances, abrir caixa, contagem da garantia | Painel, Warbox | Consultar e abrir caixas | 3 botões com campos | Equipe, Warbox | Lista de 27 caixas | `premios`, `caixas` |
| Entregar conquista | Painel, Conquistas | Dar uma conquista | Botão com 2 campos | Equipe, Conquistas | Lista de 432 conquistas | `giveachievement` |
| Desconectar, observador, bloquear conta | Painel, Jogadores | Agir sobre a conta de outra pessoa | 3 botões com campo | Equipe, Jogadores, com confirmação no bloqueio | `ban` não tem volta por comando | `kick`, `observer`, `ban` |
| Imagem (10), Som (4), Mouse e controles (4) | Painel | Ajustar o próprio jogo | Barra, caixa de marcar, lista | Meu jogo | Variável livre ou protegida | `sys_spec`, `cl_fov`, `s_*`, `cl_*` |
| Capturar a tela | Painel, Capturas | Gravar uma imagem | Botão | Meu jogo, Capturas | Console do jogo | `r_GetScreenShot 1` |
| Console | Aba Console | Ler e mudar variável, mandar comando | Saída, campo, sugestões | Sem mudança de estrutura | Jogo reconhecido ou não | `DesenharConsole()` |
| Variáveis | Aba Variáveis | Procurar entre 1.749 variáveis | Tabela com busca | Sem mudança de estrutura | 231 protegidas | `DesenharVariaveis()` |
| Ajuda | Aba Ajuda | Aprender o uso | Texto corrido | Sem mudança de estrutura | Não se aplica | `DesenharAjuda()` |
| Aviso das teclas | Alto da tela | Saber que tecla abre | Aviso que some | Sem mudança de comportamento | `aviso_segundos` | `Interface_Desenhar()` |

## 5. Como as funções foram agrupadas, e por quê

1. **Trilho de grupos à esquerda, conteúdo à direita.** Os grupos do `painel.txt` viram a lista do trilho; o
   conteúdo continua uma rolagem só, e clicar num grupo leva até ele. Vale para qualquer quantidade de grupos
   (o trilho rola) e para qualquer rótulo.
2. **Duas seções no trilho: Equipe e Meu jogo.** Hipótese confirmada pelo arquivo padrão: 5 grupos falam com
   o servidor e 4 mexem só no jogo de quem usa. A separação é automática: grupo que tem linha `/remote` ou
   `entrega` vai para Equipe; os outros, para Meu jogo. Não exige editar o arquivo.
3. **Botão sem campo vira ação com nome.** Linhas `botao` seguidas e sem campo para preencher formam uma
   grade: o botão leva o rótulo da linha ("Pausar inimigos"), e não "Executar".
4. **Linha com campos mantém rótulo, campos e um botão com o verbo.** O verbo vem de um atributo novo e
   opcional (`acao=Entregar`); sem ele vale "Enviar".
5. **A linha que vai ser enviada fica visível** embaixo dos campos da entrega, sem depender da dica.
6. **Ação de risco pede confirmação na própria linha**, sem janela por cima. Entra por atributo opcional
   (`risco=sim`) e já vem ligada, sem editar o arquivo, para `ban` e para `@all`.
7. **Rodapé de estado fixo**: jogo reconhecido ou não, memória livre do Windows e o resumo do `painel.txt`.

## 6. Especificação por tela

### P1 `painel-equipe` (v01, em avaliação)

| Item | Valor |
|---|---|
| Dimensões | Janela 1184 x 576. Título 34, abas 36, rodapé 28, trilho 214 de largura |
| Tokens | `bg.canvas`, `bg.surface`, `bg.raised`, `bg.control`, `bg.button`, `accent`, `text.onAccent`, `status.error`, `focus.ring` |
| Controles | Grade de 4 ações; lista com busca e botão; linha de entrega (apelido, item, forma, valor, Entregar); linha com 2 campos; confirmação de risco |
| Comportamento | Botão cinza até os campos obrigatórios estarem preenchidos. Entregar em âmbar por ser a ação principal da linha em foco. A prévia muda a cada tecla. Confirmação: Cancelar nasce com o foco; Esc cancela |
| Estados aplicáveis | Normal, sob o mouse, pressionado, foco, desligado. Conteúdo: enviado, respondido, sem resposta |

### P2 `painel-ajustes` (v01, em avaliação)

| Item | Valor |
|---|---|
| Dimensões | As mesmas de P1. Coluna do rótulo: 214 |
| Controles | Barra com valor à direita, caixa de marcar com o estado escrito, lista, variável protegida |
| Comportamento | Muda o jogo na hora, sem botão de aplicar (como hoje). O nome da variável fica embaixo do rótulo, em Consolas. Protegida: apagada, com cadeado e o texto "protegida pelo jogo" |

### C1 `console` (v01, em avaliação)

| Item | Valor |
|---|---|
| Dimensões | Saída ocupa a altura livre; campo de entrada de 31; sugestões com até 4 linhas visíveis no exemplo |
| Tokens | `bg.sunken` na saída; seis cores de linha |
| Controles | Saída, campo, botão Enviar, lista de sugestões (nome, valor atual, o que é) |
| Comportamento | Cada tipo de linha ganha também uma marca na primeira coluna, para não depender só da cor: `›` digitado, `‹` servidor, `×` erro, `!` aviso, `✓` feito. Tab completa e seta para cima repete, como hoje |

### E1 `estados` (v01, em avaliação)

Aviso das teclas (teclas desenhadas como teclas; some sozinho); lista de escolha com busca aberta (contagem
"33 de 171"); jogo não reconhecido (faixa no alto, botões desligados); comando sem resposta (estado ao lado do
controle que enviou); variável protegida; linha do `painel.txt` com erro (número da linha e o texto dela).

### V1 `prancha` (v01, em avaliação)

Paleta, tipografia, ícones e estados dos controles. As abas Variáveis e Ajuda aparecem como componentes
(tabela com linha selecionada e texto corrido): a estrutura delas não muda.

### W1 `warbox` (v01, função nova, ainda não existe)

Pedido do dono do servidor em 7 de outubro de 2026. **Conteúdo de demonstração: os números são fictícios.**

| Item | Valor |
|---|---|
| Objetivo | Mudar a chance de um prêmio e a garantia de uma caixa sem editar arquivo e sem reiniciar o servidor |
| Entradas | Caixa (lista com busca), chance de cada prêmio, número da caixa da garantia |
| Regras | A soma do grupo fica sempre em 100%: mudar um prêmio ajusta os outros na mesma proporção. Mostra o valor original ao lado do novo e a média "1 em N" |
| Segurança | Os arquivos originais do jogo não são alterados: o ajuste mora num arquivo à parte, lido pelo sorteio. "Restaurar o original" apaga o ajuste. Fica registrado quem mudou e quando. Só contas de administrador |
| Aviso | Uma faixa diz que a caixa está diferente do jogo original, enquanto estiver |
| Dependências | Comandos novos no servidor (ler, simular e aplicar o ajuste). Entra no instalador dos comandos, com remoção que devolve o que havia |

Esta função muda a regra "fiel ao jogo original": ela só existe porque quem cuida do servidor pediu, e o
padrão continua sendo o original.

## 7. Sistema visual

### Cores

| Token | Valor | Uso | Contraste medido |
|---|---|---|---|
| `bg.canvas` | `#13161B` | Fundo da janela | |
| `bg.sunken` | `#0E1014` | Saída do console | |
| `bg.surface` | `#1B1F26` | Título, abas, trilho, rodapé, cabeçalho de tabela | |
| `bg.raised` | `#232831` | Lista aberta, item selecionado (novo) | |
| `bg.control` | `#262B36` | Campos | |
| `bg.button` | `#303845` | Botões. Sob o mouse: `#3A4353` | texto 9,85:1 e 8,31:1 |
| `border.control` | `#6A7488` | Borda de campo (hoje `#3D4554`) | 3,86:1 na janela, 3,02:1 no campo |
| `divider` | `#2C323D` | Linha decorativa entre grupos | não é borda de controle |
| `text.primary` | `#E6EBF0` | Texto | 15,1:1 na janela |
| `text.secondary` | `#9AA4B2` | Apoio e dicas (hoje `#808A99`) | 7,19:1 na janela, 5,62:1 no campo |
| `text.disabled` | `#6B7483` | Controle desligado | 3,84:1 (estado desligado) |
| `accent` | `#F59E24` | Ação principal, aba ativa, marcas | 8,46:1 na janela |
| `text.onAccent` | `#17120A` | Texto sobre o âmbar (novo) | 8,69:1 |
| `status.error` | `#FA736B` | Erro e ação de risco | 6,67:1 na janela |
| `status.warning` | `#FAD466` | Aviso | 12,67:1 |
| `status.success` | `#85E08F` | Feito | 11,84:1 na saída |
| `status.server` | `#8CD1FA` | Resposta do servidor | 11,44:1 na saída |
| `focus.ring` | `#FFD08A` | Foco do teclado | 12,64:1 na janela |

As três medidas que estavam abaixo de 4,5:1 ficam resolvidas: o âmbar passa a levar texto escuro (8,69:1), a
aba ativa vira texto claro com sublinhado âmbar (15,1:1), e a dica do campo sobe para 5,62:1.

Opacidade: com fundo de jogo todo branco atrás, o texto principal se mantém acima de 4,5:1 até a opacidade
0,65, e o secundário até 0,85. Proposta: as áreas de leitura (saída do console, campos, tabela) nunca ficam
abaixo de 0,85, mesmo que a moldura da janela vá a 0,3.

### Tipografia (medidas na escala 1)

| Uso | Família | Tamanho | Vale nos cinco idiomas |
|---|---|---|---|
| Título de grupo | Segoe UI Bold | 20 | Sim, menos chinês (Microsoft YaHei Bold) |
| Interface | Segoe UI | 18,5 | Sim, menos chinês (Microsoft YaHei) |
| Apoio e estado (novo) | Segoe UI | 15,5 | Idem |
| Rótulo de seção (novo) | Segoe UI Semibold | 13,5, maiúsculas | Idem. Em chinês não há maiúscula: fica só o tamanho |
| Console e valores | Consolas | 15,5 | Sim, menos chinês |

Nenhuma fonte de texto é distribuída: todas são do Windows. Dois tamanhos novos aumentam a folha de letras;
o custo entra na medição do protótipo.

### Espaçamento, formas e movimento

- Base 4: 4, 8, 12, 16. Linha de controle com 34 de altura (31 na escala 0,90). Coluna de rótulo de 238.
- Raio 6 na janela e 4 nos controles (como hoje). Borda de 1. Sem sombra e sem desfoque: a elevação é feita
  por clareza de superfície (`canvas`, `surface`, `raised`) e por borda.
- Movimento: só o que existe (o aviso esmaece). Proposta mínima: a confirmação de risco aparece sem animação.
  Nenhuma animação nova nesta versão.

### Ícones

Font Awesome 6 Free Solid 6.7.2, com `IconsFontAwesome6.h`. São 30 glifos, na lista da prancha. Tamanho igual
ao do texto, alinhados pela linha de base, sempre acompanhados de texto nas ações.

| Uso | Família e estilo | Identificador | Arquivo e versão | Fonte e licença | Tamanho |
|---|---|---|---|---|---|
| Abas, trilho, ações, estados | Font Awesome 6 Free Solid | `ICON_FA_*` | `fa-solid-900.ttf` 6.7.2 | fontawesome.com, SIL OFL 1.1 (fonte) e CC BY 4.0 (ícones) | o do texto |
| Códigos dos ícones | IconFontCppHeaders | `IconsFontAwesome6.h` | commit `8a381189ecfe` | github.com/juliettef/IconFontCppHeaders, zlib | não se aplica |
| Bandeiras do idioma | flag-icons 4x3 | `br`, `us`, `es`, `ru`, `cn` | 7.5.0 | github.com/lipis/flag-icons, MIT | 20 x 15 |
| Marca do título, só na proposta HTML | Boxicons, regular | `bx bx-terminal` | 2.1.4, lido do endereço público do Boxicons: não há arquivo dele no repositório | boxicons.com, MIT (código), SIL OFL 1.1 (fonte) e CC BY 4.0 (ícones) | 1,12 do texto |

A marca ao lado de "Console WarOne" (no título e no aviso das teclas) era um raio. A pedido do dono virou um
terminal: na proposta HTML é o do Boxicons, que precisa de internet para aparecer, e na DLL é o da Font
Awesome (`ICON_FA_TERMINAL`), que já vai embutido.

## 8. Matriz de viabilidade

| Elemento | Caminho de implementação | Recurso ou dependência | Limitação ou custo | Evidência | Situação |
|---|---|---|---|---|---|
| Trilho de grupos | Dois `BeginChild`; `Selectable` por grupo; `SetScrollHereY` no conteúdo | API pública | Destacar o grupo visível pede comparar a posição de rolagem a cada quadro | Mockup | Customização necessária |
| Seções Equipe e Meu jogo | Classificar o grupo ao ler o `painel.txt` | `painel.cpp` | Grupo misto vai para Equipe | Arquivo padrão: 5 e 4 | Customização necessária |
| Grade de ações | `Button` com largura calculada e `SameLine` | API pública | Rótulo longo quebra a grade em menos colunas | Mockup | Previsto pela API |
| Texto escuro sobre o âmbar | `PushStyleColor(ImGuiCol_Text)` nos botões principais | API pública | Tem de valer também para sob o mouse e pressionado | Contraste 8,69:1 | Previsto pela API |
| Aba com sublinhado | Cores de aba iguais à superfície e uma linha com `ImDrawList` | API pública | A barra de abas da biblioteca desenha a própria linha de base | Mockup | Customização necessária |
| Ícones | Fonte unida à da interface por `MergeMode`, só os 30 glifos | Font Awesome 6 Free | Embutir na DLL: cerca de 300 KB a mais, sem mexer no instalador. Arquivo solto: muda o instalador e as 37 verificações | Fonte e cabeçalho já baixados e conferidos | Pendente (protótipo) |
| Sem fonte de ícones | Texto e formas com `ImDrawList` | Nenhum | Menos legível no trilho e nos estados | Comparação | Alternativa mais simples |
| Prévia da linha enviada | `TextUnformatted` em Consolas embaixo da linha | API pública | Mais uma linha de altura na entrega | Mockup | Previsto pela API |
| Confirmação de risco | Estado por controle; segunda linha com dois botões | `interface.cpp` | Precisa de identidade estável do controle | Mockup | Customização necessária |
| Rodapé de estado | `BeginChild` de altura fixa no fim da janela | `Motor_Estado()`, `GlobalMemoryStatusEx` | A memória é lida a cada poucos segundos, não a cada quadro | Mockup | Customização necessária |
| Teclas desenhadas | Retângulo com borda e texto, por `ImDrawList` | API pública | O teste do aviso compara fotos: ajustar junto | Mockup | Customização necessária |
| Bandeiras | SVG virado em textura pequena na compilação | flag-icons | Textura criada tem de ser solta e recriada quando o jogo reinicia o vídeo | Bandeiras já baixadas | Pendente (entra com a troca de idioma) |
| Piso de opacidade nas áreas de leitura | Cor de fundo do `BeginChild` com alfa próprio | API pública | Mexe no que `opacidade` significa: documentar | Cálculo de contraste | Customização necessária |
| Sombra, desfoque | Não propostos | | A biblioteca não tem sombra; desfocar exige copiar o quadro e rodar um shader | | Fora |

## 9. O que não foi feito e o que falta

- Nenhuma linha de código da DLL mudou. Nada foi compilado para esta entrega.
- As telas são mockup: a renderização da biblioteca pode divergir em espaçamento de letras e em alinhamento.
- Não há imagem sobre uma partida, só sobre o saguão.
- Depois da aprovação: protótipo em `dll\testes\hospedeiro.exe`, capturas reais, comparação com estas imagens
  e medição do tempo de quadro.

## 10. Integração, em 7 de outubro de 2026

Integrado em `dll/src/interface.cpp`, com as cores e as medidas em `dll/src/tema.h`. Conferido fora do jogo
(`rodar_teste.ps1`, tudo certo) e dentro do jogo, no saguão, em 1600 por 900: as capturas reais estão em
`docs/imagens/`. Com o console aberto na aba Painel o jogo marcou 237 quadros por segundo.

| Divergência em relação ao mockup | Motivo |
|---|---|
| O verbo do botão e o ícone do grupo saem do comando da linha, e não de um atributo do `painel.txt` | Um arquivo antigo abre com o visual novo sem edição. O atributo opcional fica para depois |
| O rodapé é uma barra de estado em segmentos, com ícone, e não uma linha de texto | Pedido do dono depois de ver a primeira versão no jogo |
| As dicas dos campos começam com maiúscula | Pedido do dono |

### Segunda passagem, no mesmo dia

O dono comparou o jogo com as imagens desta proposta e apontou que estava diferente, e pior. Estava: a primeira
integração deixou coisas de fora e tinha um erro de medida. O que foi acertado:

| O que estava diferente | Causa | Como ficou |
|---|---|---|
| Todas as letras um quarto menores que no mockup | A biblioteca mede a letra pela altura da linha; o mockup, pelo corpo, como um navegador. Usei o mesmo número nos dois | O corpo é multiplicado pela razão de cada fonte (1,33 na Segoe UI, 1,17 na Consolas) |
| Título padrão da biblioteca, sem a marca em âmbar, sem negrito e sem o idioma | Ficou para depois na primeira passagem | Título desenhado: marca, nome em negrito, versão, idioma e fechar |
| Aviso das teclas só com texto | Idem | Marca, "abre com" e as teclas desenhadas como teclas |
| Listas com o botão de seta cheio | Idem | Seta fina, na cor de apoio |
| Nome da variável à direita do controle | Decisão minha, para a linha ter uma altura só | Embaixo do rótulo, na letra do console, como no mockup |
| Sem o estado do envio ao lado do controle | Não tinha sido feito | Esperando o servidor e sem resposta em 3 segundos aparecem junto do controle |
| Sem a frase de apoio ao lado do título do grupo | Não tinha sido feito | Partida, Itens e Jogadores trazem a frase |
| A tela de chances das caixas não existia | Dependia de comandos no servidor | Feita: comando `chances` no servidor e a tela no grupo Warbox |
| Missões com o tipo interno (`easymission`) | Não tinha sido feito | Cooperativa, Sobrevivência, Treino e Cyber Horde por extenso |
