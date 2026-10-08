<!-- idiomas -->
<p align="right">
<a href="../../PAINEL.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="PAINEL.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/PAINEL.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/PAINEL.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/PAINEL.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# The panel

The **Painel** (panel) tab is built from a text file: `ConsoleWarOne\painel.txt`, in the folder of the game
executable. You edit it in Notepad, save, and press **Recarregar** (reload) in the Painel tab. There is no
need to close the game.

The default panel is in [dll/dados/painel.txt](../../../dll/dados/painel.txt).

<img src="../../imagens/en/painel.jpg" alt="The Painel tab" width="900" />

## How the file works

Each line becomes a control. The parts of a line are separated by a vertical bar (`|`). A line that starts
with `#` is a comment. The keywords are Portuguese words and must be written exactly as shown.

| Line | What it becomes |
|---|---|
| `[Title]` | Starts a group of controls |
| `botao \| Label \| command line \| hint` | A button that runs the line |
| `entrega \| Label \| list` | Giving an item to a player. The list is `armas`, `equipamentos` or `itens` |
| `caixa \| Label \| variable \| off \| on` | A checkbox. The two values are what goes into the variable |
| `barra \| Label \| variable \| minimum \| maximum \| step` | A slider |
| `lista \| Label \| variable \| Name=value \| Name=value ...` | A pick list for a variable |
| `texto \| Label \| variable` | A field to type the value |
| `nota \| Any text` | A line of text |

The last part of a line, when there is one left over, is the hint that shows when you hover the mouse.

A command line that starts with `/remote` goes to the server, as in chat. The others go to the game
console.

## Fields of a button

Whatever is between braces in the command line becomes a field to fill in before sending:

| In the line | Becomes | Example |
|---|---|---|
| `{apelido}` | A typing field. The name between the braces is the hint shown inside it | `/remote kick {apelido}` |
| `{caixa:caixas}` | A searchable pick list, taken from a ready-made list | `/remote premios {caixa:caixas}` |
| `{prazo:1d=1 dia,7d=7 dias}` | A pick list with the options written right there, as value=name | `/remote giveitem {apelido} booster_03 e {prazo:1d=1 dia,7d=7 dias,1m=1 mês}` |

The ready-made lists:

| List | What it has | How many |
|---|---|---|
| `armas` | The weapons, by their in-game name | 350 |
| `equipamentos` | Helmets, vests, gloves, boots and suits | 171 |
| `itens` | Everything that can be given by command | 922 |
| `caixas` | The boxes on sale in the shop, with a summary of the chances | 27 |
| `conquistas` | The achievements, by name | 432 |
| `missoes` | The PvE missions the server has right now | comes from the server |

With the list open, type part of the name to filter. Accents and capital letters do not matter, and two
words filter by both.

<img src="../../imagens/en/painel-equipamento-1.jpg" alt="Gear list filtered by the word colete (vest)" width="900" />

The mission list is requested from the server when you open the list, without writing anything in chat. It
only arrives with the game in the lobby and the administrator account.

<img src="../../imagens/en/painel-missoes.jpg" alt="Mission list" width="900" />

## Giving an item

The `entrega` line builds the four fields of the `giveitem` command by itself: the nickname, the item, the
form and the value.

```
entrega | Entregar arma | armas
```

When you pick the item, the form already comes filled in with the one the game shop uses for it. The value
is only asked for when the form needs one:

| Form | The player gets | Value |
|---|---|---|
| Permanent, with wear | The item forever; it wears out with use and is repaired in the workshop | none |
| Permanent, without wear | The item forever | none |
| For a period | The item for some time | `12h`, `7d` or `1m` |
| Amount | That many units of a consumable item | the number |

Hovering the **Entregar** (give) button shows the line that will be sent.

## Variable controls

`caixa`, `barra`, `lista` and `texto` show the value the variable has in the game right now and change the
variable when you move them. The name of the variable is shown next to it.

<img src="../../imagens/en/painel-ajustes.jpg" alt="Sliders, checkboxes and lists for variables" width="900" />

The game does not let a protected variable be changed: the panel shows the control greyed out. The
**Variáveis** (variables) tab lists all of them and says which are protected.

## Examples

A button that gives the same weapon to everyone connected, for one day:

```
botao | Tavor para todos por 1 dia | /remote giveitem @online ar01_shop e 1d
```

A button that asks for the nickname and the amount:

```
botao | Dar moedas de ressurreição | /remote giveitem {apelido} coin_01 q {quantidade}
```

A group of video settings:

```
[Imagem]
barra | Campo de visão | cl_fov | 50 | 100 | 1
caixa | Sincronia vertical | r_VSync | 0 | 1
lista | Qualidade geral | sys_spec | Baixa=1 | Média=2 | Alta=3 | Muito alta=4
```

## When a line is wrong

The panel still opens. The line it did not understand shows in red at the top of the tab, with its number
in the file, and the rest of the panel works.

## Updates

The installer does not replace a panel you edited. It leaves the new version's default panel next to it,
as `painel.padrao.txt`, for you to copy whatever you want. A panel that was never edited is replaced with
the new version's.
