<!-- idiomas -->
<p align="right">
<a href="../../TESTES.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="TESTES.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/TESTES.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/TESTES.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/TESTES.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Tests

Four sets of tests and two checks run with no game and no server. A fifth set runs inside the game,
driven by a script.

| Test | Command | What it uses |
|---|---|---|
| The DLL outside the game | `powershell -File dll\testes\rodar_teste.ps1` | A program that imitates the game |
| The console installer | `powershell -File instalador\testes\testar_instalador.ps1` | A fake game folder |
| The admin commands | `python servidor\testes\teste_instalador.py --kit "<kit>"` | A copy of the kit files and Node |
| The bridge to the dedicated server | `python servidor\testes\teste_ponte.py` | An imitation of the game engine |
| The adjustment of the box odds | `node servidor\testes\teste_chances.js` | Node only |
| Repository hygiene | `python ferramentas\conferir.py` | Only the repository files |
| The translations | `python ferramentas\idiomas.py` | Only the repository files |

All of them end with `RESULTADO: tudo certo` (result: all good) and exit code 0, or say what failed.

## The DLL outside the game

`hospedeiro.exe` does what the game does: it loads `d3d9.dll` by name, from its own folder, creates the
video device, reads keyboard and mouse through the DirectInput of `DINPUT.dll` and presents frames. The
console is driven by a script and photographs each tab.

What is checked:

- the DLL has the 8 functions the game looks up by name, and the forwarded ones respond;
- the device states come back as they were after the console draws;
- every frame is presented without error, and the keyboard through DirectInput keeps working;
- resetting the device to another resolution works with the console loaded;
- **the mouse pointer**: with the Windows pointer hidden, the console draws its own at the right spot (the
  test looks for the pointer in the screenshot); with the Windows pointer visible, it draws none;
- **the key hint** goes away by itself;
- **the log and the memory notice**: the log of the previous session is kept, the drop and the recovery of
  the memory are written down, the crash line comes out with the code, the module and the address, and the notice shows on screen;
- **the language switch** redraws the panel (screenshots in Russian and in Chinese);
- **the picture of the option under the mouse**: with a file of fake pictures, the script puts the mouse on a
  field that already has a choice and on a line of the open list, and the test counts the picture's pixels in the screenshot;
- with another account (`-uid 7`) and as a dedicated server (`-server`) the DLL stays inert: it does not
  even write the log.

The screenshots are saved in `dll\saida\ConsoleWarOne\foto_N.png`. The test also copies into `dll\dados` the
default panel and settings the DLL created, which are the ones the installer ships.

## The console installer

It builds a loose game folder and a fake server kit in a temporary folder, and goes through 37 checks:

- a dry run writes nothing;
- install, install again, update, uninstall, uninstall again;
- after each uninstall the folder is **identical, byte for byte**, to what it was before the install;
- the fake game starts with the console installed, and the console creates nothing outside the
  `ConsoleWarOne` folder;
- with the game running, uninstalling refuses;
- an edited panel and edited settings are not replaced on update; the old defaults, unedited, are;
- a `d3d9.dll` from another program is kept and put back identical;
- if another program replaced `d3d9.dll` afterwards, uninstalling stops and does not delete what is not its own;
- a 64-bit `Game.exe` and a folder with no `Game.exe` are refused;
- in the kit, the two scripts stay ASCII and CRLF, run, start leaving out the DLL and the console folder,
  and come back identical on uninstall, even with the commands' block in the same place.

## The admin commands

It copies the original files the install changes into a temporary folder, installs into that copy and
loads the installed `admin_cmd.js` in the kit's Node, with the rest of the emulator imitated. The real kit
is only read. There are 118 checks:

- a dry run writes nothing; the install keeps the files' CRLF and makes the backup;
- no Russian letter is left in the replies;
- each of the 16 commands replies as expected, including the error cases (no argument, a player that does
  not exist, outside a room);
- an unauthorized account is disconnected, as before;
- none of the more than 150 lines that would go to chat has an apostrophe, a quotation mark or a dash, and
  none goes past 110 characters;
- uninstalling returns the files identical to the originals, byte for byte;
- a file edited after the install is not undone blindly;
- the two kit scripts get the block for the requests folder, still have no syntax errors and come back
  identical; a kit without those scripts installs the same way.

`teste_ponte.py` tests the two halves of the bridge (the emulator side and the dedicated server script)
with the game engine imitated.

## Repository hygiene

`ferramentas\conferir.py` looks at the files that go into the repository and searches for:

