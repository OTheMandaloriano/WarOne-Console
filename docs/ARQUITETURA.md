<!-- idiomas -->
<p align="right">
<a href="ARQUITETURA.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="idiomas/en/ARQUITETURA.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="idiomas/es/ARQUITETURA.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="idiomas/ru/ARQUITETURA.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="idiomas/zh/ARQUITETURA.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Arquitetura

Como o console entra no jogo, como ele conversa com o motor e como um comando de administrador chega ao
servidor de partida.

```mermaid
flowchart LR
    subgraph Jogo["Jogo de quem é da equipe (Game.exe, 32 bits)"]
        DLL["d3d9.dll do console"]
        MOTOR["Motor do jogo"]
        DLL -- "variáveis e comandos do console" --> MOTOR
        DLL -- "comando de administrador, pelo executor do chat" --> MOTOR
    end
    subgraph Servidor["Servidor (mesma máquina)"]
        MS["Masterserver do emulador<br>admin_cmd.js"]
        ARQ[("Scripts/admin_ponte<br>pedidos e respostas")]
        DS["Servidor de partida<br>admin_ponte.lua"]
        MS -- "grava o pedido" --> ARQ
        ARQ -- "lê uma vez por segundo" --> DS
        DS -- "grava a resposta" --> ARQ
        ARQ -- "lê a resposta" --> MS
    end
    MOTOR -- "XMPP" --> MS
    MS -- "resposta no chat e no console" --> MOTOR
```

## Por que uma DLL

O cliente de 2015 não tem console utilizável: o do motor existe, mas a tecla que o abre está desligada
nessa versão, e nada dentro dos arquivos `.pak` do jogo consegue ligá-la. Para desenhar na tela e ler o
teclado é preciso código rodando dentro do processo do jogo.

O jogo carrega o Direct3D pelo nome (`d3d9.dll`), e o Windows procura primeiro na pasta do executável.
Uma DLL com esse nome nessa pasta é carregada no lugar da do sistema, sem alterar nenhum arquivo do jogo.
Ela carrega a verdadeira e repassa tudo.

## A DLL, arquivo por arquivo

| Arquivo | O que faz |
|---|---|
| `proxy.cpp` | É o `d3d9.dll`: repassa as 8 funções que o jogo procura pelo nome e acompanha o dispositivo de vídeo |
| `entrada.cpp` | Janela, teclado e mouse: a tecla de abrir, o bloqueio do jogo enquanto o console está aberto, a seta do mouse |
| `motor.cpp` | A conversa com o jogo: lista as variáveis, executa linhas, manda comandos de administrador e recebe a resposta |
| `interface.cpp` | O que aparece na tela: as quatro abas, desenhadas com a Dear ImGui |
| `painel.cpp` | Lê o `painel.txt` e monta os controles |
| `dados.cpp` | Lê o `dados.txt`: itens, caixas e conquistas das listas de escolha |
| `registro.cpp` | O `registro.log`, a configuração e utilidades de texto |
| `roteiro.cpp` | O roteiro de teste, parado no uso normal |
| `vigia.cpp` | Margem de commit, RAM física e espaço virtual do Game; mede, registra e avisa na tela |
| `idiomas.cpp` | Os textos da interface nos cinco idiomas e a escolha do idioma |
| `imagens.cpp` | A imagem da opção sob o mouse nas listas do painel: lê o índice do `imagens.bin` e cria a textura na hora |
| `tema.h` | As cores e as medidas da interface, num lugar só |
| `versao.h`, `versao.rc` | A versão, num lugar só, e as propriedades do arquivo |

### Quando a DLL fica desligada

A primeira coisa que ela faz é ler a linha de comando do processo. Ela só liga se o jogo foi aberto com
`-uid` de uma conta da equipe (`CONTAS_DA_EQUIPE`, em `comum.h`) e não é servidor de partida. Em qualquer
outro caso ela só repassa o Direct3D: não acompanha o dispositivo, não lê teclado, não grava arquivo e
não escreve registro. Os servidores de partida, que também são `Game.exe`, nem chegam a carregar o
Direct3D.

### Como ela desenha

O objeto do Direct3D e o dispositivo que o jogo recebe são os verdadeiros, com uma cópia da tabela de
funções em que quatro entradas apontam para o console: criar o dispositivo, reiniciá-lo e apresentar o
quadro (no dispositivo e na cadeia de troca). A cópia tem 320 entradas e não só as 119 públicas, porque o
Direct3D chama funções internas que ficam depois delas.

Na apresentação do quadro, com o quadro do jogo já pronto, o console guarda o estado do dispositivo e os
alvos de desenho, desenha por cima e devolve tudo como estava. Fechado e sem aviso na tela, ele sai antes
de qualquer chamada ao Direct3D: o custo para o jogo é zero.

### Teclado e mouse

O jogo lê o teclado e o mouse pelo DirectInput antigo (`DINPUT.dll`), em modo não exclusivo, e as
mensagens normais da janela continuam chegando. O console:

- entra na frente do tratamento de mensagens da janela, para receber letras, teclas e cliques;
- acompanha duas funções da tabela do dispositivo do DirectInput, que fica na `DINPUT.dll`. Com o console
  aberto, o que o jogo lê volta vazio, e as teclas que ele acreditava apertadas são soltas.

Nenhum código do jogo é alterado.

A seta do mouse depende do que o jogo faz com a seta do Windows:

