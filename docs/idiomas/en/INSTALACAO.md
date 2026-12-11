<!-- idiomas -->
<p align="right">
<a href="../../INSTALACAO.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="INSTALACAO.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/INSTALACAO.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/INSTALACAO.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/INSTALACAO.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Installation

The project has two parts, installed in different places:

| Part | Who installs it | Where |
|---|---|---|
| The console (`d3d9.dll`) | Each staff member | In their own game folder |
| The admin commands | Whoever runs the server, once | In the server kit |

The console works without the new commands, but then only the commands the emulator already had are
available, and they reply in Russian.

## The console

### With the installer

1. Download the release package and extract the whole folder. Running `INSTALAR.bat` from inside the
   compressed file does not work: it needs the files that sit next to it.
2. Close the game.
3. Double-click `INSTALAR.bat`.

The installer looks for the game folder in this order: the folders above the place where the package was
extracted (if you extracted it inside the game folder, it finds it), then `Level Up Local 3`, `WarOne`,
`Jogos\WarOne` and `Games\WarOne` on each drive. If it finds more than one, it asks which. If it finds
none, it opens a window for you to pick the folder that has `Bin32Release` inside.

Before writing anything it shows what it is going to do and asks for confirmation. The installer speaks
Portuguese; this is what it prints, and you answer with `S` (sim, yes) or `Y`:

```
Console WarOne
Pasta do jogo: D:\Jogo\Bin32Release

A instalação da versão 1.1.0 vai:
  copiar d3d9.dll (arquivo novo)
  copiar ConsoleWarOne\dados.txt (itens, caixas e conquistas das listas de escolha)
  copiar ConsoleWarOne\painel.txt (o painel padrão)
  copiar ConsoleWarOne\config.txt (a configuração padrão)

Instalar o console nesta pasta? Digite S e Enter para continuar, ou só Enter para desistir
```

| Option | What it does |
|---|---|
| `INSTALAR.bat -Simular` | Dry run: shows what would be done and writes nothing |
| `INSTALAR.bat -Jogo "D:\Folder"` | Installs in the given folder, without searching |
| `REMOVER.bat` | Uninstalls and returns the game folder to what it was |
| `REMOVER.bat -Simular` | Shows what would be deleted and deletes nothing |
| `REMOVER.bat -GuardarPainel` | Before deleting, saves your `painel.txt` next to `REMOVER.bat` |

### What the installer checks

| Situation | What it does |
|---|---|
| The game is running | Stops and asks you to close it. With the game running, Windows does not let the DLL be replaced |
| `Game.exe` is not 32-bit | Stops. A 32-bit DLL in a 64-bit game folder would keep the game from starting |
| `Game.exe` is not the verified version | Warns and installs. The console will open and say it did not recognize the game |
| There is already a `d3d9.dll` from another program | Keeps it in `ConsoleWarOne\original` and puts it back on uninstall |
| The console is already there, in another version | Replaces the DLL and the data |
| You edited `painel.txt` or `config.txt` | Keeps yours and leaves the new default next to it, as `painel.padrao.txt` or `config.padrao.txt`, so you can compare |
| The panel or the settings are the previous version's defaults, unedited | Replaces them with the new version's |
| There is no permission to write | Stops and tells you to run as administrator |

### By hand

Installing is just a copy. From the package, copy into the folder of the game executable (`Bin32Release`):

```
arquivos\d3d9.dll            ->  Bin32Release\d3d9.dll
arquivos\ConsoleWarOne\      ->  Bin32Release\ConsoleWarOne\
```

To remove it, delete `d3d9.dll` and the `ConsoleWarOne` folder. The console writes nothing outside it.

### In the server kit

When the game folder is part of the server kit (the folder two levels up has
`_scripts\GERAR-MANIFESTO.ps1` and `_scripts\EMPACOTAR.ps1`), the installer adds a marked block to each of
those two scripts:

```powershell
# >>> Console WarOne: ferramenta da equipe, nunca vai para os jogadores
$forasDeSerie += 'd3d9.dll'
$pastasDeFora += 'ConsoleWarOne'
# <<< Console WarOne
```

With that, the DLL and the console folder never go into the manifest the launcher checks, nor into the
client package. Uninstalling removes the block and confirms by SHA-256 that the script is back to what it
was.

> [!WARNING]
> If you build the players' package some other way, leave `d3d9.dll` and the `ConsoleWarOne` folder out by
> hand. The console is a staff tool.

## The admin commands

Needs Python 3.8 or newer on the server machine. In the `servidor` folder:

```
python instalar_ponte.py                      dry run of the install (writes nothing)
python instalar_ponte.py --aplicar            installs, with a backup in <kit>\_backups
python instalar_ponte.py --remover            dry run of the uninstall
python instalar_ponte.py --remover --aplicar  undoes the install
python instalar_ponte.py --kit "D:\Other folder" ...
```

Without `--kit`, the kit is `D:\Level Up Local 3`. To replace an installed version with another one:
`--remover --aplicar` and then `--aplicar`.

