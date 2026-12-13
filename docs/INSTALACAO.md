<!-- idiomas -->
<p align="right">
<a href="INSTALACAO.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="idiomas/en/INSTALACAO.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="idiomas/es/INSTALACAO.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="idiomas/ru/INSTALACAO.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="idiomas/zh/INSTALACAO.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Instalação

O projeto tem duas partes, instaladas em lugares diferentes:

| Parte | Quem instala | Onde |
|---|---|---|
| O console (`d3d9.dll`) | Cada pessoa da equipe | Na pasta do jogo dela, com alvo detectado pelo `Game.exe` |
| Os comandos de administrador | Quem cuida do servidor, uma vez | No kit do servidor |

O pacote universal contém dois alvos. O instalador escolhe pela arquitetura e pelo SHA-256 do `Game.exe`:

| Console | Build | Arquitetura | Pasta |
|---|---|---|---|
| V1 1.1.0 | `1.11700.452.21500` | x86 | `Bin32Release` |
| DEV20 2.0.0 | `1.22400.5519.45100` | x64 | `GameClient/Bin64` |

Builds fora dessa matriz são recusadas. Para adicionar outra versão, é preciso validar os executáveis e módulos exatos e compilar uma DLL compatível. A arquitetura ou a versão exibida pelo launcher, sozinhas, não comprovam compatibilidade; o instalador exige hashes conhecidos.

Para usar os dois, instale em pastas de jogo separadas. Uma pasta só pode ter uma DLL D3D9.

O console funciona sem os comandos novos, mas aí só valem os comandos que o emulador já tinha, com as
respostas em russo.

## O console

### Com o instalador

1. Baixe o pacote da versão e extraia a pasta inteira. Rodar o `INSTALAR.bat` de dentro do arquivo
   compactado não funciona: ele precisa dos arquivos que estão ao lado.
2. Feche o jogo.
3. Dois cliques em `INSTALAR.bat`.

O instalador procura a pasta do jogo nas pastas acima do pacote e em caminhos conhecidos. Se achar mais de uma, pergunta qual. Se não achar nenhuma, abre uma janela para você escolher a pasta que contém `Game.exe`.
Depois detecta V1 x86 ou DEV20 x64 e exibe o alvo antes de gravar. A opção `-Alvo` permite escolher explicitamente, mas a arquitetura e o hash precisam combinar.

Antes de gravar ele mostra o que vai fazer e pede confirmação:

```
Console WarOne
Pasta do jogo: D:\Jogo\Bin32Release
Alvo detectado: Legado x86, Warface 1.11700.452.21500
Console WarOne 1.1.0, SHA-256 de Game.exe confirmado.

A instalação da versão 1.1.0 vai:
  copiar d3d9.dll (arquivo novo)
  copiar ConsoleWarOne\dados.txt (itens, caixas e conquistas das listas de escolha)
  copiar ConsoleWarOne\painel.txt (o painel padrão)
  copiar ConsoleWarOne\config.txt (a configuração padrão)

Instalar o console nesta pasta? Digite S e Enter para continuar, ou só Enter para desistir
```

| Opção | O que faz |
|---|---|
| `INSTALAR.bat -Simular` | Mostra o que seria feito e não grava nada |
| `INSTALAR.bat -Jogo "D:\Pasta"` | Instala na pasta indicada, sem procurar |
| `INSTALAR.bat -Alvo Auto -Jogo "D:\Pasta"` | Detecta arquitetura e build do `Game.exe` |
| `INSTALAR.bat -Alvo Legado -Jogo "D:\Pasta\Bin32Release"` | Escolhe V1 x86 e confirma o hash |
| `INSTALAR.bat -Alvo DEV20 -Jogo "D:\Pasta\Bin64"` | Escolhe DEV20 x64 e confirma os módulos |
| `REMOVER.bat` | Remove e devolve a pasta do jogo ao que era |
| `REMOVER.bat -Simular` | Mostra o que seria apagado e não apaga nada |
| `REMOVER.bat -GuardarPainel` | Antes de apagar, guarda o seu `painel.txt` ao lado do `REMOVER.bat` |

### O que o instalador confere

