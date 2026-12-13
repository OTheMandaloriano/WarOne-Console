<div align="center">

<a href="../../README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=26" alt="Português" title="Português" /></a>
&nbsp;
<a href="README.en.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=26" alt="English" title="English" /></a>
&nbsp;
<a href="README.es.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=26" alt="Español" title="Español" /></a>
&nbsp;
<a href="README.ru.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=26" alt="Русский" title="Русский" /></a>
&nbsp;
<a href="README.zh.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=26" alt="中文" title="中文" /></a>

# Console WarOne

**In-game console and control panel for the staff of a Warface private server**

> **Two targets:** the universal installer detects the `Game.exe` build and installs the matching DLL. V1 is x86; DEV20 is x64. Install once per game folder to use both. See [DEV20](en/DEV20.md) and [Installation](en/INSTALACAO.md).

[![C++](https://img.shields.io/badge/C%2B%2B-MSVC_x86_%2B_x64-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](../../dll/)
[![Dear ImGui](https://img.shields.io/badge/Dear_ImGui-1.89.9-1F6FEB?style=for-the-badge)](en/NOTICE.md)
[![Direct3D 9](https://img.shields.io/badge/Direct3D-9-0078D6?style=for-the-badge&logo=windows11&logoColor=white)](en/ARQUITETURA.md)
[![Node.js](https://img.shields.io/badge/Node.js-emulator-339933?style=for-the-badge&logo=nodedotjs&logoColor=white)](../../servidor/)
[![Python](https://img.shields.io/badge/Python-tooling-3776AB?style=for-the-badge&logo=python&logoColor=white)](../../servidor/ferramentas/)
[![PowerShell](https://img.shields.io/badge/PowerShell-installer-5391FE?style=for-the-badge&logo=powershell&logoColor=white)](../../instalador/)

[![Package](https://img.shields.io/badge/package-2.0.0--rc.3-00D96A?style=flat-square)](en/CHANGELOG.md)
[![Game](https://img.shields.io/badge/game-V1_x86_%7C_DEV20_x64-F97316?style=flat-square)](#game-version)
[![Platform](https://img.shields.io/badge/platform-Windows_10_%7C_11-0078D6?style=flat-square)](en/INSTALACAO.md)
[![Tests](https://img.shields.io/badge/tests-DLL_%7C_installer_%7C_server-22C55E?style=flat-square)](en/TESTES.md)
[![Languages](https://img.shields.io/badge/languages-PT_%7C_EN_%7C_ES_%7C_RU_%7C_ZH-8B5CF6?style=flat-square)](./)
[![License](https://img.shields.io/badge/license-MIT-EAB308?style=flat-square)](../../LICENSE)

<br>

<img src="../imagens/en/painel.jpg" alt="The Panel tab of Console WarOne, open on top of the game lobby" width="900" />

</div>

---

Console WarOne opens over supported Warface builds with the configured key or F1. It combines a **console**
for reading variables and sending admin commands with a **panel** of buttons, lists, and sliders for the
same tasks.

It has two parts that work together:

| Part | Where it runs | What it is |
|---|---|---|
| **Console V1** ([dll/](../../dll/)) | Legacy Warface x86 | `d3d9.dll` 1.1.0 for `1.11700.452.21500` |
| **Console DEV20** ([en/DEV20.md](en/DEV20.md)) | Warface DEV20 x64 | `d3d9.dll` 2.0.0 for `1.22400.5519.45100` |
| **The commands** ([servidor/](../../servidor/)) | In the emulator and in the dedicated server | Admin commands vary by server build, with help and examples |

> [!NOTE]
> The console interface comes in the five languages: pick one with the flag button at the top of the window.
> The console also shows the command replies in the chosen language. The help text of the commands and the item
> names stay in Brazilian Portuguese, and so do the command names:
> `ajuda` means help, `pausar` pause, `soltar` release and `premios` prizes. The guides are available in the
> [five languages](#docs).

**[Screenshots](#screenshots) · [Features](#features) · [Game version](#game-version) · [Install and uninstall](#install) · [Usage](#usage) · [Who has access](#access) · [Limitations](#limitations) · [Layout](#layout) · [Development](#development) · [Documentation](#docs) · [Roadmap](#roadmap)**

---

<a name="screenshots"></a>

<h2><img src="https://api.iconify.design/solar/gallery-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Screenshots</h2>

The screenshots were taken inside the game, in the lobby, by the console's own test script.

| Console: admin commands | Console: game variables |
|---|---|
| <img src="../imagens/en/console-administrador.jpg" alt="Console: admin commands" /> | <img src="../imagens/en/console-variaveis.jpg" alt="Console: game variables" /> |

| Panel | Box odds |
|---|---|
| <img src="../imagens/en/painel.jpg" alt="Panel" /> | <img src="../imagens/en/painel-chances.jpg" alt="Box odds" /> |

| Weapons with picture | Another weapon |
|---|---|
| <img src="../imagens/en/painel-arma-1.jpg" alt="Weapons with picture" /> | <img src="../imagens/en/painel-arma-2.jpg" alt="Another weapon" /> |

| Gear with picture | Another piece of gear |
|---|---|
| <img src="../imagens/en/painel-equipamento-1.jpg" alt="Gear with picture" /> | <img src="../imagens/en/painel-equipamento-2.jpg" alt="Another piece of gear" /> |

| Boxes | Achievements |
|---|---|
| <img src="../imagens/en/painel-caixa.jpg" alt="Boxes" /> | <img src="../imagens/en/painel-conquista.jpg" alt="Achievements" /> |

| Missions straight from the server | Language switch |
|---|---|
| <img src="../imagens/en/painel-missoes.jpg" alt="Missions straight from the server" /> | <img src="../imagens/en/idiomas.jpg" alt="Language switch" /> |

<details>
<summary><b>More screenshots: settings, variables, help and the startup hint</b></summary>

<br>

| Game settings | Variables |
|---|---|
| <img src="../imagens/en/painel-ajustes.jpg" alt="Game settings" /> | <img src="../imagens/en/variaveis.jpg" alt="Variables" /> |

<img src="../imagens/en/ajuda.jpg" alt="Help" width="900" />

The key hint shows at the top of the screen when the game starts and goes away by itself after 5 seconds:

<img src="../imagens/en/aviso-de-abertura.jpg" alt="Key hint at the top of the screen" width="600" />

</details>

---

<a name="features"></a>

<h2><img src="https://api.iconify.design/solar/widget-5-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Features</h2>

<table>
<tr>
<td width="50%" valign="top">

**Console**

- Reads and changes the **1,749 variables** of the game console: `cl_fov` shows the value, `cl_fov 80`
  changes it
- Tab completes the name, and the up arrow repeats what was already typed
- Sends admin commands to the server: `pausar` is the same as typing `/remote pausar` in chat
- Shows the server's reply right in the console

</td>
<td width="50%" valign="top">

**Panel**

- Buttons, checkboxes, sliders and lists defined in a text file that the staff edits
- **No internal names to memorize**: 350 weapons, 171 pieces of gear, 27 boxes and 432 achievements are
  picked from a searchable list; the missions come from the server
- Only the player's nickname and the values (amount, duration) are typed
- When giving an item, hovering the button shows the exact line that will be sent
- Hovering a line of the list shows the picture of the weapon, item, box or achievement
- The odds of each box are adjusted on a panel screen, with the original value next to it and a button to go back to what the game ships

</td>
</tr>
<tr>
<td width="50%" valign="top">

**Admin commands**

- V1: 17 commands. DEV20: 20 canonical help entries and 5 dispatch aliases.
- `pausar` and `soltar` freeze and release the enemies of the match
- `item` finds an item by name; `giveitem` delivers it
- `premios` shows the prizes of any box and the chance of each one

</td>
<td width="50%" valign="top">

**Discreet and easy to remove**

- The key hint goes away by itself; when closed, the console draws nothing
- It only turns on for staff accounts; on any other account it stays off
- Two clicks to install and two to uninstall, and uninstalling returns the game folder to what it was,
  byte for byte
- No game file is modified

</td>
</tr>
</table>

---

<a name="game-version"></a>

<h2><img src="https://api.iconify.design/solar/target-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;Game version</h2>

| Target | Build | Architecture | Folder |
|---|---|---|---|
| V1 1.1.0 | `1.11700.452.21500` | x86 | `Bin32Release` |
| DEV20 2.0.0 | `1.22400.5519.45100` | x64 | `GameClient/Bin64` |

The table below gives the detailed V1 identity.

### Legacy V1 client details


| | |
|---|---|
| **Game** | Warface, the 2015 client distributed in Brazil |
| **Version** | `1.11700.452.21500` |
| **Executable** | `Bin32Release\Game.exe`, 32-bit |
| **Server** | IgEmulator, with the emulator and the dedicated server on the same machine |

> [!IMPORTANT]
> Each DLL validates its own build before using game addresses. The installer checks the PE architecture and `Game.exe` SHA-256; unknown builds are rejected before files are written.

---

<a name="install"></a>

<h2><img src="https://api.iconify.design/solar/download-minimalistic-bold.svg?color=%2322C55E&width=26" align="top" /> &nbsp;Install and uninstall</h2>

### The console, in each staff member's game

1. Download the release package from [Releases](https://github.com/OTheMandaloriano/WarOne-Console/releases)
   and extract it to any folder.
2. Close the game.
3. Double-click **`INSTALAR.bat`** (install). It looks for the game folder (if it cannot find it, it
   opens a window for you to choose), shows what it is going to do and asks for confirmation.

To remove it, double-click **`REMOVER.bat`** (uninstall). The game folder goes back to exactly what it
was before.

The installer detects V1 x86 or DEV20 x64 from the selected game folder. To use both, run it once for each folder. You can also select a target explicitly with `-Alvo Legado` or `-Alvo DEV20`; the architecture and hashes still have to match.

```text
INSTALAR.bat -Alvo Legado -Jogo "<Bin32Release folder>"
INSTALAR.bat -Alvo DEV20 -Jogo "<Bin64 folder>"
```

> [!NOTE]
> The installer speaks Portuguese. When it asks for confirmation, type `S` (sim) or `Y` and press Enter.

Only this goes into the selected game folder. This example shows V1; DEV20 uses `Bin64` instead of `Bin32Release`:

```
Bin32Release\
  d3d9.dll                    the console DLL
  ConsoleWarOne\
    dados.txt                 items, boxes and achievements for the pick lists
    painel.txt                the panel (you can edit it)
    config.txt                keys, size, opacity, mouse pointer (you can edit it)
    instalacao.json           what was installed, so that uninstalling undoes exactly that
    registro.log              the log, created by the console when the game starts
```

### The commands, on the server

Needs Python 3. Inside the `servidor` folder:

```
python instalar_ponte.py --kit "<legacy kit>"             dry run: shows what would change
python instalar_ponte.py --kit "<legacy kit>" --aplicar installs with a reversible backup

Set `WARONE_LEGACY_KIT` or pass `--kit` to identify the server kit.
```

After that, restart the Masterservers and then the dedicated servers.

The full walkthrough, the manual install and what each installer checks are in
[INSTALACAO.md](en/INSTALACAO.md).

---

<a name="usage"></a>

<h2><img src="https://api.iconify.design/solar/keyboard-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Usage</h2>

| Key | What it does |
|---|---|
| The key below Esc, or F1 | Opens and closes the console |
| Esc | Closes it |
| Tab | Completes the name of the variable or command |
| Up and down arrows | Repeat what was already typed |
| Shift + the key below Esc, with the console open | Types the character instead of closing |

In the **Console** tab:

```
cl_fov                          shows the value of the variable
cl_fov 80                       changes the variable
ajuda                           lists the admin commands
ajuda giveitem                  explains one command and shows examples
pausar                          freezes the enemies of the match in your room
item m249                       finds items with that name
giveitem Fulano ar01_shop e 7d  gives the weapon to the player Fulano for 7 days
premios m249                    shows the prizes of the box and the chance of each one
```

In the **Panel** tab the same things are buttons. The panel is a text file, `painel.txt`, that you edit
in Notepad: [PAINEL.md](en/PAINEL.md) explains each kind of control.

All the admin commands, with examples, are in [COMANDOS.md](en/COMANDOS.md). The item list is in
[docs/ITENS.md](../ITENS.md), and the boxes, with the chance of each prize, in
[docs/WARBOX.md](../WARBOX.md). These two lists keep the names the game shows, in Portuguese.

---

<a name="access"></a>

<h2><img src="https://api.iconify.design/solar/shield-keyhole-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;Who has access</h2>

The console is a staff tool. Three things, each independent of the others, keep it from becoming an
advantage for a player:

| Barrier | How it works |
|---|---|
| **The file is not distributed** | The installer adds `d3d9.dll` and the `ConsoleWarOne` folder to the list of what never goes into the manifest or into the players' package |
| **The DLL only turns on for staff accounts** | It reads the account the game was started with. Outside accounts 1 and 2 it only forwards Direct3D: it does not draw, does not read the keyboard and does not write any file |
| **The server decides** | Every admin command is checked on the server, against the account that is logged in. An account that is not an administrator gets disconnected, with or without the console |

> [!WARNING]
> The second barrier is convenience, not security: someone with technical knowledge can modify a DLL.
> What protects the server is the third one. The console does not give anyone a power the server has not
> already given to the account: the game's protected variables stay protected, and the commands are
> still refused for anyone who is not staff.

The details, and what to do if the file leaks, are in [SECURITY.md](en/SECURITY.md).

---

<a name="limitations"></a>

<h2><img src="https://api.iconify.design/solar/danger-triangle-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;Known limitations</h2>

| Limitation | Why |
|---|---|
| Only builds in `instalador/alvos.json` | The installer verifies architecture and SHA-256 and refuses unsupported builds |
| 231 of the 1,749 variables cannot be changed | They are the game's protected ones: the game only lets them change in development mode. The console says so and the value stays as it was |
| `pausar` and `soltar` need the emulator and the dedicated server on the same machine | The two talk to each other through a file |
| Server help and original item names remain in Portuguese | Item and Warbox guides are available in five languages; the interface and translated replies use the selected language |
| `screen` only makes the request | The emulator does not receive or store the image |
| `d3d9.dll` is not signed | An antivirus may be suspicious of a DLL with that name. It identifies itself in the file properties as Console WarOne |
| It cannot share the folder with another `d3d9.dll` | There is room for only one. The installer keeps the one that was there and puts it back on uninstall |
| The mission list only arrives in the lobby | It comes from the server, and before the lobby the account is not connected yet |
| The pictures of the lists do not ship with the console | They belong to the game: each installation builds its own `imagens.bin` with `ferramentas\gerar_imagens.py`. Without the file the panel works the same, just without pictures |

---

<a name="layout"></a>

<h2><img src="https://api.iconify.design/solar/folder-with-files-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Repository layout</h2>

```
INSTALAR.bat, REMOVER.bat   install and uninstall the console in the game folder
dll/                        the console: the DLL that runs inside the game
  src/                      source (one file per subject: window and mouse, game, panel, interface)
  dados/                    what goes into the game folder: lists, default panel and default settings
  terceiros/imgui/          Dear ImGui 1.89.9, unmodified
  testes/                   a program that imitates the game, and a script that photographs each tab
  compilar.bat              builds the legacy V1 x86 target
  compilar-dev20.bat        builds the DEV20 x64 target
servidor/                   the admin commands
  emulador/scripts/         new emulator files (help, names, bridge)
  jogo/Scripts/             the script that runs inside the dedicated server
  instalar_ponte.py         installs and uninstalls in the server kit, with a backup
  ferramentas/              generate the lists and the guides, restart the servers
  testes/                   dry tests, with no game and no server
instalador/                 universal installer, alvos.json target manifest and installer test
ferramentas/                repository hygiene check, translation check and release packaging
docs/                       usage guides, architecture, tests and the screenshots
  idiomas/                  the README and the guides in English, Spanish, Russian and Chinese
```

Folder and file names are in Portuguese: `servidor` is server, `instalador` installer, `ferramentas`
tools, `testes` tests, `dados` data, `terceiros` third party, `idiomas` languages.

---

<a name="development"></a>

<h2><img src="https://api.iconify.design/solar/code-square-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Development</h2>

Needs Visual Studio with x86/x64 C++, MASM, and Python 3 for the DEV20 data build.

```
dll\compilar.bat                                         builds the legacy V1 x86 target
dll\compilar-dev20.bat "<workspace>"                    builds the DEV20 x64 target
powershell -File dll\testes\rodar_teste.ps1              builds and tests outside the game
powershell -File instalador\testes\testar_instalador.ps1 tests install and uninstall in a fake game folder
python servidor\testes\teste_instalador.py --kit "<kit>" tests commands on a kit copy
python ferramentas\conferir.py                           checks for personal data, secrets and encoding
python ferramentas\idiomas.py                            checks that the translations keep up with the originals
powershell -File ferramentas\empacotar.ps1               builds the universal package and its SHA-256
```

| Document | What for |
|---|---|
| [ARQUITETURA.md](en/ARQUITETURA.md) | How the console gets into the game and how the commands reach the dedicated server |
| [TESTES.md](en/TESTES.md) | What each test checks and what was checked inside the game |
| [AGENTS.md](en/AGENTS.md) | Repository rules for AI agents and for newcomers |
| [CONTRIBUTING.md](en/CONTRIBUTING.md) | How to propose a change and how to write the commit |
| [CHANGELOG.md](en/CHANGELOG.md) | What changed in each version |

---

<a name="docs"></a>

<h2><img src="https://api.iconify.design/solar/book-2-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Documentation</h2>

Every document exists in the five languages. The original is the Portuguese one.

<!-- documentos -->
| Document | <img src="https://api.iconify.design/flag/br-4x3.svg?width=20" alt="Português" title="Português" /> | <img src="https://api.iconify.design/flag/us-4x3.svg?width=20" alt="English" title="English" /> | <img src="https://api.iconify.design/flag/es-4x3.svg?width=20" alt="Español" title="Español" /> | <img src="https://api.iconify.design/flag/ru-4x3.svg?width=20" alt="Русский" title="Русский" /> | <img src="https://api.iconify.design/flag/cn-4x3.svg?width=20" alt="中文" title="中文" /> |
|---|:-:|:-:|:-:|:-:|:-:|
| Installation | [pt](../INSTALACAO.md) | [en](en/INSTALACAO.md) | [es](es/INSTALACAO.md) | [ru](ru/INSTALACAO.md) | [zh](zh/INSTALACAO.md) |
| The panel | [pt](../PAINEL.md) | [en](en/PAINEL.md) | [es](es/PAINEL.md) | [ru](ru/PAINEL.md) | [zh](zh/PAINEL.md) |
| Admin commands | [pt](../COMANDOS.md) | [en](en/COMANDOS.md) | [es](es/COMANDOS.md) | [ru](ru/COMANDOS.md) | [zh](zh/COMANDOS.md) |
| Architecture | [pt](../ARQUITETURA.md) | [en](en/ARQUITETURA.md) | [es](es/ARQUITETURA.md) | [ru](ru/ARQUITETURA.md) | [zh](zh/ARQUITETURA.md) |
| Tests | [pt](../TESTES.md) | [en](en/TESTES.md) | [es](es/TESTES.md) | [ru](ru/TESTES.md) | [zh](zh/TESTES.md) |
| Status and next steps | [pt](../ESTADO.md) | [en](en/ESTADO.md) | [es](es/ESTADO.md) | [ru](ru/ESTADO.md) | [zh](zh/ESTADO.md) |
| Security | [pt](../../.github/SECURITY.md) | [en](en/SECURITY.md) | [es](es/SECURITY.md) | [ru](ru/SECURITY.md) | [zh](zh/SECURITY.md) |
| Contributing | [pt](../../.github/CONTRIBUTING.md) | [en](en/CONTRIBUTING.md) | [es](es/CONTRIBUTING.md) | [ru](ru/CONTRIBUTING.md) | [zh](zh/CONTRIBUTING.md) |
| Code of conduct | [pt](../../.github/CODE_OF_CONDUCT.md) | [en](en/CODE_OF_CONDUCT.md) | [es](es/CODE_OF_CONDUCT.md) | [ru](ru/CODE_OF_CONDUCT.md) | [zh](zh/CODE_OF_CONDUCT.md) |
| MIT license | [pt](../LICENCA.md) | [en](en/LICENCA.md) | [es](es/LICENCA.md) | [ru](ru/LICENCA.md) | [zh](zh/LICENCA.md) |
| Changelog | [pt](../../CHANGELOG.md) | [en](en/CHANGELOG.md) | [es](es/CHANGELOG.md) | [ru](ru/CHANGELOG.md) | [zh](zh/CHANGELOG.md) |
| Third-party notices | [pt](../../NOTICE.md) | [en](en/NOTICE.md) | [es](es/NOTICE.md) | [ru](ru/NOTICE.md) | [zh](zh/NOTICE.md) |
| Guide for AI agents | [pt](../../AGENTS.md) | [en](en/AGENTS.md) | [es](es/AGENTS.md) | [ru](ru/AGENTS.md) | [zh](zh/AGENTS.md) |
| The dll folder | [pt](../../dll/README.md) | [en](en/DLL.md) | [es](es/DLL.md) | [ru](ru/DLL.md) | [zh](zh/DLL.md) |
| The servidor folder | [pt](../../servidor/README.md) | [en](en/SERVIDOR.md) | [es](es/SERVIDOR.md) | [ru](ru/SERVIDOR.md) | [zh](zh/SERVIDOR.md) |
| Item catalog (translated guide; game catalog names remain in Portuguese) | [pt](../ITENS.md) | [en](en/ITENS.md) | [es](es/ITENS.md) | [ru](ru/ITENS.md) | [zh](zh/ITENS.md) |
| Boxes and odds (translated guide; game catalog names remain in Portuguese) | [pt](../WARBOX.md) | [en](en/WARBOX.md) | [es](es/WARBOX.md) | [ru](ru/WARBOX.md) | [zh](zh/WARBOX.md) |
<!-- /documentos -->

---

<a name="roadmap"></a>

<h2><img src="https://api.iconify.design/solar/map-arrow-right-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Roadmap</h2>

| What | Status |
|---|---|
| Picking the mission and starting it from the panel, with the co-op missions and the picture of each mission | Planned |
| Removing items by player, by event and by campaign | Planned |
| Test functions for the staff (no damage, complete mission) | Under study |

The detail of each item, and what else is missing, is in [Status and next steps](en/ESTADO.md).

---

<a name="license"></a>

<h2><img src="https://api.iconify.design/solar/document-text-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;License and credits</h2>

WarOne code is MIT-licensed. Read the [English summary](en/LICENCA.md) and canonical legal text in
[LICENSE](../../LICENSE). The interface uses [Dear ImGui](https://github.com/ocornut/imgui), also MIT. The
game, emulator, and names taken from game text belong to their owners; [NOTICE.md](en/NOTICE.md) lists the
attributions.
