# DEV20 x64 client
The universal installer reads `instalador/alvos.json`, detects V1 x86 or DEV20 x64 from the selected `Game.exe`, and verifies the build hashes. Install in a separate folder for each client.

This target is separate from the 2015 legacy client. It builds an x64 DLL for `GameClient\Bin64\Game.exe` and keeps the old implementation in `dll\compilar.bat`.

## Validated identity

| Module | Version | Image size | SHA-256 |
|---|---|---:|---|
| `Game.exe` | `1.22400.5519.45100` | `0x4D000` | `5359D542CB587F3F177F8C2EB4C5C0F44A36E93C3D8D90E74426988962102507` |
| `CrySystem.dll` | `1.22400.5519.45100` | `0xD90000` | `97E9A829C17B2B2CA11B92424FF643CE9A050D4E1A7687BE990441E1D6E7CC01` |
| `CryGame.dll` | `1.22400.5519.45100` | `0xF16000` | `3692C3D0F928B96F9107041EF160D67D5EC7D10CD7CEB91B3BFDF731FF663852` |
| `CryOnline.dll` | `1.0.0.1` | `0x162000` | `21269613210714CE2AADB75A01CA89AE44A525003C7A11435198152864B98704` |

The resolver checks PE x64, image size, and file hash. It also checks the signatures and slots used from `IConsole` in `CrySystem.dll`; RVAs are in `dll\src\dev20_build.h`. They are not runtime VAs.

## Console and panel

- The x64 proxy forwards the remaining exports to Windows `d3d9.dll` and tracks the D3D9/D3D9Ex interfaces created by the game.
- The proxy activates only for the DEV20 build/hash and passes through server/dedicated processes; it does not depend on `-uid`. The Masterserver remains authoritative for `admin_cmd`.
- The proxy activates after validating the DEV20 build/hash and dedicated-server flags; it does not depend on a `-uid` command-line argument. The Masterserver remains authoritative for `admin_cmd`.
- Before installing hooks, the proxy pins itself until process exit; this keeps vtables and the admin callback that point into the DLL valid.
- `Present`, `Reset`, `PresentEx`, and `ResetEx` are hooked through COM vtables. The clone preserves the public slot count and walks adjacent regions in the same allocation, up to 2,048 executable entries, to keep private methods. The exact tail length remains unknown; each hook logs whether installation succeeded. The old 320-entry table and x86 assembly are not used.
- The Variables tab has two searchable views: current CVars from `IConsole::VisitVariables`, and names from the live `IConsole` tree. `?text` searches names inside WarOne; select a name and choose **Native help**, or type `name ?`, to query IConsole and show output captured by `IOutputPrintSink` in the Console tab.
- The default panel has 13 groups and 118 controls, with search by label/name/command and visible marks for unconfirmed candidates. Forwarding `g_cheats` to the dedicated server does not disable anti-cheat; the DLL preserves the game's `CHEAT` protection.
- The Cheats tab combines curated actions with CVars marked `CHEAT`; the Console tree view shows dynamic `IConsole` names. Toasts say “sent” and identify the action without claiming success before a reply/readback.
- WarOne defaults to quote/Ё and F1; F2/F3 are not overlay hotkeys. A test report noted that F1 also triggers a camera action in one context, but I did not find that bind in the inspected PAKs or `online.cfg`. WndProc consumes configured key messages and now reserves those keys in `WM_INPUT` too. The `GetAsyncKeyState` path is not filtered, and DirectInput blocking remains unverified because `DINPUT.dll` was not loaded.
- D3D9 rendering, the ImGui WndProc handler, and `Reset` share a recursive critical section. An SEH fault in the overlay logs its address and thread, disables subsequent overlay frames, and lets Game continue.
- The memory monitor separates free physical RAM (`ullAvailPhys`) from Windows commit headroom (`ullAvailPageFile`). `aviso_de_memoria` checks commit headroom, not physical RAM; low headroom can prevent new allocations.
- Reads and execution use `ICVar::GetString` and `IConsole::ExecuteString`; synchronous engine messages are captured through `IConsole::AddOutputPrintSink`. WarOne uses silent execution to avoid echoing the line in the native console. The game keeps its own rules, including `CHEAT` protection.
- Item, box, and achievement lists are generated from `XmppServer`, the DEV20 XML files, and `Portuguese.pak`; searches by internal name still work when the game has no translation.


## Crash diagnosis

