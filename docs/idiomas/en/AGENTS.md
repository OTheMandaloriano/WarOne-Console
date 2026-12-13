<!-- idiomas -->
<p align="right">
<a href="../../../AGENTS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="AGENTS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/AGENTS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/AGENTS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/AGENTS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Guide for AI agents and for newcomers

Read this before changing anything. It says what the project is, where each thing lives, how to check a
change and what never to do.

## The project in one sentence

An in-game console and control panel for the staff of a Warface private server. The repository keeps the
legacy 2015 x86 client (`1.11700.452.21500`) and a separate DEV20 x64 target (`1.22400.5519.45100`), plus
the administrator commands in Portuguese in the emulators.

## Where each thing lives

| You want to change | Go to |
|---|---|
| What shows on screen (tabs, controls, texts) | `dll/src/interface.cpp` |
| Keys, blocking the game, the mouse pointer | `dll/src/entrada.cpp` |
| The conversation with the game (variables, commands, replies) | `dll/src/motor.cpp` (legacy), `dll/src/motor_dev20.cpp` (DEV20) |
| The default panel and the reading of `painel.txt` | `dll/src/painel.cpp` |
| The default settings and the log | `dll/src/registro.cpp` |
| Account gate for the overlay | Legacy: `CONTAS_DA_EQUIPE` in `dll/src/comum.h`; DEV20: proxy build/hash check, with `admin_cmd` authorization in the Masterserver |
| Console versions | `dll/src/versao.h` (V1), `dll/src/versao_dev20.h` (DEV20) |
| Supported builds and package version | `instalador/alvos.json` |
| The description and examples of a command | Legacy: `servidor/emulador/scripts/admin_ajuda.js`; DEV20: `XmppServer/Masterserver/modules/admin_cmd.js` |
| The emulator command replies | Legacy: `TROCAS_CMD` in `servidor/instalar_ponte.py`; DEV20: `XmppServer/Masterserver/modules/admin_cmd.js` |
| A new match command | [SERVIDOR.md](SERVIDOR.md), section "Adding a match command" |
| The lists of items, boxes and achievements | Legacy: `servidor/ferramentas/gerar_lista_de_itens.py`; DEV20: `ferramentas/gerar_dados_dev20.py` |
| Installing and uninstalling the console | `instalador/Instalar-Console.ps1` |

How the pieces fit together is explained in [ARQUITETURA.md](ARQUITETURA.md).

## Client targets

- `dll/compilar.bat` builds the legacy x86 client. `dll/compilar-dev20.bat` builds DEV20 x64 and accepts a workspace path; it auto-detects a workspace beside the checkout.
- `ferramentas/empacotar.ps1` builds a universal V1/DEV20 package; it excludes PAKs and `imagens.bin`.
- `proxy.cpp` and `motor.cpp` remain for the old build. The current target uses `proxy_dev20.cpp`, `proxy64_thunks.asm`, and `motor_dev20.cpp`.
- DEV20 identity, hashes, image sizes, RVAs, and confirmed slots live in `dll/src/dev20_build.h`. Never copy addresses from the x86 build.
- DEV20 panel data is generated from `<workspace>/XmppServer/Masterserver/cache_json/items.json`, DEV20 XML files, and `Portuguese.pak`; do not reuse the legacy `dll/dados/dados.txt`.
- The active dispatcher is `XmppServer/Masterserver/modules/admin_cmd.js`. `pausar` and `soltar` require a validated dedicated-server bridge; do not describe them as executable until it exists.

## How to check a change

```
powershell -File dll\testes\rodar_teste.ps1                   builds the DLL and tests outside the game
.\dll\compilar-dev20.bat "<workspace>"                     builds and packages the DEV20 x64 target
powershell -File ferramentas\empacotar.ps1                    builds the universal package and SHA-256
powershell -File instalador\testes\testar_instalador.ps1      installs and uninstalls in a fake folder
python servidor\testes\teste_instalador.py --kit "<kit>" the commands, on a copy of the kit files
python servidor\testes\teste_ponte.py                         the bridge to the dedicated server
python ferramentas\conferir.py                                personal data, secrets and encoding
python ferramentas\idiomas.py                                 the translations keep up with the originals
```

All of them end with `RESULTADO: tudo certo` or say what failed. Run the ones your change touches, and
`conferir.py` always. What each one checks, and how to test inside the game, is in [TESTES.md](TESTES.md).

## Rules that are not negotiable

1. **No personal data in the repository.** A person's name, the computer user name, the machine name, a
   path inside the user folder, an e-mail address. This applies to code, comments, documentation, images
   and commit messages. `conferir.py` looks for it.