| Situação | O que ele faz |
|---|---|
| O jogo está aberto | Para e pede para fechar. Com o jogo aberto o Windows não deixa trocar a DLL |
| Arquitetura diferente do alvo escolhido | Para antes de gravar arquivos |
| Hash de `Game.exe` desconhecido | Para sem instalar uma DLL incompatível |
| Módulo DEV20 com hash diferente | Para se `CrySystem.dll`, `CryGame.dll` ou `CryOnline.dll` não corresponderem à build validada |
| Já existe um `d3d9.dll` de outro programa | Guarda em `ConsoleWarOne\original` e devolve na remoção |
| Já existe o console de outra versão | Troca a DLL e os dados |
| Você editou o `painel.txt` ou o `config.txt` | Mantém o seu e deixa o padrão novo ao lado, em `painel.padrao.txt` ou `config.padrao.txt`, para comparar |
| O painel ou a configuração são os padrões da versão anterior, sem edição | Troca pelos da versão nova |
| Falta permissão para gravar | Para e diz para rodar como administrador |

### À mão, V1 x86

A instalação é só uma cópia. Do pacote, copie para a pasta do executável do jogo (`Bin32Release`):

```
arquivos\d3d9.dll            ->  Bin32Release\d3d9.dll
arquivos\ConsoleWarOne\      ->  Bin32Release\ConsoleWarOne\
```

Para remover, apague o `d3d9.dll` e a pasta `ConsoleWarOne`. O console não grava nada fora dela.

Para DEV20 x64, copie `arquivos\dev20-x64\d3d9.dll` e `arquivos\dev20-x64\ConsoleWarOne` para a pasta `Bin64` do jogo. O pacote mantém as duas DLLs em pastas separadas e não inclui `imagens.bin`, que é gerado localmente dos dados do jogo.

### No kit do servidor

Quando a pasta do jogo faz parte do kit do servidor (a pasta dois níveis acima tem
`_scripts\GERAR-MANIFESTO.ps1` e `_scripts\EMPACOTAR.ps1`), o instalador acrescenta a cada um desses dois
roteiros um bloco marcado:

```powershell
# >>> Console WarOne: ferramenta da equipe, nunca vai para os jogadores
$forasDeSerie += 'd3d9.dll'
$pastasDeFora += 'ConsoleWarOne'
# <<< Console WarOne
```

Com isso a DLL e a pasta do console nunca entram no manifesto que o launcher confere nem no pacote do
cliente. A remoção tira o bloco e confere pelo SHA-256 que o roteiro voltou a ser o de antes.

> [!WARNING]
> Se você monta o pacote dos jogadores de outro jeito, deixe o `d3d9.dll` e a pasta `ConsoleWarOne` de
> fora à mão. O console é ferramenta da equipe.

## Os comandos de administrador

Precisa de Python 3.8 ou mais novo na máquina do servidor. Na pasta `servidor`:

```
python instalar_ponte.py --kit "<kit legado>"                     simula a instalação (não grava nada)
python instalar_ponte.py --kit "<kit legado>" --aplicar            instala com backup reversível em <kit>\_backups
python instalar_ponte.py --kit "<kit legado>" --remover            simula a remoção
python instalar_ponte.py --kit "<kit legado>" --remover --aplicar  desfaz a instalação
python instalar_ponte.py --kit "<kit legado>" ...
```

Também é possível definir `WARONE_LEGACY_KIT` para não repetir `--kit`. Para trocar uma versão instalada por outra:
`--remover --aplicar` e depois `--aplicar`.

### O que a instalação faz, tudo dentro do kit

| Passo | Arquivos |
|---|---|
| Copia 5 arquivos novos | `admin_ponte.lua` em `Warface\Game\Scripts`; `admin_ponte.js`, `admin_ajuda.js`, `admin_nomes.js` e `admin_nomes.json` em `IgEmulator\Masterserver\scripts` |
| Cria a pasta dos pedidos | `Warface\Game\Scripts\admin_ponte` |
| Liga o script no jogo | Uma linha a mais no `main.lua` |
| Traduz e amplia os comandos | `modules\admin_cmd.js`: respostas em português, 6 comandos novos, proteção contra erro |
| Traduz o russo que sobrava | 9 arquivos do emulador, quase tudo comentário ou código desligado. Nenhuma regra muda |
| Deixa a pasta dos pedidos fora do pacote dos jogadores | Um bloco marcado em `_scripts\GERAR-MANIFESTO.ps1` e `_scripts\EMPACOTAR.ps1`, quando o kit os tem |

A remoção devolve cada arquivo ao que era. Se alguém editou um deles depois da instalação, ela desfaz só
os trechos dela e mantém a edição; no `main.lua` e no `admin_cmd.js`, que receberam trechos novos, ela
para e avisa.

### Depois de instalar ou remover

É preciso reiniciar os Masterservers e, em seguida, os servidores de partida (um servidor de partida pode
não se registrar de novo sozinho):

```
powershell -File ferramentas\reiniciar_masterservers.ps1 -Kit "<kit>" -Aplicar
powershell -File ferramentas\reiniciar_servidores_de_partida.ps1 -Aplicar
```