| What | Why |
|---|---|
| The user name and the name of this machine, a path inside the user folder, an e-mail address | No personal data goes into the repository |
| A password, token or key written with its value | No secret goes into the repository |
| Em dashes and en dashes | This project does not use them |
| A `.ps1` with accented letters and no UTF-8 mark | Windows PowerShell reads it as ANSI without the mark and breaks the accents |
| A `.bat` outside ASCII or without CRLF | `cmd` breaks the accents and fails on multi-line blocks |
| A binary, or a file over 1 MB | The built DLL ships in the release packages, not in the history |

The user name and the machine name are read from the environment at check time: they are not written
anywhere. `--corrigir` fixes the UTF-8 mark and the line endings by itself.

`ferramentas\idiomas.py` checks the documentation in the five languages: every translation has to exist,
have the same structure as the Portuguese original (headings, code blocks, tables, lists and callouts)
and links that lead to files that exist. With `--atualizar` it rewrites the row of flags in every
document and the table of documents in the READMEs.

## Inside the game

The console has a test script, idle in normal use. It only runs if the environment variable
`WARONE_CONSOLE_TESTE` exists when the game starts. It carries steps separated by semicolons:

| Step | What it does |
|---|---|
| `esperar=seconds` | Waits |
| `esperarjogo` | Waits for the game to be recognized (3 minutes at most) |
| `abrir`, `fechar` | Opens and closes the console |
| `aba=0..3` | Console, Painel, Variáveis, Ajuda |
| `texto=...` | Leaves the text typed in the console field |
| `linha=...` | Sends the line, as if it had been typed |
| `campo=Label\|N\|value` | Fills field N (starting at 0) of the panel control with that label |
| `missoes` | Asks the server for the mission list, as the panel does when the list is opened |
| `mouse=x,y` | Puts the console's mouse at that point |
| `sobre=Label\|N` | Puts the console mouse over field N of the panel control with that label |
| `sobre=linha` | Puts the console mouse over the first line of the list that is open |
| `grupo=Title` | Takes the panel to the group with that title (as written in `painel.txt`) |
| `clique` | Presses and releases the left button where the console's mouse is |
| `digitar=text` | Types into the field that has the keyboard |
| `rolar=steps` | Turns the mouse wheel (a negative number scrolls down) |
| `seta=escondida` | Pretends the game hid the Windows pointer (`visivel` pretends the opposite, `normal` undoes it) |
| `andar=dx,dy` | Pretends a mouse movement read through DirectInput |
| `idioma=code` | Switches the interface language (`pt`, `en`, `es`, `ru`, `zh`) without writing to `config.txt` |
| `janela=width,height` | Gives the console window that size |
| `memoria=megabytes` | Fakes available Windows commit headroom (a negative number undoes it) |
| `falha` | Writes a sample crash line to the log |
| `foto` | Saves the finished frame as `ConsoleWarOne\foto_N.bmp` |

While the script runs, the game receives no keyboard or mouse and the open keys do nothing. Whoever is
using the computer during the test does not change the result or press anything in the game by accident.

> [!NOTE]
> In the kit, with the dedicated servers on the same machine, the game asks "There is already an
> application running. Do you want to start another one?" every time it starts. It comes from the game
> itself, and the answer is Yes.

### What was checked in the game, on October 6, 2026

Client `1.11700.452.21500`, a 1600 by 900 window, logged in on account 1, in the lobby.

| What | Result |
|---|---|
| The game recognized | 1,749 variables read, 231 protected, 9 game commands |
| Admin commands through the console | `online`, `ajuda`, `premios m249` and `funmap` replied in Portuguese |
| Mission list in the panel | 14 missions, requested silently: nothing showed in the console or in chat |
| Searchable pick lists | The gear list opened and filtered: 33 of 171 with the word colete |
| Mouse pointer in the lobby, console open | The Windows pointer visible, arrow shape, in 30 of 30 samples, and the console following its position |
| Mouse pointer with the Windows pointer hidden | The console's pointer drawn at the right spot, checked in the screenshot at 5 positions |
| Movement through DirectInput | The game reads the mouse from the device state, and the console received the movement that way |
| Key hint | Shows when the game starts and is no longer on screen seconds later |
| Bridge to the dedicated server | `pausar` and `soltar` run on the kit's four dedicated servers |
| Mouse pointer in a real match | On 7 October 2026, in a PvE match: the console pointer showed up and followed the mouse. Checked by the server owner; the log shows the console taking over the pointer when the game hid the Windows one |

What was **not** checked:

| What | Why |
|---|---|
| `pausar` and `soltar` typed inside a match | Both were run directly on the four dedicated servers, and had already been used through chat, in a match, in an earlier version |
| `giveitem`, `kick`, `ban` and the others that change an account | Only in the dry tests: in the game they would change someone's account |