Through 2026-12-11 00:30, the Application log records 11 `c0000409` failures at `ucrtbase.dll+0xA527E` with parameter 1 equal to `7` (`FAST_FAIL_FATAL_APP_EXIT`); `c0000374` and `c0000005` were also recorded. The fail-fast code does not prove out-of-RAM, and the archived WER reports contain only `Report.wer`, with no crash stack or dump. [Microsoft documents `0xC0000409` as fail-fast](https://learn.microsoft.com/en-us/shows/inside/c0000409).

In the 2026-12-11 00:50 snapshot, commit headroom fell to 1,000 MB, physical RAM to 602 MB, and Game held 1,863 MB of commit; by 00:51, headroom recovered to 2,780 MB. This shows memory pressure in that session but does not identify the WER failure's cause. The current build serializes Present, WndProc, and Reset; the interface started with three confirmed D3D9 hooks. During debugging, x64dbg repeatedly paused Game on first-chance exceptions in `gdi32full.dll`; after detaching, the process became responsive again. This explains the unresponsive debugger session, not the earlier fail-fast events.

## Administrative commands
The full inventory of panel functions, admin commands, testmode presets, and PAK CVar candidates is in the [DEV20 build catalog](../../../catalogos/dev20/1.22400.5519.45100/catalogo.md). It separates static names from runtime registrations; use Console tree for the active session list.


The client uses the `CryGame.dll` XMPP `admin_cmd` handler; the server continues to decide access. The active dispatcher is `XmppServer\Masterserver\modules\admin_cmd.js`.

| Commands | Active backend status |
|---|---|
| `help`, `item`, `giveitem`, `caixas`, `premios`, `chances`, `findachievements`, `giveachievement`, `online`, `kick`, `ban`, `king` | Implemented in the Masterserver |
| `observer`, `funmap` | Use native room protocols and retain leader and match-state checks |
| `screen` | Sends a request to the dedicated server; XmppServer does not store or return the image |
| `test1` | Legacy test command: tries to send `rg01_shop` and `rg01_zsd01_shop` to the admin profile; replies before the notification is confirmed |
| `tu` | In the current room, marks the admin profile as not ready and increments the room revision |
| `pausar`, `soltar` | `admin_cmd.js` writes requests for `admin_ponte.lua`; Lua only accepts `sys_AI 0/1`, confirms the value, and releases the AI when the mission changes. The DEV20 installer preserves the compiled bootstrap by redirecting its `scripts/Tweaks.lua` load to `scripts/WarOneTweaks.lua`; that wrapper loads the original Tweaks and then the bridge. |

PAKs contain CVar names and `cl_ds_command` in testmode presets, which does not prove production-client registration. In a runtime screenshot, `?hack` lists `cl_hack_sway` (not `cl_hack_sway_h`) and `g_hack_magnet_offset` is 10; the panel now uses the observed name, keeps the old name as an unconfirmed candidate, and offers both 4 and 10 for distance. The text search found no F1/F2/F3 binds in the checked PAK/config entries; the reported F1 camera action remains unidentified. `r_GetScreenShot` remains an unconfirmed candidate. `test1` and `tu` are now in the panel and `/remote help`.

`XmppServer\Masterserver\scripts\admin_nomes_dev20.json` is generated with the package, avoiding a PAK scan and thousands of XML parses in the Masterserver loop.

## Build and package
The universal ZIP is created by `ferramentas/empacotar.ps1`; it carries V1 and DEV20 DLLs in separate folders and omits game PAKs and `imagens.bin`.

In PowerShell:

```powershell
.\dll\compilar.bat
.\dll\compilar-dev20.bat "<workspace>"
powershell -File .\ferramentas\empacotar.ps1
```

The output is in `dll\saida\DEV20-x64\`: `d3d9.dll`, `ConsoleWarOne` with `dados.txt`, `painel.txt`, `config.txt`, and `imagens.bin`, plus `Servidor\AdminPonte` with `admin_ponte.lua`, `admin_ponte.js`, and `WarOneTweaks.lua`. Both `GameData.pak` and `GameScriptsC_x64.pak` are ZIP files in this build. To regenerate only the data:

```powershell
python .\ferramentas\gerar_dados_dev20.py --workspace "<workspace>" --verbose
```

The data generator reads `<workspace>\XmppServer\Masterserver\cache_json\items.json`; the image generator reads `<workspace>\GameClient\Game\GameData.pak` directly as a ZIP. Previews cover icons present in this build's assets.

As of 2026-12-12, WER recorded two different crashes: c0000409 in ucrtbase.dll after a cl_hack_recoil write, then c0000005 in cryaction.dll+0x5c4b8 while entering bw_hideout. The latest Game.log shows no_masterserver and failed cl_ds_command g_cheats 1/0 sends before the local map load. Static disassembly confirms a null-pointer read at 0x10; the caller remains unknown because WER retained no dump. The D3D9 proxy was loaded, but that alone does not prove it caused the crash. The universal package 2.0.0-rc.3 is local and unpublished; the remote CVar guard is installed, while game stability still needs validation.
