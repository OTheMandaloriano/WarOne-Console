<!-- idiomas -->
<p align="right">
<a href="../../ARQUITETURA.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="ARQUITETURA.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/ARQUITETURA.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/ARQUITETURA.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/ARQUITETURA.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Architecture

How the console gets into the game, how it talks to the engine, and how an admin command reaches the
dedicated server.

```mermaid
flowchart LR
    subgraph Jogo["Game of a staff member (Game.exe, 32-bit)"]
        DLL["the console's d3d9.dll"]
        MOTOR["Game engine"]
        DLL -- "console variables and commands" --> MOTOR
        DLL -- "admin command, through the chat executor" --> MOTOR
    end
    subgraph Servidor["Server (same machine)"]
        MS["Emulator Masterserver<br>admin_cmd.js"]
        ARQ[("Scripts/admin_ponte<br>requests and replies")]
        DS["Dedicated server<br>admin_ponte.lua"]
        MS -- "writes the request" --> ARQ
        ARQ -- "read once per second" --> DS
        DS -- "writes the reply" --> ARQ
        ARQ -- "reads the reply" --> MS
    end
    MOTOR -- "XMPP" --> MS
    MS -- "reply in chat and in the console" --> MOTOR
```

## Why a DLL

The 2015 client has no usable console: the engine's console exists, but the key that opens it is disabled
in this version, and nothing inside the game's `.pak` files can turn it on. To draw on screen and read the
keyboard, code has to run inside the game process.

The game loads Direct3D by name (`d3d9.dll`), and Windows looks in the executable's folder first. A DLL
with that name in that folder is loaded in place of the system one, without changing any game file. It
loads the real one and forwards everything.

## The DLL, file by file

| File | What it does |
|---|---|
| `proxy.cpp` | It is the `d3d9.dll`: forwards the 8 functions the game looks up by name and follows the video device |
| `entrada.cpp` | Window, keyboard and mouse: the open key, blocking the game while the console is open, the mouse pointer |
| `motor.cpp` | The conversation with the game: lists the variables, runs lines, sends admin commands and receives the reply |
| `interface.cpp` | What shows on screen: the four tabs, drawn with Dear ImGui |
| `painel.cpp` | Reads `painel.txt` and builds the controls |
| `dados.cpp` | Reads `dados.txt`: items, boxes and achievements for the pick lists |
| `registro.cpp` | `registro.log`, the settings and text utilities |
| `roteiro.cpp` | The test script, idle in normal use |
| `vigia.cpp` | Windows commit headroom, physical RAM and Game virtual address space; measures, logs and warns on screen |
| `idiomas.cpp` | The interface texts in the five languages and the language choice |
| `imagens.cpp` | The picture of the option under the mouse in the panel lists: reads the index of `imagens.bin` and creates the texture on demand |
| `tema.h` | The colors and measures of the interface, in one place |
| `versao.h`, `versao.rc` | The version, in one place only, and the file properties |

### When the DLL stays off

The first thing it does is read the command line of the process. It only turns on if the game was started
with the `-uid` of a staff account (`CONTAS_DA_EQUIPE`, in `comum.h`) and is not a dedicated server. In any
other case it only forwards Direct3D: it does not follow the device, does not read the keyboard, does not
write files and does not write a log. The dedicated servers, which are also `Game.exe`, never even load
Direct3D.

### How it draws

The Direct3D object and the device the game receives are the real ones, with a copy of the function table
in which four entries point to the console: creating the device, resetting it and presenting the frame (on
the device and on the swap chain). The copy has 320 entries and not just the 119 public ones, because
Direct3D calls internal functions that sit after them.

When the frame is presented, with the game's frame already finished, the console saves the device state
and the render targets, draws on top and puts everything back as it was. Closed and with no hint on
screen, it returns before any Direct3D call: the cost to the game is zero.

### Keyboard and mouse

The game reads the keyboard and the mouse through the old DirectInput (`DINPUT.dll`), in non-exclusive
mode, and the normal window messages keep arriving. The console:

- steps in front of the window's message handling, to receive letters, keys and clicks;
- follows two functions in the DirectInput device's table, which lives in `DINPUT.dll`. With the console
  open, what the game reads comes back empty, and the keys it believed were pressed are released.

No game code is modified.

The mouse pointer depends on what the game does with the Windows pointer:

| Situation | Which one shows | Where the position comes from |
|---|---|---|
| Windows pointer visible (the lobby) | The Windows one. The console only picks its shape | From the pointer itself |
| Windows pointer hidden (inside a match) | The console's, drawn in the frame | From the movement the game reads through DirectInput |
| Windows pointer visible, but stuck at one point | The console's | From DirectInput |

The calls that touch the Windows pointer only take effect on the thread that owns the window, so all of
them live in the message handling. The frame only decides and asks.

> [!NOTE]
> The pointer drawn by the console has a size that follows the interface scale. The library rounds that
> size down, and with a screen under 1000 pixels tall it became zero: the pointer was drawn with no size
> at all. `interface.cpp` fixes the minimum size, and the test checks the pointer in the screenshot.

### The conversation with the game

The console uses engine objects at fixed addresses of version `1.11700.452.21500`. Before using any of
them, it checks that the function table of the engine console and the beginning of the two chat functions
are the expected ones. If they are not, the game is treated as not recognized and nothing is called. Every
call is protected against errors.

| What | Where, in this version |
|---|---|
| Global engine environment | pointer at `0x1867D30`; the engine console is at `+0x30` |
| Function table of the engine console | `0x15B5550`; run a line at slot `0x80`, find a variable at `0xF0` |
| Console trees | commands at `+0x78`, variables at `+0xA8` |
| Executor of the chat commands | `[[0x181F9D0] + 0x1C8]` |
| Run a chat text | function at `0x602E80` |
| Delivery of the server's reply | function at `0x602E00`, whose address the executor keeps at `+0x50` |

The calls into the engine happen on the game's main thread: the console puts the line in a queue and
sends a message to the window, and it is the handling of that message that runs it.

To show the server's reply, the console swaps the address the executor keeps (a piece of data in the
object, not code) for the address of one of its own functions, which records the reply and calls the
original. The reply still goes to chat as always.

The mission list is the same `funmap` command, requested silently when the list is opened: in that case
the lines of the list are kept and do not go on to chat or to the console.

## The commands on the server

The emulator already had admin commands through chat, in the form `/remote command`, replying in Russian.
The installer in `servidor/`:

- replaces the replies with Portuguese text, line by line, checking the fingerprint of each original line
  before touching it;
- adds `ajuda`, `item`, `caixas`, `premios`, `pausar` and `soltar`;
- routes the new commands through a function that catches errors: in the original emulator, an exception
  inside a command brings the whole channel down.

### The bridge to the dedicated server

`pausar` and `soltar` need to change a variable inside the dedicated server of the room, which is another
process. The emulator has no way to send it a console line, so the conversation goes through a file:

1. The authorized account asks for `pausar`. The emulator checks the account and the room, and writes the
   request to `Warface\Game\Scripts\admin_ponte\pedidos_<port>.lua`.
2. `admin_ponte.lua`, inside the dedicated server, reads that file once per second, runs the line (only
   the variables in the `PERMITIDAS` list) and writes `resposta_<port>.txt`.
3. The emulator reads the reply and only then answers in chat.

The game clears the script timers when a mission loads. That is why the script does not depend only on
its own timer: it gets a pulse every time a game script arms a timer or queries a variable, and re-arms
itself from it.

What was run is kept in `registro_<port>.txt`, in the same folder. In a player's game the script checks
once that it is not a dedicated server and stops.

### The names in Portuguese

`admin_nomes.json` has the name of each item, achievement and mission, taken from the game's own texts.
The emulator never loaded the achievement names, so searching by name found nothing: now it searches those
names, ignoring accents and capital letters.

The same data feeds the panel lists (`dll/dados/dados.txt`) and the guides in `docs/`. Everything comes
from a single place:

```
servidor\ferramentas\exportar_dados_do_kit.js   reads the kit and writes servidor\dados\*.json
servidor\ferramentas\gerar_lista_de_itens.py    builds admin_nomes.json, dados.txt, ITENS.md, itens.csv and WARBOX.md
```

## Decisions

| Decision | Reason |
|---|---|
| Swap an address stored in an object, not game code | A piece of data goes back to what it was when the game closes, and does not depend on write permission to code memory |
| A file-based bridge | It is what both sides already know how to do without changing the game protocol. The limit is the emulator and the dedicated server on the same machine |
| Pick lists in a data file, not inside the DLL | Changing the server's shop does not require a rebuild: just generate `dados.txt` again |
| Missions requested from the server, not from a file | The server rotates the missions, and the number of each one changes with them |
| Marked blocks in the kit scripts | The console installer and the commands installer write in the same place without depending on each other, and uninstalling removes only its own part |