2. **No secrets.** Password, token, key, server address. Never show the game's command line or the
   contents of the kit's login files: they carry the account password.
3. **Nothing is called done without checking.** Say what was tested, where, and what was not. A test
   outside the game is not a test in the game.
4. **No game file is modified by the console.** The DLL follows function tables and swaps an address stored
   in an object. Do not write into game code.
5. **Touch the kit only with a dry run first, a backup, and an uninstall that puts back what was there.**
   The two installers already work that way: keep it.
6. **Faithful to the original game.** Do not change a chance, a price or a game rule without an explicit
   request from whoever runs the server.
7. **The console belongs to the staff.** `d3d9.dll` and the `ConsoleWarOne` folder never go to the players.

## Writing

- Brazilian Portuguese **with accents**, everywhere: code, comments, messages and the original documentation.
- **No em dashes and no en dashes.** Use a comma, parentheses or a colon.
- Say what the thing is and why. No construction diary in the documentation: what changed goes into
  `CHANGELOG.md`.
- Measured numbers in place of adjectives.

## The documentation in five languages

The original of each document is in Brazilian Portuguese and stays where it always was. The translations
into English, Spanish, Russian and Simplified Chinese live in `docs/idiomas/`:

```
docs/idiomas/README.en.md, README.es.md, README.ru.md, README.zh.md    the README
docs/idiomas/en/, es/, ru/, zh/                                         the other documents, with the same name in all four
```

- **If you change one document, change all five, in the same commit.** An outdated translation is worse
  than no translation: each reader trusts the one they read.
- `python ferramentas\idiomas.py` checks that each translation has the structure of the original
  (headings, code blocks, tables, lists) and that the links exist. With `--atualizar` it rewrites the flag
  row of each document and the document table of the READMEs: those two are not written by hand.
- Write as a native speaker would, not word for word. The dash rule applies in all five languages.
- Command, file and folder names are not translated. Explain what they mean.
- `docs/ITENS.md` and `docs/WARBOX.md` are generated catalogs that keep game names/data in Portuguese. The localized guides in `docs/idiomas/<language>/` translate the instructions and link to the full list; do not translate internal names or IDs.
- The issue and pull request templates in `.github/` exist only in Portuguese: GitHub uses a single one.
- **The on-screen text also exists in the five languages.** Everything the DLL writes in the window goes
  through `T("texto em português")` and has its row in the table of `dll/src/idiomas.cpp`, with the five
  versions. A new text without a row in the table shows up in Portuguese in the other languages. The flags
  of the selector live in `dll/src/bandeiras.h`, which is not edited by hand: it is generated by
  `python ferramentas\gerar_bandeiras.py`.

## Traps already stepped on

| Trap | What to do |
|---|---|
| In a bash `heredoc` the backslash disappears (`\n`, `\r`, `\\`, Windows paths) | Write the file with a file tool, or build the backslash with `chr(92)` |
| A `.ps1` with accented letters and no UTF-8 mark | Windows PowerShell 5.1 reads it as ANSI and breaks the accents. `conferir.py --corrigir` adds the mark |
| A `.bat` with an accented letter | `cmd` breaks it. A `.bat` file stays in ASCII: pick words without accents |
| The kit scripts (`_scripts\*.ps1`) are ASCII, with no mark and with CRLF | Whatever goes into them follows the same. The installers write byte by byte |
| The game chat does not decode the apostrophe or the quotation mark | Text that goes to chat does not use those characters and does not go past 110 characters |
| The interface library rounds the mouse pointer size down when applying the scale | With the scale below 1 it becomes zero and the pointer disappears. `interface.cpp` fixes the minimum; do not remove it |
| Pushing the title font before opening the window and popping it after opening | The text turns into solid rectangles. Each window has its own font stack |
| Copying the Direct3D function table with only the 119 public entries | The game crashes on the first present. There are 320 |
| The game asks "There is already an application running" when the dedicated servers are on the same machine | It comes from the game itself. The answer is Yes |
| A dedicated server may not register again after the Masterservers are restarted | Restart the dedicated servers too |
| The development machine is short on memory | Do not build or run heavy analysis with a match open |

## What stays out of the repository

- `dll/saida/`: everything the build produces, including the DLL. It ships in the release packages.
- `pacotes/`: the packages built by `ferramentas/empacotar.ps1`.
- Any file from the game, the emulator or the kit.

## Commits

The title in the form `[category] description`, in Portuguese, with no tool signature. The categories and
an example are in [CONTRIBUTING.md](CONTRIBUTING.md).