### What the install does, all of it inside the kit

| Step | Files |
|---|---|
| Copies 5 new files | `admin_ponte.lua` into `Warface\Game\Scripts`; `admin_ponte.js`, `admin_ajuda.js`, `admin_nomes.js` and `admin_nomes.json` into `IgEmulator\Masterserver\scripts` |
| Creates the requests folder | `Warface\Game\Scripts\admin_ponte` |
| Hooks the script into the game | One more line in `main.lua` |
| Translates and extends the commands | `modules\admin_cmd.js`: replies in Portuguese, 6 new commands, error protection |
| Translates the Russian that was left | 9 emulator files, almost all of it comments or disabled code. No rule changes |
| Keeps the requests folder out of the players' package | A marked block in `_scripts\GERAR-MANIFESTO.ps1` and `_scripts\EMPACOTAR.ps1`, when the kit has them |

Uninstalling returns each file to what it was. If someone edited one of them after the install, it undoes
only its own parts and keeps the edit; for `main.lua` and `admin_cmd.js`, which received new sections, it
stops and says so.

### After installing or uninstalling

You have to restart the Masterservers and then the dedicated servers (a dedicated server may not register
again by itself):

```
powershell -File ferramentas\reiniciar_masterservers.ps1 -Aplicar
powershell -File ferramentas\reiniciar_servidores_de_partida.ps1 -Aplicar
```

Both restart each process with the same arguments as before, and refuse to run if a game is open.

## Console settings

The file `ConsoleWarOne\config.txt` takes effect the next time the game starts.

| Key | Default | What it is |
|---|---|---|
| `tecla_abrir` | `aspas` | The key that opens and closes. Names: `aspas` (the key below Esc), `F1` to `F12`, `insert`, `home`, `end`, `pause`, `delete`, `nenhuma` (none), or the key number |
| `tecla_abrir_2` | `F1` | Default second hotkey; set to `nenhuma` to disable it |
| `aviso_segundos` | `5` | For how many seconds the key hint shows at the top of the screen when the game starts. With `0` it does not show |
| `escala` | `auto` | Text size: `auto` (from the screen height) or a number from 0.8 to 2.0 |
| `opacidade` | `0.94` | Window opacity, from 0.3 to 1 |
| `seta_do_mouse` | `auto` | `auto` uses the Windows pointer when the game leaves it visible and draws the console's own when the game hides it. `console` always draws it. `sistema` always uses the Windows one |
| `aviso_de_memoria` | `1500` | Commit headroom threshold in MB, not free physical RAM. Warns when new allocations may fail. With `0` it does not warn |
| `idioma` | `pt` | Interface language: `pt`, `en`, `es`, `ru` or `zh`. It can also be switched with the flag button at the top of the window, and then it applies right away |
| `imagens` | `sim` | Shows the picture of the item, box or achievement in the panel lists. `nao` turns it off. It needs the `imagens.bin` file (see below) |

## The pictures of the lists

With the `imagens.bin` file in the `ConsoleWarOne` folder, the panel shows the picture of the weapon, item,
box or achievement when the mouse is over a line of the list. Without the file the panel works the same,
just without pictures.

The pictures belong to the game, so the file does not come in the package: each installation builds its
own, from the game's own files.

```
python ferramentas\gerar_imagens.py GAMEDATA --saida "D:\Game\Bin32Release\ConsoleWarOne\imagens.bin"
```

- `GAMEDATA` is the game's `GameData.pak` already opened: a plain `.zip` or a folder. The game package is
  encrypted and this repository ships no tool to open it.
- It needs Python with the Pillow package in a version that writes DXT5 (checked with 12.2).
- The file takes about 19 MB: 917 of the 922 items, the 27 boxes and the 432 achievements. Only the index
  stays in memory. A picture is read when the mouse passes over it, and only the last 12 are kept.
- After building it, press **Reload** on the Panel tab or open the game again.
- `REMOVER.bat` deletes the file together with the `ConsoleWarOne` folder.

## If something does not work

| What happens | What to look at |
|---|---|
| The key hint does not show when the game starts | Was the game started with a staff account? On another account the DLL stays off on purpose. Then check whether `ConsoleWarOne\registro.log` exists: if it does not, the DLL was not loaded |
| The console opens and says it did not recognize the game | `Game.exe` is not version `1.11700.452.21500` |
| An admin command gets no reply | Are you in the lobby, with the administrator account? Were the new commands installed on the server and the servers restarted? |
| `pausar` replies that the dedicated server did not confirm | The dedicated server was not restarted after the commands were installed |
| The mouse pointer disappears with the console open | Write `seta_do_mouse = console` in `config.txt` and report the case, with `registro.log` |
| The game closes by itself with a memory error | Look at the computer's memory. The client is 32-bit and closes when Windows runs out of memory to hand out |

`registro.log` is rewritten every time the game starts and says what the console recognized, which keys
are active and who is drawing the mouse pointer. The one from the previous session is kept in `registro.anterior.log`, and each has a 256 KB cap.
