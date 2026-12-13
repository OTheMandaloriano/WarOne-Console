<!-- idiomas -->
<p align="right">
<a href="AGENTS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="docs/idiomas/en/AGENTS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="docs/idiomas/es/AGENTS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="docs/idiomas/ru/AGENTS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="docs/idiomas/zh/AGENTS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Guia para agentes de IA e para quem chega agora

Leia isto antes de mexer. Ele diz o que o projeto é, onde cada coisa mora, como conferir uma mudança e o
que nunca fazer.

## O projeto em uma frase

Console e painel na tela do jogo para a equipe de um servidor privado de Warface. O repositório mantém o cliente
legado de 2015 x86 (`1.11700.452.21500`) e um alvo separado DEV20 x64 (`1.22400.5519.45100`), além dos comandos
administrativos em português no emulador.

## Onde cada coisa mora

| Você quer mexer em | Vá para |
|---|---|
| O que aparece na tela (abas, controles, textos) | `dll/src/interface.cpp` |
| Teclas, bloqueio do jogo, seta do mouse | `dll/src/entrada.cpp` |
| A conversa com o jogo (variáveis, comandos, respostas) | `dll/src/motor.cpp` (legado), `dll/src/motor_dev20.cpp` (DEV20) |
| O painel padrão e a leitura do `painel.txt` | `dll/src/painel.cpp` |
| A configuração padrão e o registro | `dll/src/registro.cpp` |
| Quem liga o overlay por conta | Legado: `CONTAS_DA_EQUIPE` em `dll/src/comum.h`; DEV20: hash/build no proxy, com autorização de `admin_cmd` no Masterserver |
| As versões dos consoles | `dll/src/versao.h` (V1), `dll/src/versao_dev20.h` (DEV20) |
| Builds reconhecidas e versão do pacote | `instalador/alvos.json` |
| A descrição e os exemplos de um comando | Legado: `servidor/emulador/scripts/admin_ajuda.js`; DEV20: `XmppServer/Masterserver/modules/admin_cmd.js` |
| As respostas dos comandos do emulador | Legado: `TROCAS_CMD`, em `servidor/instalar_ponte.py`; DEV20: `XmppServer/Masterserver/modules/admin_cmd.js` |
| Um comando de partida novo | `servidor/README.md`, seção "Acrescentar um comando de partida" |
| As listas de itens, caixas e conquistas | Legado: `servidor/ferramentas/gerar_lista_de_itens.py`; DEV20: `ferramentas/gerar_dados_dev20.py` |
| Instalar e remover o console | `instalador/Instalar-Console.ps1` |

A explicação de como as peças se encaixam está em [docs/ARQUITETURA.md](docs/ARQUITETURA.md).

## Alvos de cliente

- `dll/compilar.bat` compila o cliente legado x86. `dll/compilar-dev20.bat "<workspace>"` compila o cliente DEV20 x64; se GameClient e XmppServer estiverem ao lado do checkout, o workspace é detectado.
- `ferramentas/empacotar.ps1` monta um pacote universal V1/DEV20; não inclui PAKs nem `imagens.bin`.
- `proxy.cpp` e `motor.cpp` continuam sendo somente da build antiga. O alvo atual usa `proxy_dev20.cpp`, `proxy64_thunks.asm` e `motor_dev20.cpp`.
- A identidade, os hashes, os tamanhos de imagem, os RVAs e os slots confirmados do DEV20 ficam em `dll/src/dev20_build.h`. Não copie endereços da build x86.
- A lista DEV20 do painel é gerada a partir de `<workspace>/XmppServer/Masterserver/cache_json/items.json`, dos XMLs DEV20 e do `Portuguese.pak`; não reutilize `dll/dados/dados.txt` do cliente legado.
- O dispatcher ativo é `XmppServer/Masterserver/modules/admin_cmd.js`. `pausar` e `soltar` dependem de uma ponte validada no servidor dedicado; não os descreva como executáveis enquanto essa ponte não existir.

## Como conferir uma mudança

```
powershell -File dll\testes\rodar_teste.ps1                   compila a DLL e testa fora do jogo
.\dll\compilar-dev20.bat "<workspace>"                     compila e empacota o alvo x64 DEV20
powershell -File ferramentas\empacotar.ps1                    monta o pacote universal e o SHA-256
powershell -File instalador\testes\testar_instalador.ps1      instala e remove numa pasta de mentira
python servidor\testes\teste_instalador.py --kit "<kit>"       os comandos, numa cópia dos arquivos do kit
python servidor\testes\teste_ponte.py                         a ponte com o servidor de partida
python ferramentas\conferir.py                                dado pessoal, segredo e codificação
python ferramentas\idiomas.py                                 as traduções acompanham os originais
```

Todos terminam com `RESULTADO: tudo certo` ou dizem o que falhou. Rode os que a sua mudança toca, e o
`conferir.py` sempre. O que cada um confere, e como testar dentro do jogo, está em
[docs/TESTES.md](docs/TESTES.md).

## Regras que não se negociam

1. **Nenhum dado pessoal no repositório.** Nome de pessoa, usuário do computador, nome da máquina, caminho
   dentro da pasta de usuário, e-mail. Vale para código, comentário, documentação, imagem e mensagem de
   commit. O `conferir.py` procura.
2. **Nenhum segredo.** Senha, token, chave, endereço de servidor. Nunca mostre a linha de comando do jogo
   nem o conteúdo dos arquivos de login do kit: eles trazem a senha da conta.