| Situação | Quem aparece | De onde vem a posição |
|---|---|---|
| Seta do Windows à mostra (o saguão) | A do Windows. O console só escolhe a forma | Da própria seta |
| Seta do Windows escondida (dentro da partida) | A do console, desenhada no quadro | Do movimento que o jogo lê pelo DirectInput |
| Seta do Windows à mostra, mas presa num ponto | A do console | Do DirectInput |

As chamadas que mexem na seta do Windows só valem na linha de execução dona da janela, então ficam todas
no tratamento das mensagens. O quadro só decide e pede.

> [!NOTE]
> A seta desenhada pelo console tem um tamanho que acompanha a escala da interface. A biblioteca arredonda
> esse tamanho para baixo, e com a tela abaixo de 1000 pontos de altura ele virava zero: a seta era
> desenhada com tamanho nenhum. `interface.cpp` fixa o tamanho mínimo, e o teste confere a seta na foto.

### A conversa com o jogo

O console usa objetos do motor em endereços fixos da versão `1.11700.452.21500`. Antes de usar qualquer
um, confere que a tabela de funções do console do motor e o começo das duas funções do chat são os
esperados. Se não forem, o jogo é dado como não reconhecido e nada é chamado. Toda chamada é protegida
contra erro.

| O que | Onde, nessa versão |
|---|---|
| Ambiente global do motor | ponteiro em `0x1867D30`; o console do motor fica em `+0x30` |
| Tabela de funções do console do motor | `0x15B5550`; executar linha na posição `0x80`, achar variável na `0xF0` |
| Árvores do console | comandos em `+0x78`, variáveis em `+0xA8` |
| Executor dos comandos do chat | `[[0x181F9D0] + 0x1C8]` |
| Executar um texto do chat | função em `0x602E80` |
| Entrega da resposta do servidor | função em `0x602E00`, cujo endereço o executor guarda em `+0x50` |

As chamadas ao motor acontecem na linha de execução principal do jogo: o console põe a linha numa fila e
manda uma mensagem à janela, e é o tratamento dessa mensagem que executa.

Para mostrar a resposta do servidor, o console troca o endereço que o executor guarda (um dado do objeto,
não código) pelo de uma função dele, que anota a resposta e chama a original. A resposta continua indo
para o chat como sempre.

A lista de missões é o mesmo comando `funmap`, pedido em silêncio quando a lista é aberta: nesse caso as
linhas da lista são guardadas e não seguem para o chat nem para o console.

## Os comandos no servidor

O emulador já tinha comandos de administrador pelo chat, no formato `/remote comando`, respondendo em
russo. O instalador de `servidor/`:

- troca as respostas por texto em português, linha por linha, conferindo a impressão digital de cada linha
  original antes de mexer;
- acrescenta `ajuda`, `item`, `caixas`, `premios`, `pausar` e `soltar`;
- passa os comandos novos por uma função que segura o erro: no emulador original, uma exceção dentro de
  um comando derruba o canal inteiro.

### A ponte com o servidor de partida

`pausar` e `soltar` precisam mudar uma variável dentro do servidor de partida da sala, que é outro
processo. O emulador não tem como mandar uma linha de console para ele, então a conversa é por arquivo:

1. A conta autorizada pede `pausar`. O emulador confere a conta e a sala, e grava o pedido em
   `Warface\Game\Scripts\admin_ponte\pedidos_<porta>.lua`.
2. O `admin_ponte.lua`, dentro do servidor de partida, lê esse arquivo uma vez por segundo, executa a
   linha (só as variáveis da lista `PERMITIDAS`) e grava `resposta_<porta>.txt`.
3. O emulador lê a resposta e só então responde no chat.

O jogo zera os temporizadores de script quando uma missão carrega. Por isso o script não depende só do
próprio temporizador: ele recebe um pulso toda vez que um script do jogo arma um temporizador ou consulta
uma variável, e se rearma por ele.

O que foi executado fica em `registro_<porta>.txt`, na mesma pasta. No jogo de quem joga o script confere
uma vez que não é servidor de partida e para.

### Os nomes em português

`admin_nomes.json` traz o nome de cada item, conquista e missão, tirado dos textos do próprio jogo. O
emulador nunca carregou o nome das conquistas, então a busca por nome não achava nada: agora ela procura
nesses nomes, sem ligar para acento nem maiúscula.

Os mesmos dados alimentam as listas do painel (`dll/dados/dados.txt`) e os guias de `docs/`. Tudo sai de
um só lugar:

```
servidor\ferramentas\exportar_dados_do_kit.js   lê o kit e grava servidor\dados\*.json
servidor\ferramentas\gerar_lista_de_itens.py    monta admin_nomes.json, dados.txt, ITENS.md, itens.csv e WARBOX.md
```

## Decisões

| Decisão | Motivo |
|---|---|
| Trocar um endereço guardado num objeto, e não código do jogo | Um dado volta ao que era quando o jogo fecha, e não depende de permissão de escrita em memória de código |
| Ponte por arquivo | É o que os dois lados já sabem fazer sem mudar o protocolo do jogo. O limite é emulador e servidor de partida na mesma máquina |
| Listas de escolha num arquivo de dados, e não dentro da DLL | Mudar a loja do servidor não pede recompilar: basta gerar o `dados.txt` de novo |
| Missões pedidas ao servidor, e não num arquivo | O servidor troca as missões, e o número de cada uma muda junto |
| Blocos marcados nos roteiros do kit | O instalador do console e o dos comandos escrevem no mesmo lugar sem depender um do outro, e a remoção tira só o que é dela |
