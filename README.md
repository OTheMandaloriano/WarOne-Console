<div align="center">

<a href="README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=26" alt="Português" title="Português" /></a>
&nbsp;
<a href="docs/idiomas/README.en.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=26" alt="English" title="English" /></a>
&nbsp;
<a href="docs/idiomas/README.es.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=26" alt="Español" title="Español" /></a>
&nbsp;
<a href="docs/idiomas/README.ru.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=26" alt="Русский" title="Русский" /></a>
&nbsp;
<a href="docs/idiomas/README.zh.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=26" alt="中文" title="中文" /></a>

# Console WarOne

**Console e painel na tela do jogo para a equipe de um servidor privado de Warface**

> **Dois alvos:** o pacote universal detecta a build do `Game.exe` e instala a DLL compatível. O V1 usa x86; o DEV20 usa x64. Para ter os dois, instale em cada pasta de jogo separadamente. Veja [DEV20](docs/DEV20.md) e [Instalação](docs/INSTALACAO.md).

[![C++](https://img.shields.io/badge/C%2B%2B-MSVC_x86_%2B_x64-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](dll/)
[![Dear ImGui](https://img.shields.io/badge/Dear_ImGui-1.89.9-1F6FEB?style=for-the-badge)](NOTICE.md)
[![Direct3D 9](https://img.shields.io/badge/Direct3D-9-0078D6?style=for-the-badge&logo=windows11&logoColor=white)](docs/ARQUITETURA.md)
[![Node.js](https://img.shields.io/badge/Node.js-emulador-339933?style=for-the-badge&logo=nodedotjs&logoColor=white)](servidor/)
[![Python](https://img.shields.io/badge/Python-ferramentas-3776AB?style=for-the-badge&logo=python&logoColor=white)](servidor/ferramentas/)
[![PowerShell](https://img.shields.io/badge/PowerShell-instalador-5391FE?style=for-the-badge&logo=powershell&logoColor=white)](instalador/)

[![Pacote](https://img.shields.io/badge/pacote-2.0.0--rc.3-00D96A?style=flat-square)](CHANGELOG.md)
[![Jogo](https://img.shields.io/badge/jogo-V1_x86_%7C_DEV20_x64-F97316?style=flat-square)](#a-qual-jogo-serve)
[![Plataforma](https://img.shields.io/badge/plataforma-Windows_10_%7C_11-0078D6?style=flat-square)](docs/INSTALACAO.md)
[![Testes](https://img.shields.io/badge/testes-DLL_%7C_instalador_%7C_servidor-22C55E?style=flat-square)](docs/TESTES.md)
[![Idiomas](https://img.shields.io/badge/idiomas-PT_%7C_EN_%7C_ES_%7C_RU_%7C_ZH-8B5CF6?style=flat-square)](docs/idiomas/)
[![Licença](https://img.shields.io/badge/licen%C3%A7a-MIT-EAB308?style=flat-square)](LICENSE)

<br>

<img src="docs/imagens/pt/painel.jpg" alt="A aba Painel do Console WarOne, aberta por cima do saguão do jogo" width="900" />

</div>

---

O Console WarOne abre sobre as builds compatíveis do Warface, pela tecla configurada ou F1. Ele combina um
**console**, para consultar variáveis e enviar comandos de administrador, com um **painel** de botões, listas
e barras para as mesmas tarefas.

Ele tem duas partes, que funcionam juntas:

| Parte | Onde roda | O que é |
|---|---|---|
| **Console V1** ([dll/](dll/)) | Warface legado x86 | `d3d9.dll` 1.1.0 para `1.11700.452.21500` |
| **Console DEV20** ([docs/DEV20.md](docs/DEV20.md)) | Warface DEV20 x64 | `d3d9.dll` 2.0.0 para `1.22400.5519.45100` |
| **Os comandos** ([servidor/](servidor/)) | No emulador e no servidor de partida | Comandos de administrador por build, com ajuda e exemplos |

**[Imagens](#imagens) · [O que faz](#o-que-faz) · [A qual jogo serve](#a-qual-jogo-serve) · [Instalar e remover](#instalar-e-remover) · [Como usar](#como-usar) · [Quem tem acesso](#quem-tem-acesso) · [Limitações](#limitacoes) · [Organização](#organizacao) · [Para quem desenvolve](#para-quem-desenvolve) · [Documentação](#documentacao) · [Próximos passos](#proximos-passos)**

---

<a name="imagens"></a>

<h2><img src="https://api.iconify.design/solar/gallery-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Imagens</h2>

As imagens foram tiradas dentro do jogo, no saguão, pelo roteiro de teste do próprio console.

| Console: comandos de administrador | Console: variáveis do jogo |
|---|---|
| <img src="docs/imagens/pt/console-administrador.jpg" alt="Console: comandos de administrador" /> | <img src="docs/imagens/pt/console-variaveis.jpg" alt="Console: variáveis do jogo" /> |

| Painel | Chances das caixas |
|---|---|
| <img src="docs/imagens/pt/painel.jpg" alt="Painel" /> | <img src="docs/imagens/pt/painel-chances.jpg" alt="Chances das caixas" /> |

| Armas com imagem | Outra arma |
|---|---|
| <img src="docs/imagens/pt/painel-arma-1.jpg" alt="Armas com imagem" /> | <img src="docs/imagens/pt/painel-arma-2.jpg" alt="Outra arma" /> |

| Equipamentos com imagem | Outro equipamento |
|---|---|
| <img src="docs/imagens/pt/painel-equipamento-1.jpg" alt="Equipamentos com imagem" /> | <img src="docs/imagens/pt/painel-equipamento-2.jpg" alt="Outro equipamento" /> |

| Caixas | Conquistas |
|---|---|
| <img src="docs/imagens/pt/painel-caixa.jpg" alt="Caixas" /> | <img src="docs/imagens/pt/painel-conquista.jpg" alt="Conquistas" /> |

| Missões vindas do servidor | Troca de idioma |
|---|---|
| <img src="docs/imagens/pt/painel-missoes.jpg" alt="Missões vindas do servidor" /> | <img src="docs/imagens/pt/idiomas.jpg" alt="Troca de idioma" /> |

<details>
<summary><b>Mais imagens: ajustes, variáveis, ajuda e o aviso de abertura</b></summary>

<br>

| Ajustes do jogo | Variáveis |
|---|---|
| <img src="docs/imagens/pt/painel-ajustes.jpg" alt="Ajustes do jogo" /> | <img src="docs/imagens/pt/variaveis.jpg" alt="Variáveis" /> |

<img src="docs/imagens/pt/ajuda.jpg" alt="Ajuda" width="900" />

O aviso das teclas aparece no alto da tela quando o jogo abre e some sozinho em 5 segundos:

<img src="docs/imagens/pt/aviso-de-abertura.jpg" alt="Aviso das teclas no alto da tela" width="600" />

</details>

---

<a name="o-que-faz"></a>

<h2><img src="https://api.iconify.design/solar/widget-5-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;O que faz</h2>

<table>
<tr>
<td width="50%" valign="top">

**Console**

- Mostra e muda as **1.749 variáveis** do console do jogo: `cl_fov` mostra o valor, `cl_fov 80` muda
- Completa o nome com Tab e repete o que já foi digitado com a seta para cima
- Manda os comandos de administrador ao servidor: `pausar` vale o mesmo que `/remote pausar` no chat
- Mostra a resposta do servidor no próprio console

</td>
<td width="50%" valign="top">

**Painel**

- Botões, caixas de marcar, barras e listas definidos num arquivo de texto que a equipe edita
- **Nada de decorar nome interno**: 350 armas, 171 equipamentos, 27 caixas e 432 conquistas se escolhem
  numa lista com busca; as missões vêm do servidor
- Só o apelido do jogador e os valores (quantidade, prazo) são digitados
- Na entrega de item, passar o mouse no botão mostra a linha exata que vai ser enviada
- Passar o mouse numa linha da lista mostra a imagem da arma, do item, da caixa ou da conquista
- As chances de cada caixa se ajustam numa tela do painel, com o valor original ao lado e um botão para voltar ao que o jogo traz

</td>
</tr>
<tr>
<td width="50%" valign="top">

**Comandos de administrador**

- V1: 17 comandos. DEV20: 20 nomes canônicos na ajuda e 5 aliases de despacho.
- `pausar` e `soltar` param e soltam os inimigos da partida
- `item` procura um item pelo nome; `giveitem` entrega
- `premios` mostra os prêmios de qualquer caixa e a chance de cada um

</td>
<td width="50%" valign="top">

**Discreto e fácil de tirar**

- O aviso das teclas some sozinho; fechado, o console não desenha nada
- Só liga nas contas da equipe; em qualquer outra conta fica desligado
- Instala e remove com dois cliques, e a remoção devolve a pasta do jogo ao que era, byte a byte
- Nenhum arquivo do jogo é alterado

</td>
</tr>
</table>

---

<a name="a-qual-jogo-serve"></a>

<h2><img src="https://api.iconify.design/solar/target-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;A qual jogo serve</h2>

| Alvo | Build | Arquitetura | Pasta do executável |
|---|---|---|---|
| Console V1 1.1.0 | `1.11700.452.21500` | x86 | `Bin32Release` |
| Console DEV20 2.0.0 | `1.22400.5519.45100` | x64 | `GameClient/Bin64` |

O instalador escolhe o alvo pela identidade do `Game.exe`. A tabela seguinte detalha o alvo V1 legado.

### Detalhes do cliente legado V1

| | |
|---|---|
| **Jogo** | Warface, cliente de 2015 distribuído no Brasil |
| **Versão** | `1.11700.452.21500` |
| **Executável** | `Bin32Release\Game.exe`, de 32 bits |
| **Servidor** | IgEmulator, com o emulador e o servidor de partida na mesma máquina |

> [!IMPORTANT]
> Cada DLL valida a identidade da própria build antes de usar endereços do jogo. O instalador confere a arquitetura e o SHA-256 do `Game.exe`; builds desconhecidas são recusadas sem alterar a pasta.

---

<a name="instalar-e-remover"></a>

<h2><img src="https://api.iconify.design/solar/download-minimalistic-bold.svg?color=%2322C55E&width=26" align="top" /> &nbsp;Instalar e remover</h2>

### O console, no jogo de quem é da equipe

1. Baixe o pacote da versão em [Releases](https://github.com/OTheMandaloriano/WarOne-Console/releases)
   e extraia para uma pasta qualquer.
2. Feche o jogo.
3. Dois cliques em **`INSTALAR.bat`**. Ele procura a pasta do jogo (se não achar, abre uma janela para
   você escolher), mostra o que vai fazer e pede confirmação.

Para tirar: dois cliques em **`REMOVER.bat`**. A pasta do jogo volta a ser exatamente o que era antes.

O instalador detecta V1 x86 ou DEV20 x64 pela build selecionada. Para ter os dois consoles, rode-o uma vez para cada pasta de jogo. A seleção pode ser explícita:

```
INSTALAR.bat -Alvo Legado -Jogo "<pasta Bin32Release>"
INSTALAR.bat -Alvo DEV20 -Jogo "<pasta Bin64>"
INSTALAR.bat -Alvo Auto -Jogo "<pasta do jogo>"
```

O que entra na pasta selecionada é só isto. O exemplo mostra a V1; no DEV20, a pasta base é `Bin64`:

```
Bin32Release\
  d3d9.dll                    a DLL do console
  ConsoleWarOne\
    dados.txt                 itens, caixas e conquistas das listas de escolha
    painel.txt                o painel (você pode editar)
    config.txt                teclas, tamanho, opacidade, seta do mouse (você pode editar)
    instalacao.json           o que foi instalado, para a remoção desfazer exatamente isso
    registro.log              criado pelo console quando o jogo abre
```

### Os comandos, no servidor

Precisa de Python 3. Dentro da pasta `servidor`:

```
python instalar_ponte.py --kit "<kit>"                 simula e mostra o que mudaria
python instalar_ponte.py --kit "<kit>" --aplicar       instala com backup reversível em <kit>\_backups
```

Depois é preciso reiniciar os Masterservers e, em seguida, os servidores de partida.

O passo a passo completo, a instalação à mão e o que cada instalador confere estão em
[docs/INSTALACAO.md](docs/INSTALACAO.md).

---

<a name="como-usar"></a>

<h2><img src="https://api.iconify.design/solar/keyboard-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Como usar</h2>

| Tecla | O que faz |
|---|---|
| Aspas (a tecla embaixo do Esc) ou F1 | Abre e fecha o console |
| Esc | Fecha |
| Tab | Completa o nome da variável ou do comando |
| Seta para cima e para baixo | Repete o que já foi digitado |
| Shift + aspas, com o console aberto | Escreve as aspas em vez de fechar |

Na aba **Console**:

```
cl_fov                          mostra o valor da variável
cl_fov 80                       muda a variável
ajuda                           lista os comandos de administrador
ajuda giveitem                  explica um comando e mostra exemplos
pausar                          para os inimigos da partida da sua sala
item m249                       procura itens com esse nome
giveitem Fulano ar01_shop e 7d  entrega a arma por 7 dias
premios m249                    mostra os prêmios da caixa e a chance de cada um
```

Na aba **Painel** as mesmas coisas estão em botões. O painel é um arquivo de texto, `painel.txt`,
que você edita no Bloco de Notas: [docs/PAINEL.md](docs/PAINEL.md) explica cada tipo de controle.

Todos os comandos de administrador, com exemplos, estão em [docs/COMANDOS.md](docs/COMANDOS.md).
A lista de itens está em [docs/ITENS.md](docs/ITENS.md) e a das caixas, com a chance de cada prêmio,
em [docs/WARBOX.md](docs/WARBOX.md).

---

<a name="quem-tem-acesso"></a>

<h2><img src="https://api.iconify.design/solar/shield-keyhole-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;Quem tem acesso</h2>

O console é ferramenta da equipe. Três coisas, uma independente da outra, impedem que ele vire
vantagem para um jogador:

| Barreira | Como funciona |
|---|---|
| **O arquivo não é distribuído** | O instalador acrescenta o `d3d9.dll` e a pasta `ConsoleWarOne` à lista do que nunca entra no manifesto nem no pacote dos jogadores |
| **A DLL só liga nas contas da equipe** | Ela lê a conta com que o jogo foi aberto. Fora das contas 1 e 2 ela só repassa o Direct3D: não desenha, não lê teclado e não grava arquivo |
| **Quem manda é o servidor** | Todo comando de administrador é conferido no servidor, pela conta que está logada. Conta que não é de administrador é desconectada, com ou sem o console |

> [!WARNING]
> A segunda barreira é conveniência, não segurança: alguém com conhecimento técnico consegue alterar
> uma DLL. O que protege o servidor é a terceira. O console não dá a ninguém um poder que o servidor
> já não tenha dado à conta: as variáveis protegidas do jogo continuam protegidas, e os comandos
> continuam sendo recusados para quem não é da equipe.

Os detalhes e o que fazer se o arquivo vazar estão em [SECURITY.md](.github/SECURITY.md).

---

<a name="limitacoes"></a>

<h2><img src="https://api.iconify.design/solar/danger-triangle-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;Limitações conhecidas</h2>

| Limitação | Por quê |
|---|---|
| Só as builds listadas em `instalador/alvos.json` | O instalador confere arquitetura e SHA-256. Builds fora do manifesto são recusadas antes de gravar |
| 231 das 1.749 variáveis não mudam | São as protegidas do jogo: ele só deixa mudar em modo de desenvolvimento. O console avisa e o valor fica como estava |
| `pausar` e `soltar` precisam do emulador e do servidor de partida na mesma máquina | A conversa entre os dois é por arquivo |
| A ajuda do servidor e os nomes originais dos itens permanecem em português | Os guias de consulta estão nos cinco idiomas; a interface e as respostas traduzidas usam o idioma escolhido |
| `screen` só faz o pedido | O emulador não recebe nem guarda a imagem |
| O `d3d9.dll` não é assinado | Um antivírus pode desconfiar de uma DLL com esse nome. Ela se identifica nas propriedades do arquivo como Console WarOne |
| Não convive com outro `d3d9.dll` na pasta | Só cabe um. O instalador guarda o que existia e devolve na remoção |
| A lista de missões só chega no saguão | Ela vem do servidor, e antes do saguão a conta ainda não está conectada |
| As imagens das listas não acompanham o console | São do jogo: cada instalação gera o seu `imagens.bin` com `ferramentas\gerar_imagens.py`. Sem o arquivo o painel funciona igual, só sem imagem |

---

<a name="organizacao"></a>

<h2><img src="https://api.iconify.design/solar/folder-with-files-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Organização</h2>

```
INSTALAR.bat, REMOVER.bat   instalam e removem o console na pasta do jogo
dll/                        o console: a DLL que roda dentro do jogo
  src/                      código (um arquivo por assunto: janela e mouse, jogo, painel, interface)
  dados/                    o que vai para a pasta do jogo: listas, painel e configuração padrão
  terceiros/imgui/          Dear ImGui 1.89.9, sem alteração
  testes/                   programa que imita o jogo e roteiro que fotografa cada aba
  compilar.bat              alvo legado x86
  compilar-dev20.bat        alvo DEV20 x64, workspace informado ou detectado
servidor/                   os comandos de administrador
  emulador/scripts/         arquivos novos do emulador (ajuda, nomes, ponte)
  jogo/Scripts/             o script que roda dentro do servidor de partida
  instalar_ponte.py         instala e remove no kit, com cópia de segurança
  ferramentas/              gera as listas e os guias, reinicia os servidores
  testes/                   testes a seco, sem jogo e sem servidor
instalador/                 instalador universal, manifesto alvos.json e teste
ferramentas/                conferência de higiene, conferência das traduções e montagem do pacote de versão
docs/                       guias de uso, arquitetura, testes e as imagens
  idiomas/                  o README e os guias em inglês, espanhol, russo e chinês
```

---

<a name="para-quem-desenvolve"></a>

<h2><img src="https://api.iconify.design/solar/code-square-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Para quem desenvolve</h2>

Precisa do Visual Studio com C++ x86 e x64, MASM e Python 3. O build DEV20 aceita a pasta do workspace como argumento; se o checkout estiver ao lado de `GameClient` e `XmppServer`, ele a detecta.

```
dll\compilar.bat                                         gera o alvo legado x86
dll\compilar-dev20.bat "<workspace>"                    gera o alvo DEV20 x64
powershell -File dll\testes\rodar_teste.ps1              compila e testa fora do jogo
powershell -File instalador\testes\testar_instalador.ps1 testa instalar e remover numa pasta de mentira
python servidor\testes\teste_instalador.py --kit "<kit>" testa os comandos numa cópia do kit
python ferramentas\conferir.py                           confere dado pessoal, segredo e codificação
python ferramentas\idiomas.py                            confere se as traduções acompanham os originais
powershell -File ferramentas\empacotar.ps1               monta o pacote universal e o SHA-256 em pacotes\
```

| Documento | Para quê |
|---|---|
| [docs/ARQUITETURA.md](docs/ARQUITETURA.md) | Como o console entra no jogo e como os comandos chegam ao servidor de partida |
| [docs/TESTES.md](docs/TESTES.md) | O que cada teste confere e o que foi conferido dentro do jogo |
| [AGENTS.md](AGENTS.md) | Regras do repositório para agentes de IA e para quem chega agora |
| [CONTRIBUTING.md](.github/CONTRIBUTING.md) | Como propor uma mudança e como escrever o commit |
| [CHANGELOG.md](CHANGELOG.md) | O que mudou em cada versão |

---

<a name="documentacao"></a>

<h2><img src="https://api.iconify.design/solar/book-2-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Documentação</h2>

Cada documento existe nos cinco idiomas. O original é o em português.

<!-- documentos -->
| Documento | <img src="https://api.iconify.design/flag/br-4x3.svg?width=20" alt="Português" title="Português" /> | <img src="https://api.iconify.design/flag/us-4x3.svg?width=20" alt="English" title="English" /> | <img src="https://api.iconify.design/flag/es-4x3.svg?width=20" alt="Español" title="Español" /> | <img src="https://api.iconify.design/flag/ru-4x3.svg?width=20" alt="Русский" title="Русский" /> | <img src="https://api.iconify.design/flag/cn-4x3.svg?width=20" alt="中文" title="中文" /> |
|---|:-:|:-:|:-:|:-:|:-:|
| Instalação | [pt](docs/INSTALACAO.md) | [en](docs/idiomas/en/INSTALACAO.md) | [es](docs/idiomas/es/INSTALACAO.md) | [ru](docs/idiomas/ru/INSTALACAO.md) | [zh](docs/idiomas/zh/INSTALACAO.md) |
| O painel | [pt](docs/PAINEL.md) | [en](docs/idiomas/en/PAINEL.md) | [es](docs/idiomas/es/PAINEL.md) | [ru](docs/idiomas/ru/PAINEL.md) | [zh](docs/idiomas/zh/PAINEL.md) |
| Comandos de administrador | [pt](docs/COMANDOS.md) | [en](docs/idiomas/en/COMANDOS.md) | [es](docs/idiomas/es/COMANDOS.md) | [ru](docs/idiomas/ru/COMANDOS.md) | [zh](docs/idiomas/zh/COMANDOS.md) |
| Arquitetura | [pt](docs/ARQUITETURA.md) | [en](docs/idiomas/en/ARQUITETURA.md) | [es](docs/idiomas/es/ARQUITETURA.md) | [ru](docs/idiomas/ru/ARQUITETURA.md) | [zh](docs/idiomas/zh/ARQUITETURA.md) |
| Testes | [pt](docs/TESTES.md) | [en](docs/idiomas/en/TESTES.md) | [es](docs/idiomas/es/TESTES.md) | [ru](docs/idiomas/ru/TESTES.md) | [zh](docs/idiomas/zh/TESTES.md) |
| Estado e próximos passos | [pt](docs/ESTADO.md) | [en](docs/idiomas/en/ESTADO.md) | [es](docs/idiomas/es/ESTADO.md) | [ru](docs/idiomas/ru/ESTADO.md) | [zh](docs/idiomas/zh/ESTADO.md) |
| Segurança | [pt](.github/SECURITY.md) | [en](docs/idiomas/en/SECURITY.md) | [es](docs/idiomas/es/SECURITY.md) | [ru](docs/idiomas/ru/SECURITY.md) | [zh](docs/idiomas/zh/SECURITY.md) |
| Como contribuir | [pt](.github/CONTRIBUTING.md) | [en](docs/idiomas/en/CONTRIBUTING.md) | [es](docs/idiomas/es/CONTRIBUTING.md) | [ru](docs/idiomas/ru/CONTRIBUTING.md) | [zh](docs/idiomas/zh/CONTRIBUTING.md) |
| Código de conduta | [pt](.github/CODE_OF_CONDUCT.md) | [en](docs/idiomas/en/CODE_OF_CONDUCT.md) | [es](docs/idiomas/es/CODE_OF_CONDUCT.md) | [ru](docs/idiomas/ru/CODE_OF_CONDUCT.md) | [zh](docs/idiomas/zh/CODE_OF_CONDUCT.md) |
| Licença MIT | [pt](docs/LICENCA.md) | [en](docs/idiomas/en/LICENCA.md) | [es](docs/idiomas/es/LICENCA.md) | [ru](docs/idiomas/ru/LICENCA.md) | [zh](docs/idiomas/zh/LICENCA.md) |
| Histórico de mudanças | [pt](CHANGELOG.md) | [en](docs/idiomas/en/CHANGELOG.md) | [es](docs/idiomas/es/CHANGELOG.md) | [ru](docs/idiomas/ru/CHANGELOG.md) | [zh](docs/idiomas/zh/CHANGELOG.md) |
| Avisos de terceiros | [pt](NOTICE.md) | [en](docs/idiomas/en/NOTICE.md) | [es](docs/idiomas/es/NOTICE.md) | [ru](docs/idiomas/ru/NOTICE.md) | [zh](docs/idiomas/zh/NOTICE.md) |
| Guia para agentes de IA | [pt](AGENTS.md) | [en](docs/idiomas/en/AGENTS.md) | [es](docs/idiomas/es/AGENTS.md) | [ru](docs/idiomas/ru/AGENTS.md) | [zh](docs/idiomas/zh/AGENTS.md) |
| A pasta dll | [pt](dll/README.md) | [en](docs/idiomas/en/DLL.md) | [es](docs/idiomas/es/DLL.md) | [ru](docs/idiomas/ru/DLL.md) | [zh](docs/idiomas/zh/DLL.md) |
| A pasta servidor | [pt](servidor/README.md) | [en](docs/idiomas/en/SERVIDOR.md) | [es](docs/idiomas/es/SERVIDOR.md) | [ru](docs/idiomas/ru/SERVIDOR.md) | [zh](docs/idiomas/zh/SERVIDOR.md) |
| Lista de itens (guia traduzido; catálogo com nomes do jogo em português) | [pt](docs/ITENS.md) | [en](docs/idiomas/en/ITENS.md) | [es](docs/idiomas/es/ITENS.md) | [ru](docs/idiomas/ru/ITENS.md) | [zh](docs/idiomas/zh/ITENS.md) |
| Caixas e chances (guia traduzido; catálogo com nomes do jogo em português) | [pt](docs/WARBOX.md) | [en](docs/idiomas/en/WARBOX.md) | [es](docs/idiomas/es/WARBOX.md) | [ru](docs/idiomas/ru/WARBOX.md) | [zh](docs/idiomas/zh/WARBOX.md) |
<!-- /documentos -->

---

<a name="proximos-passos"></a>

<h2><img src="https://api.iconify.design/solar/map-arrow-right-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Próximos passos</h2>

| O que | Situação |
|---|---|
| Escolher a missão e iniciar pelo painel, com as cooperativas e a imagem de cada missão | Planejado |
| Remover itens por jogador, por evento e por campanha | Planejado |
| Funções de teste para a equipe (sem dano, concluir missão) | Em estudo |

O detalhe de cada item, e o que falta além destes, está em [Estado e próximos passos](docs/ESTADO.md).

---

<a name="licenca"></a>

<h2><img src="https://api.iconify.design/solar/document-text-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Licença e créditos</h2>

O código do projeto usa MIT. Consulte o [resumo em português](docs/LICENCA.md) e o [texto legal oficial](LICENSE).
A interface usa [Dear ImGui](https://github.com/ocornut/imgui), também MIT. O jogo, o emulador e os nomes
tirados dos textos do jogo pertencem aos donos deles; [NOTICE.md](NOTICE.md) explica as atribuições.
