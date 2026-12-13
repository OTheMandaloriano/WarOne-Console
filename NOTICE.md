<!-- idiomas -->
<p align="right">
<a href="NOTICE.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="docs/idiomas/en/NOTICE.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="docs/idiomas/es/NOTICE.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="docs/idiomas/ru/NOTICE.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="docs/idiomas/zh/NOTICE.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Avisos de terceiros

O código deste repositório é do projeto WarOne e está sob a licença MIT (arquivo [LICENSE](LICENSE)).
Ele usa e cita material de terceiros, listado aqui.

## Dear ImGui

A interface do console é desenhada com a [Dear ImGui](https://github.com/ocornut/imgui), versão 1.89.9,
de Omar Cornut e colaboradores, sob a licença MIT. Os arquivos estão em `dll/terceiros/imgui`, sem
alteração, com a licença original em `dll/terceiros/imgui/LICENSE.txt`.

## Fontes

O console não distribui fonte nenhuma. Ele carrega, da pasta de fontes do Windows de quem usa, a
Segoe UI e a Consolas, que são da Microsoft e já vêm no sistema. Se elas não existirem, vale a fonte
embutida da Dear ImGui.

## Ícones e bandeiras

O repositório traz em `dll/terceiros/` três materiais para a próxima versão do console. A DLL da versão
1.1.0 não usa nenhum deles.

| Material | Versão | Licença | Onde |
|---|---|---|---|
| [Font Awesome Free](https://fontawesome.com), fonte de ícones Solid | 6.7.2 | SIL OFL 1.1 na fonte, CC BY 4.0 nos ícones | `dll/terceiros/fontawesome/` |
| [IconFontCppHeaders](https://github.com/juliettef/IconFontCppHeaders), códigos dos ícones | commit `8a381189ecfe` | zlib | `dll/terceiros/iconfontcppheaders/` |
| [flag-icons](https://github.com/lipis/flag-icons), cinco bandeiras | 7.5.0 | MIT | `dll/terceiros/flag-icons/` |

## O jogo e o emulador

Este repositório não traz arquivo do jogo nem do emulador.

- **Warface** é da Crytek e dos seus publicadores. O console é uma ferramenta para a equipe de um
  servidor privado, feita para o cliente de 2015 (versão `1.11700.452.21500`).
- **IgEmulator** é o emulador de servidor em que os comandos de administrador são instalados. O
  instalador de `servidor/` altera arquivos dele no lugar onde já estão: o que fica aqui são as trocas
  (o trecho novo e a impressão digital da linha antiga), não os arquivos.
- **As imagens das listas do painel** são do jogo. O repositório traz só a ferramenta que as recorta
  (`ferramentas/gerar_imagens.py`): o arquivo `imagens.bin` é gerado em cada instalação, a partir dos
  arquivos do próprio jogo, e não é publicado.

## Nomes tirados dos textos do jogo

As listas de escolha e a documentação usam o nome que o jogo dá a cada item, caixa, conquista e
missão. Esses nomes vêm dos textos do próprio jogo e pertencem aos donos dele. Estão em:

| Arquivo | O que traz |
|---|---|
| `dll/dados/dados.txt` | itens, caixas e conquistas das listas do painel |
| `servidor/emulador/scripts/admin_nomes.json` | os mesmos nomes, para os comandos do chat |
| `servidor/dados/*.json` | itens, conquistas e ofertas da loja como o emulador os conhece |
| `docs/ITENS.md`, `docs/itens.csv`, `docs/WARBOX.md` | os guias gerados a partir deles |

> [!IMPORTANT]
> Os nomes e dados de jogo listados acima são derivados de textos do Warface e não estão cobertos pela
> licença MIT do código. A publicação deste repositório não reivindica direitos sobre o jogo nem concede
> licença sobre esse material; Warface pertence aos seus titulares.