Os dois reiniciam cada processo com os mesmos argumentos de antes e se recusam se houver jogo aberto.

## Configuração do console

O arquivo `ConsoleWarOne\config.txt` vale na próxima vez que o jogo abrir.

| Chave | Padrão | O que é |
|---|---|---|
| `tecla_abrir` | `aspas` | Tecla que abre e fecha. Nomes: `aspas` (a tecla embaixo do Esc), `F1` a `F12`, `insert`, `home`, `end`, `pause`, `delete`, `nenhuma`, ou o número da tecla |
| `tecla_abrir_2` | `F1` | Segunda tecla padrão; também pode ser `nenhuma` para desligá-la |
| `aviso_segundos` | `5` | Por quantos segundos o aviso das teclas aparece no alto da tela quando o jogo abre. Com `0` ele não aparece |
| `escala` | `auto` | Tamanho das letras: `auto` (pela altura da tela) ou um número de 0.8 a 2.0 |
| `opacidade` | `0.94` | Opacidade da janela, de 0.3 a 1 |
| `seta_do_mouse` | `auto` | `auto` usa a seta do Windows quando o jogo a deixa à mostra e desenha a do console quando o jogo a esconde. `console` desenha sempre. `sistema` usa sempre a do Windows |
| `aviso_de_memoria` | `1500` | Limite da margem de commit disponível no Windows, em MB, não da RAM física livre. Avisa quando novas alocações podem falhar. Com `0` não avisa |
| `idioma` | `pt` | Idioma da interface: `pt`, `en`, `es`, `ru` ou `zh`. Também se troca pelo botão com a bandeira, no alto da janela, e aí vale na hora |
| `imagens` | `sim` | Mostra a imagem do item, da caixa ou da conquista nas listas do painel. `nao` desliga. Precisa do arquivo `imagens.bin` (ver abaixo) |

## As imagens das listas

Com o arquivo `imagens.bin` na pasta `ConsoleWarOne`, o painel mostra a imagem da arma, do item, da caixa ou
da conquista quando o mouse passa por uma linha da lista. Sem o arquivo o painel funciona igual, só sem
imagem.

As imagens são do jogo, por isso o arquivo não vem no pacote: cada instalação gera o seu, a partir dos
arquivos do próprio jogo.

```
python ferramentas\gerar_imagens.py GAMEDATA --saida "D:\Jogo\Bin32Release\ConsoleWarOne\imagens.bin"
```

- `GAMEDATA` é o `GameData.pak` do jogo: um `.zip` comum ou uma pasta. No DEV20 `1.22400.5519.45100`, o arquivo é um ZIP padrão e pode ser usado diretamente. Outros builds podem usar PAK customizado, que este script não descriptografa.
- Precisa de Python com o pacote Pillow numa versão que grave DXT5 (conferido com a 12.2).
- O arquivo fica com cerca de 19 MB: 917 dos 922 itens, as 27 caixas e as 432 conquistas. Na memória fica só
  o índice. A imagem é lida quando o mouse passa, e só as 12 últimas ficam guardadas.
- Depois de gerar, aperte **Recarregar** na aba Painel ou abra o jogo de novo.
- O `REMOVER.bat` apaga o arquivo junto com a pasta `ConsoleWarOne`.

## Se alguma coisa não funcionar

| O que acontece | O que olhar |
|---|---|
| O aviso das teclas não aparece quando o jogo abre | O jogo foi aberto com uma conta da equipe? Em outra conta a DLL fica desligada de propósito. Depois, veja se existe `ConsoleWarOne\registro.log`: se não existe, a DLL não foi carregada |
| O console abre e diz que não reconheceu o jogo | O `Game.exe` não é o da versão `1.11700.452.21500` |
| Um comando de administrador fica sem resposta | Você está no saguão, com a conta de administrador? Os comandos novos foram instalados no servidor e os servidores reiniciados? |
| `pausar` responde que o servidor de partida não confirmou | O servidor de partida não foi reiniciado depois da instalação dos comandos |
| A seta do mouse some com o console aberto | Escreva `seta_do_mouse = console` no `config.txt` e conte o caso, com o `registro.log` |
| O jogo fecha sozinho com erro de memória | Olhe a memória do computador. O cliente é de 32 bits e fecha quando o Windows fica sem memória para entregar |

O `registro.log` é reescrito cada vez que o jogo abre e diz o que o console reconheceu, que teclas valem
e quem está desenhando a seta do mouse. O da vez anterior fica guardado em `registro.anterior.log`, e cada um tem teto de 256 KB.