3. **Nada é dado como pronto sem conferir.** Diga o que foi testado, onde, e o que não foi. Teste fora do
   jogo não é teste no jogo.
4. **Nenhum arquivo do jogo é alterado pelo console.** A DLL acompanha tabelas de funções e troca um
   endereço guardado num objeto. Não escreva em código do jogo.
5. **Mexer no kit só com simulação antes, cópia de segurança e remoção que devolve o que havia.** Os dois
   instaladores já fazem assim: mantenha.
6. **Fiel ao jogo original.** Não mude chance, preço nem regra do jogo sem pedido explícito de quem cuida
   do servidor.
7. **O console é da equipe.** O `d3d9.dll` e a pasta `ConsoleWarOne` nunca vão para os jogadores.

## Escrita

- Português do Brasil **com acentos**, em tudo: código, comentários, mensagens e documentação.
- **Sem travessão e sem meia-risca.** Use vírgula, parênteses ou dois-pontos.
- Diga o que a coisa é e por quê. Nada de diário de obra na documentação: o que mudou vai no
  `CHANGELOG.md`.
- Números medidos no lugar de adjetivos.

## A documentação em cinco idiomas

O original de cada documento é em português do Brasil e fica onde sempre ficou. As traduções para inglês,
espanhol, russo e chinês simplificado ficam em `docs/idiomas/`:

```
docs/idiomas/README.en.md, README.es.md, README.ru.md, README.zh.md    o README
docs/idiomas/en/, es/, ru/, zh/                                         os outros documentos, com o mesmo nome nos quatro
```

- **Mudou um documento, mude os cinco, no mesmo commit.** Tradução desatualizada é pior que tradução
  nenhuma: cada leitor confia na que lê.
- `python ferramentas\idiomas.py` confere se cada tradução tem a estrutura do original (títulos, blocos de
  código, tabelas, listas) e se os links existem. Com `--atualizar` ele regrava a fileira de bandeiras de
  cada documento e a tabela de documentos dos README: essas duas não se escrevem à mão.
- Escreva como um nativo escreveria, não palavra por palavra. A regra do travessão vale nos cinco idiomas.
- Nomes de comando, de arquivo e de pasta não se traduzem. Explique o que significam.
- `docs/ITENS.md` e `docs/WARBOX.md` são catálogos gerados e mantêm os nomes/dados do jogo em português. As guias localizadas em `docs/idiomas/<idioma>/` traduzem as instruções e apontam para a lista completa; não traduza nomes internos nem IDs.
- Os modelos de issue e de pull request de `.github/` existem só em português: o GitHub usa um só.
- **O texto da tela também existe nos cinco idiomas.** Tudo o que a DLL escreve na janela passa por
  `T("texto em português")` e tem a sua linha na tabela de `dll/src/idiomas.cpp`, com as cinco versões.
  Texto novo sem linha na tabela aparece em português nos outros idiomas. As bandeiras do seletor ficam em
  `dll/src/bandeiras.h`, que não se edita à mão: quem gera é `python ferramentas\gerar_bandeiras.py`.

## Armadilhas já pisadas

| Armadilha | O que fazer |
|---|---|
| Num `heredoc` do bash a barra invertida some (`\n`, `\r`, `\\`, caminhos do Windows) | Escreva o arquivo com uma ferramenta de arquivo, ou monte a barra com `chr(92)` |
| `.ps1` com acento e sem a marca de UTF-8 | O Windows PowerShell 5.1 lê como ANSI e estraga o acento. `conferir.py --corrigir` põe a marca |
| `.bat` com letra acentuada | O `cmd` estraga. Arquivo `.bat` fica em ASCII: escolha palavras sem acento |
| Os roteiros do kit (`_scripts\*.ps1`) são ASCII, sem marca e com CRLF | O que entra neles segue igual. Os instaladores escrevem byte a byte |
| O chat do jogo não desfaz o código do apóstrofo nem o das aspas | Texto que vai para o chat não usa esses sinais e não passa de 110 letras |
| A biblioteca da interface arredonda para baixo o tamanho da seta do mouse ao aplicar a escala | Com a escala menor que 1 ele vira zero e a seta some. `interface.cpp` fixa o mínimo; não tire |
| Pôr a letra do título antes de abrir a janela e tirar depois de abrir | O texto vira retângulo cheio. Cada janela tem a própria pilha de letras |
| A cópia da tabela de funções do Direct3D com só as 119 entradas públicas | O jogo quebra na primeira apresentação. São 320 |
| O jogo pergunta "There is already an application running" quando os servidores de partida estão na mesma máquina | É do próprio jogo. A resposta é Sim |
| Um servidor de partida pode não se registrar de novo depois de reiniciar os Masterservers | Reinicie os servidores de partida também |
| A máquina de desenvolvimento tem pouca memória | Não compile nem rode análise pesada com uma partida aberta |

## O que fica fora do repositório

- `dll/saida/`: tudo o que a compilação gera, incluindo a DLL. Ela sai nos pacotes de versão.
- `pacotes/`: os pacotes montados por `ferramentas/empacotar.ps1`.
- Qualquer arquivo do jogo, do emulador ou do kit.

## Commits

Título no formato `[categoria] descrição`, em português, sem assinatura de ferramenta. As categorias e um
exemplo estão em [CONTRIBUTING.md](.github/CONTRIBUTING.md).
