<!-- idiomas -->
<p align="right">
<a href="../../../CHANGELOG.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="CHANGELOG.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/CHANGELOG.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/CHANGELOG.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/CHANGELOG.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Changelog

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the versions follow
[semantic versioning](https://semver.org/).

## [Unreleased]

### Documentation

- The README and guides now describe V1 and DEV20, provide item and Warbox reference pages in all five languages, and explain that in-game names remain in Portuguese.
- Security docs distinguish the V1 account gate, DEV20 build validation, and Masterserver command authorization; the MIT license has localized informational summaries.
- The code of conduct and security policy now describe public community distribution and private vulnerability reporting in all five languages.
- Compatibility and status pages now distinguish stable V1 from DEV20 RC3 and explain why unknown builds are refused.

## [2.0.0-rc.3] - 2026-12-12

### Fixed

- Remote toggles distinguish on, off, pending, and unavailable readback states; unconfirmed requests leave the pending state and automatic polling no longer emits internal timeout noise.
- The pending toggle marker now contrasts with its amber track; box-odds queries use the reserved prefix correctly instead of falling through to native command lookup.
- Toggles without readback keep a dim knob on the left with a **No readback** label; pending requests use a dark track, amber border, and light knob.
- Dedicated readback removes the `estado :` label before parsing values; odds replies now carry one correlation token.
- The internal odds prefix now uses separate literals, avoiding the C++ `\x01c` escape; pending toggles use a dark track and a high-contrast knob.
- `IConsole` enumeration no longer repeats every 15 seconds; WER recorded a fast-fail two seconds after the last scan, but no dump proves causality.
- The Logs tab combines new `Game.log` lines with native `IConsole` output, filters by source/level, and uses a bounded buffer.
- The DEV20 inventory refreshes after `admin_cmd` becomes ready, when Panel/Cheats/Variables opens, and once when a local room responds; missing names are described as absent from the current inventory. Remote toggles explain when a room or dedicated server is missing.
- The no-room state now explains that the Masterserver did not associate this session with a room; the toggle stays disabled instead of targeting an unrelated dedicated server.
- The panel search now aligns with the controls column, with the icon and input integrated.
- The universal installer detects V1 x86 or DEV20 x64 by architecture and hash; `-Alvo` selects explicitly. The packager builds one ZIP with separate DLLs and leaves PAKs and `imagens.bin` out.
- Positive `cl_hack_recoil` values are blocked after `Game.exe` closed; immortality now labels dedicated readback as a CVar state without claiming a player effect. Toasts display their return detail.
- `cl_ds_command` with a remote CVar is sent only after a recent room/server readback; remote toggles stay disabled while the state is unknown or stale.
- The universal package and installer detect V1 x86 or DEV20 x64 from the manifest; each game folder receives only its matching DLL, and the package excludes PAKs and `imagens.bin`.

### Limitations

- The game identifies the D3D9 proxy as `CHEAT: library_location`; WarOne does not suppress this warning or alter the game's check.

## [2.0.0] - 2026-12-10

### Added

- Separate x64 target for Warface DEV20 `1.22400.5519.45100`, with PE identity, hashes, image sizes, and RVAs validated in `dll/src/dev20_build.h`.
- Dynamic CVar enumeration through `IConsole::VisitVariables`, command listing from the current console tree, and execution through `IConsole::ExecuteString`; the game's `CHEAT` protections remain active.
- DEV20 XMPP `admin_cmd` handler connected to the console and response callback, preserving Masterserver authorization.
- x64 build and package in `dll/saida/DEV20-x64`, with panel data generated from current DEV20 catalogs.
- DEV20 panel search by label/CVar/command, a Cheats tab and searchable `IConsole` tree view, 13 groups and 118 controls; short toasts distinguish queued commands from confirmed success. The default hotkeys retain quote/Ё and F1.
- Per-build Markdown catalog in `catalogos/dev20/1.22400.5519.45100/`, with panel actions, Masterserver commands, testmode presets, and 1,823 unique PAK CVar candidates; the runtime list is labeled separately.

### Fixed
- Overlay initialization/rendering is serialized across D3D9 device Present, WndProc, and Reset; an SEH fault logs address/thread and disables later overlay attempts.
- Present across multiple D3D9 devices, the ImGui WndProc handler and Reset now share a recursive critical section; an overlay SEH fault logs its address/thread and disables later render attempts.
- Toasts now stay within the screen, wrap their text, and distinguish queued, sent, confirmed, rejected, local failure, and timeout states. The panel starts its admin wait only when the local dispatcher is ready and matches the reply to the corresponding command.
- The odds panel now separates a local send failure from a missing server reply; each `admin_cmd` callback mismatch has its own log reason.
- `admin_cmd` validation now checks the bound `this` and invoker fields at `+0x60`, `+0x68`, `+0x98`, and `+0xA0`; `+0x50` and `+0x88` are internal wrapper fields, not `this`.

- `giveitem` uses DEV20 handlers for currency, keys and `meta_game`; unsupported item types are rejected instead of reporting success. The `d` form is no longer inferred from XML alone, and box/package opening counts are validated.
- `pausar` and `soltar` use the local bridge with `sys_AI` confirmation, per-server serialization and restoration when the mission changes. The DEV20 installer preserves the compiled Lua PAK bootstrap and integrates `WarOneTweaks.lua`, which loads the original Tweaks script before the bridge.
- Admin replies are matched by command name before reaching the parser; duplicate requests for the same command are serialized, and an unrelated timeout cannot clear another pending request.
- The DEV20 proxy does not depend on a local `-uid`: it validates the build/hash and leaves admin authorization to the Masterserver. WndProc setup no longer reads the window title synchronously inside `Present`.
- Vtable copying walks adjacent regions in the same allocation, up to 2,048 executable entries, and logs whether each device hook was installed.
- Local `admin_cmd` readiness is checked every 500 ms and logs its failure reason; administrative requests wait up to 15 seconds.
- `funmap` now consumes only the successful list header and numbered rows. Server errors remain visible and do not clear the list.

### Limitations

- `pausar` and `soltar` use `admin_ponte.js` with Lua confirmation through `sys_AI`. The reversible DEV20 installer patches one Lua 5.1 PAK string to load `WarOneTweaks.lua`, which preserves the original Tweaks script and then loads the bridge. Two dedicated logs confirmed bridge startup; the actual `sys_AI` effect still needs a match test. `screen` only sends the request, and the backend does not return or store the image.
- Runtime validation confirmed `admin_cmd ready` and that `/remote help` returns the command list with a reply toast. State-changing admin actions still need individual validation.
- The PvE list depends on the `warface.cache` document with `_id: "missions_pve"`; the Masterserver needs that list before `funmap` can populate the menu. Commands under **Under review**, `?hack`, and the infinite-ammo apostrophe remain independently unverified.

## [Unreleased]

### Added

- **Box odds** screen in the Warbox group of the panel: pick the box and the table shows each prize with its original odds, the current ones and the average (1 in N). Changing a prize adjusts the others of the group in the same proportion, the guarantee can be adjusted too, and **Restore the original** undoes it. On the server it is the new `chances` command: the adjustment lives in `admin_chances.json`, applies right away and does not touch the emulator files.
- The console follows the language: when you switch the flag, the lines already written switch too, and the replies of the admin commands show in the chosen language (73 known replies; the text of the `ajuda` command stays in Portuguese).
- **Clear** button on the Console tab, next to Send.
- Picture of the weapon, item, box or achievement in the panel lists: it shows next to the list when the mouse is over a line, and next to the pointer when the field already has something chosen. The pictures come from the `imagens.bin` file, which each installation builds from the game's own files with `ferramentas\gerar_imagens.py` (the file does not ship with the console). Only the index stays in memory: a picture is read when the mouse passes over it and only the last 12 are kept. The `imagens` key of `config.txt` turns it off.
- Language switch in the window itself: Portuguese, English, Spanish, Russian and Chinese, with the flag button at the top right. The choice is kept in the `idioma` key of `config.txt`. Server replies and item names stay in Portuguese.
- Memory monitor: the console reports physical RAM separately from Windows commit headroom; `aviso_de_memoria` tracks headroom for new allocations, not free physical RAM.
- The log keeps the previous session in `registro.anterior.log` and is capped at 256 KB per session. An unhandled exception leaves a line with the code, module, address, commit headroom and available physical RAM.
- Icons (Font Awesome 6 Free, embedded in the DLL) on the tabs, the groups and the actions.

### Changed

- The documentation screenshots now exist in each of the five languages: 16 screens per language, taken inside the game with the console in that language.
- The interface is back to the visual proposal. The letters came out a quarter smaller than drawn (the library measures a font by its line height, the proposal by its body): now they come out at the right size. The title is drawn, with the mark, the version, the language and the close button; the opening notice shows the keys as keys; the lists have the thin arrow; the variable name sits under the label; the state of a request (waiting, no reply) shows next to the control.
- The mission list spells out the type (Co-op easy, Survival, Training, Cyber Horde), and the search of the lists starts empty every time one opens.
- The panel adapts to any window width: in a narrow window the rail keeps only the icons, the label moves above the fields and a field that does not fit drops to the next line. The footer became a status bar in segments, with icon and short text.
- New look for the window: the Painel tab gets a rail of groups, split into Equipe (team) and Meu jogo (my game); buttons with no fields carry the name of the action; the line about to be sent shows under the delivery row; `ban` and `@all` ask for confirmation; a footer shows the game state and commit headroom.
- Contrast: the main action is now amber with dark text, the active tab is marked by an underline and fields have a border. Colors and measures live in `dll/src/tema.h`.
- The mouse pointer was checked in a real match and left the list of limitations.
- Console and Logs now wrap with the active font scale and actual panel width. Logs account for the severity prefix and rebuild labels when the language changes.
- Item delivery shows a readable player/item summary instead of raw command syntax. Item filters use dependent XML options with larger selectors; SED is shown as compatibility data unavailable until a mapping is confirmed.
- Panel labels are shorter and translated in all five languages. Toggles without authoritative readback remain pending and never show a confirmed success.
- Tooltips now wrap inside the window and the memory hint is shorter. Remote toggles without readback use `?` for unknown state; enable and disable requests get the same pending highlight.
- Remote toggles now read a whitelisted set of dedicated-server CVars through the Lua bridge; the panel shows On/Off after readback. The panel search now has an inset icon and aligned field.
- Admin replies without a status prefix now close only the pending request for the same command and show a generic reply toast; WarOne does not treat them as success.
- The DEV20 panel now builds filters from XML class, `item_category`, `root_type`, slots and compatibility relations; local switches wait for readback and Magnet uses a slider. Unverified actions show a warning, and long labels wrap.
- Long console output wraps; the Logs tab separates up to 512 recent lines from `GameClient\\Game.log`. `DedicatedServer.exe` stdout is a separate process and is not included.
- Box-odds queries now carry a per-request ID and confirm only after all expected chunks arrive. The Masterserver handler was updated on disk; active processes were not restarted in this change.
- CVars marked `CHEAT` remain protected by the game and are shown as read-only.

## [1.1.0] - 2026-10-06

First version published in this repository. It brings together the console (the DLL) and the server's
admin commands, which used to be two separate projects.

### Added

**Console**

- Panel with **searchable pick lists**: 350 weapons, 171 pieces of gear, 922 items in total, 27 boxes and
  432 achievements are picked by name. Only the player's nickname and the values are typed.
- **Mission list from the server**, requested silently when the list is opened: nothing shows in chat.
- An `entrega` control in the panel, which builds the four fields of `giveitem` and already suggests the
  delivery form the shop uses for the item.
- Fields between braces in a button's line: `{apelido}` to type, `{caixa:caixas}` to pick from a ready-made
  list and `{modo:a=Fácil,b=Difícil}` to pick among options written right there.
- The DLL **only turns on for staff accounts**. On any other account, and on the dedicated servers, it only
  forwards Direct3D: it does not draw, does not read the keyboard and does not write files.
- Settings `seta_do_mouse` (`auto`, `console`, `sistema`) and `aviso_segundos`.
- The DLL identifies itself in the file properties (product Console WarOne, with the version).

**Server commands**

- The `premios` command: the prizes of any box and the chance of each one, from the weights the draw uses.
- The bridge's requests folder stays out of the manifest and of the players' package.

**Installation and tools**

- `INSTALAR.bat` and `REMOVER.bat`: install and uninstall with two clicks. Uninstalling returns the game
  folder to what it was, byte for byte.
- The installer keeps a `d3d9.dll` from another program and puts it back on uninstall, does not replace an
  edited panel or edited settings, and refuses a running game and a 64-bit game.
- Installer tests (37 checks) and a repository hygiene check.
- README and guides in five languages: Portuguese, English, Spanish, Russian and Chinese.
- A test script that runs inside the game, with the game locked for keyboard and mouse while it runs.

### Changed

- The console's files in the game folder all live in a single folder, `ConsoleWarOne`, next to the
  executable. They used to be loose.
- The **key hint** shows at the top of the screen when the game starts and **goes away by itself** after 5
  seconds. It used to stay on screen the whole time.
- The game's lists are only copied when they change, not on every frame.
- The two installers write to the kit scripts with marked blocks, and neither depends on the other.

### Fixed

- **The mouse pointer disappeared with the console open.** The size of the pointer drawn by the console
  follows the interface scale, and the library rounds that size down: with a screen under 1000 pixels tall
  the scale is below 1 and the size became zero. The pointer was drawn, but with no size at all. Now it is
  never smaller than normal, and in the lobby the one that shows is the Windows pointer itself.
- The mouse movement that moves the console's pointer did not arrive: the game reads the mouse from the
  device state, and the console only looked at the queue. With the Windows pointer hidden, the console's
  did not move.
- The mission picked in the panel was lost while the new list was arriving from the server.
- The login file of account 1 in the kit had the password from before the passwords were changed, and the
  game closed with "incorrect account or password".
- Game texts with an en dash become a hyphen in the lists: the panel font and the chat do not have that
  character.

### Security

- `d3d9.dll` and the `ConsoleWarOne` folder go into the list of what never goes to the players, in the
  manifest and in the client package.
- No command is sent to the server just because the panel is on screen: the mission list is requested when
  the person opens the list.

### Known

- The mouse pointer inside a real match has not been checked. The equivalent case was checked inside the
  game, with the pointer hidden by simulation.
- The full list is in the [README](../README.en.md#limitations).

## [1.0.0] - 2026-10-06

Working version, not published.

### Added

- Console on the game screen, opened with the key below Esc or with F1, in four tabs: Console, Painel,
  Variáveis and Ajuda.
- Reading the 1,749 variables of the game console, with the current value and a mark on the 231 protected
  ones.
- Admin commands through the console, by the same path as chat, with the server's reply on screen.
- Panel defined in a text file, with button, checkbox, slider, list and text field.
- On the server: `pausar` and `soltar` (the bridge to the dedicated server), `ajuda` with a description and
  examples for each command, `item`, `caixas`, the command replies translated from Russian and the
  Portuguese names of items, achievements and missions.

[1.1.0]: https://github.com/OTheMandaloriano/WarOne-Console/releases/tag/v1.1.0
[2.0.0-rc.3]: https://github.com/OTheMandaloriano/WarOne-Console/releases/tag/v2.0.0-rc.3
