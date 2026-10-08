<!-- idiomas -->
<p align="right">
<a href="../../ESTADO.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="ESTADO.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/ESTADO.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/ESTADO.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/ESTADO.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Status and next steps

Where Console WarOne stands, what is missing and what each missing piece has to do. This is the project's memory: it
lives in the repository so it travels with it. When something here is delivered or decided, this file changes in the same commit.

Last update: October 8, 2026.

## Where it stands

| Part | Status |
|---|---|
| Version | 1.1.0 in the file. What came after is under "Unreleased" in the [changelog](CHANGELOG.md) |
| Console and panel | Interface in five languages, a panel that adapts to the width, the picture of the item under the mouse and the box odds screen |
| Server commands | 17 commands. Installer at version 4 |
| Checked in the game | In the lobby, at 1600 by 900. Still to check inside a match and at scales 0.8 and 2.0 |
| Published package | The 1.1.0 package predates everything under "Unreleased" |

## What is missing

In the order the server owner asked for it.

### 1. Pick the mission and start it from the panel

- Today: `funmap` changes the mission of a room that already exists, and the list is the server's rotation of the day, which has few co-op missions.
- Request: tick one or more missions in the panel and press Start. The room opens and loads one of the ticked missions, without the person having to be in a room first. The list has to include the co-op missions.
- What is known: the emulator has 220 co-op missions in the game data, the rotation comes from `mission_generation_configuration.xml`, and the picture of each mission is in the server cache.
- Depends on: new server commands and a test with a real match.

### 2. Picture of the mission in the list

- As already happens with weapons, items, boxes and achievements. The server has to say which picture each mission uses. It comes together with item 1.

### 3. Removing items

- By player, by event family (holiday items) and by delivery campaign of the staff.
- Always simulate first, ask for confirmation and keep what was removed, so it can be given back.

### 4. Test functions for the staff

- Taking no damage and completing the mission. The `g_godmode` variable does not exist in this game version: the way is a script on the match server, through the bridge that already exists.

### 5. Command help in the other languages

- The console already translates 73 server replies. The text of the `ajuda` command is missing.

### 6. Leftovers of the visual proposal

- Optional `icone=`, `acao=` and `risco=` attributes in `painel.txt`, an opacity floor for the reading areas, and the check inside a match and at scales 0.8 and 2.0.

### 7. Logs on the server side

- A size cap for the bridge reply files and cleanup of the files of ports that no longer exist.

## Open decisions

| Decision | Whose |
|---|---|
| Publishing the new version: the number and the package | Server owner |
| Making the repository public, and before that what to do with the files derived from the game's texts | Server owner |
| How the staff gets the package while the repository is private | Server owner |

## How to retake the documentation screenshots

```
python ferramentas\no_jogo\fotos_por_idioma.py
```

It opens the game five times, once per language, with the console's test script, and saves the 16 screens of each language in
`docs/imagens/<language>/`. It needs the server running, the game closed, a staff account and `imagens.bin` in the console
folder. At the end it puts `config.txt` back as it was.
