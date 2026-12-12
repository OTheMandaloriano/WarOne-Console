<!-- idiomas -->
<p align="right">
<a href="TESTES.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="idiomas/en/TESTES.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="idiomas/es/TESTES.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="idiomas/ru/TESTES.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="idiomas/zh/TESTES.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Testes

Quatro conjuntos de teste e duas conferências rodam sem o jogo e sem o servidor. Um quinto conjunto roda
dentro do jogo, com um roteiro.

| Teste | Comando | O que usa |
|---|---|---|
| A DLL fora do jogo | `powershell -File dll\testes\rodar_teste.ps1` | Um programa que imita o jogo |
| O instalador do console | `powershell -File instalador\testes\testar_instalador.ps1` | Uma pasta de jogo de mentira |
| Os comandos de administrador | `python servidor\testes\teste_instalador.py --kit "<kit>"` | Uma cópia dos arquivos do kit e Node |
| A ponte com o servidor de partida | `python servidor\testes\teste_ponte.py` | O motor do jogo imitado |
| O ajuste das chances das caixas | `node servidor\testes\teste_chances.js` | Só o Node |
| Higiene do repositório | `python ferramentas\conferir.py` | Só os arquivos do repositório |
| As traduções | `python ferramentas\idiomas.py` | Só os arquivos do repositório |

Todos terminam com `RESULTADO: tudo certo` e código de saída 0, ou dizem o que falhou.

## A DLL fora do jogo

`hospedeiro.exe` faz o que o jogo faz: carrega o `d3d9.dll` pelo nome, da própria pasta, cria o
dispositivo de vídeo, lê teclado e mouse pelo DirectInput da `DINPUT.dll` e apresenta quadros. O console
é dirigido por um roteiro e fotografa cada aba.

O que é conferido:

- a DLL tem as 8 funções que o jogo procura pelo nome, e as repassadas respondem;
- os estados do dispositivo voltam como estavam depois do desenho do console;
- todos os quadros são apresentados sem erro, e o teclado pelo DirectInput continua funcionando;
- o reinício do dispositivo com outra resolução dá certo com o console carregado;
- **a seta do mouse**: com a seta do Windows escondida, o console desenha a dele no ponto certo (o teste
  procura a seta na foto); com a seta do Windows à mostra, ele não desenha nenhuma;
- **o aviso das teclas** some sozinho;
- **o registro e o aviso de memória**: o registro da sessão anterior fica guardado, a queda e a volta da
  memória são anotadas, a linha de falha sai com o código, o módulo e o endereço, e o aviso aparece na tela;
- **a troca de idioma** redesenha o painel (fotos em russo e em chinês);
- **a imagem da opção sob o mouse**: com um arquivo de imagens de mentira, o roteiro põe o mouse num campo já
  escolhido e numa linha da lista aberta, e o teste conta na foto os pontos da imagem;
- com outra conta (`-uid 7`) e como servidor de partida (`-server`) a DLL fica inerte: não escreve nem o
  registro.

As fotos ficam em `dll\saida\ConsoleWarOne\foto_N.png`. O teste também copia para `dll\dados` o painel e a
configuração padrão que a DLL criou, que são os que o instalador leva.

## O instalador do console

Monta uma pasta de jogo solta e um kit de servidor de mentira numa pasta temporária, e passa por 37
verificações:

- simular não grava nada;
- instalar, instalar de novo, atualizar, remover, remover de novo;
- depois de cada remoção a pasta é **idêntica, byte a byte**, ao que era antes da instalação;
- o jogo de mentira abre com o console instalado, e o console não cria nada fora da pasta `ConsoleWarOne`;
- com o jogo aberto, a remoção se recusa;
- painel e configuração editados não são trocados numa atualização; os padrões antigos, sem edição, são;
- um `d3d9.dll` de outro programa é guardado e devolvido idêntico;
- se outro programa trocou o `d3d9.dll` depois, a remoção para e não apaga o que não é dela;
- `Game.exe` sem alvo correspondente no manifesto (arquitetura/hash) e pasta sem `Game.exe` são recusados;
- no kit, os dois roteiros continuam em ASCII e CRLF, rodam, passam a deixar de fora a DLL e a pasta do
  console, e voltam idênticos na remoção, mesmo com o bloco dos comandos no mesmo lugar.

## Os comandos de administrador

Copia para uma pasta temporária os arquivos originais que a instalação altera, instala nessa cópia e
carrega o `admin_cmd.js` instalado no Node do kit, com o resto do emulador imitado. O kit de verdade só é
lido. São 118 verificações:

- simular não grava nada; a instalação mantém o CRLF dos arquivos e faz a cópia de segurança;
- nenhuma letra em russo sobra nas respostas;
- cada um dos 16 comandos responde o esperado, incluindo os casos de erro (sem argumento, jogador que não
  existe, fora de sala);
- uma conta não autorizada é desconectada, como antes;
- nenhuma das mais de 150 linhas que iriam para o chat tem apóstrofo, aspas ou travessão, e nenhuma passa
  de 110 letras;
- a remoção devolve os arquivos idênticos aos originais, byte a byte;
- um arquivo editado depois da instalação não é desfeito às cegas;
- os dois roteiros do kit ganham o bloco da pasta dos pedidos, continuam sem erro de sintaxe e voltam
  idênticos; um kit sem esses roteiros instala do mesmo jeito.

`teste_ponte.py` testa as duas metades da ponte (o lado do emulador e o script do servidor de partida)
com o motor do jogo imitado.

## Higiene do repositório

`ferramentas\conferir.py` olha os arquivos que entram no repositório e procura:

| O que | Por quê |
|---|---|
| O usuário e o nome desta máquina, caminho dentro da pasta de usuário, e-mail | Nenhum dado pessoal entra no repositório |
| Senha, token ou chave escritos com valor | Nenhum segredo entra no repositório |
| Travessão e meia-risca | Este projeto não usa |
| `.ps1` com acento e sem a marca de UTF-8 | O Windows PowerShell lê sem ela como ANSI e estraga o acento |
| `.bat` fora do ASCII ou sem CRLF | O `cmd` estraga o acento e quebra em blocos de várias linhas |
| Binário ou arquivo com mais de 1 MB | A DLL pronta sai nos pacotes de versão, não no histórico |

O usuário e o nome da máquina são lidos do ambiente na hora de conferir: não ficam escritos em lugar
nenhum. `--corrigir` conserta sozinho a marca de UTF-8 e o fim de linha.

`ferramentas\idiomas.py` confere a documentação nos cinco idiomas: cada tradução tem de existir, ter a
mesma estrutura do original em português (títulos, blocos de código, tabelas, listas e avisos) e links
que levam a arquivos que existem. Com `--atualizar` ele regrava a fileira de bandeiras de cada documento
e a tabela de documentos dos README.

## Dentro do jogo

O console tem um roteiro de teste, parado no uso normal. Ele só roda se a variável de ambiente
`WARONE_CONSOLE_TESTE` existir quando o jogo abre. Ela traz passos separados por ponto e vírgula:

| Passo | O que faz |
|---|---|
| `esperar=segundos` | Espera |
| `esperarjogo` | Espera o jogo ser reconhecido (no máximo 3 minutos) |
| `abrir`, `fechar` | Abre e fecha o console |
| `aba=0..3` | Console, Painel, Variáveis, Ajuda |
| `texto=...` | Deixa o texto digitado no campo do console |
| `linha=...` | Envia a linha, como se fosse digitada |
| `campo=Rótulo\|N\|valor` | Preenche o campo N (a partir de 0) do controle do painel com esse rótulo |
| `missoes` | Pede ao servidor a lista de missões, como o painel faz quando a lista é aberta |
| `mouse=x,y` | Põe o mouse do console nesse ponto |
| `sobre=Rótulo\|N` | Põe o mouse do console sobre o campo N do controle do painel com esse rótulo |
| `sobre=linha` | Põe o mouse do console sobre a primeira linha da lista que estiver aberta |
| `grupo=Título` | Leva o painel até o grupo com esse título (o que está escrito no `painel.txt`) |
| `clique` | Aperta e solta o botão esquerdo onde o mouse do console está |
| `digitar=texto` | Digita no campo que estiver com o teclado |
| `rolar=passos` | Gira a roda do mouse (número negativo desce) |
| `seta=escondida` | Finge que o jogo escondeu a seta do Windows (`visivel` finge o contrário, `normal` desfaz) |
| `andar=dx,dy` | Finge um movimento do mouse lido pelo DirectInput |
| `idioma=código` | Troca o idioma da interface (`pt`, `en`, `es`, `ru`, `zh`) sem gravar no `config.txt` |
| `janela=largura,altura` | Dá esse tamanho à janela do console |
| `memoria=megabytes` | Finge a margem de commit disponível no Windows (número negativo desfaz) |
| `falha` | Escreve no registro uma linha de falha de exemplo |
| `foto` | Grava o quadro pronto em `ConsoleWarOne\foto_N.bmp` |

Enquanto o roteiro roda, o jogo não recebe teclado nem mouse e as teclas de abrir não valem. Quem estiver
usando o computador durante o teste não muda o resultado nem aperta nada no jogo sem querer.

> [!NOTE]
> No kit, com os servidores de partida na mesma máquina, o jogo pergunta "There is already an application
> running. Do you want to start another one?" toda vez que abre. É do próprio jogo, e a resposta é Sim.

### O que foi conferido no jogo, em 6 de outubro de 2026

Cliente `1.11700.452.21500`, janela de 1600 por 900, logado na conta 1, no saguão.

| O que | Resultado |
|---|---|
| O jogo reconhecido | 1.749 variáveis lidas, 231 protegidas, 9 comandos do jogo |
| Comandos de administrador pelo console | `online`, `ajuda`, `premios m249` e `funmap` responderam em português |
| Lista de missões no painel | 14 missões, pedidas em silêncio: nada apareceu no console nem no chat |
| Listas de escolha com busca | A lista de equipamentos abriu e filtrou: 33 de 171 com a palavra colete |
| Seta do mouse no saguão, console aberto | A seta do Windows à mostra, forma de seta, em 30 de 30 medições, e o console acompanhando a posição dela |
| Seta do mouse com a seta do Windows escondida | A seta do console desenhada no ponto certo, conferida na foto em 5 posições |
| Movimento pelo DirectInput | O jogo lê o mouse pelo estado do dispositivo, e o console recebeu o movimento por aí |
| Aviso das teclas | Aparece quando o jogo abre e não está mais na tela segundos depois |
| Ponte com o servidor de partida | `pausar` e `soltar` executados nos quatro servidores de partida do kit |
| Seta do mouse numa partida de verdade | Em 7 de outubro de 2026, numa partida PvE: a seta do console apareceu e acompanhou o mouse. Conferido por quem cuida do servidor; o registro mostra o console assumindo a seta quando o jogo escondeu a do Windows |

O que **não** foi conferido:

| O que | Por quê |
|---|---|
| `pausar` e `soltar` digitados dentro de uma partida | Os dois foram executados direto nos quatro servidores de partida, e já tinham sido usados pelo chat, numa partida, numa versão anterior |
| `giveitem`, `kick`, `ban` e os outros que mudam uma conta | Só nos testes a seco: no jogo eles mudariam a conta de alguém |
