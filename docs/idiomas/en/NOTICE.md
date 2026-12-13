<!-- idiomas -->
<p align="right">
<a href="../../../NOTICE.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="NOTICE.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/NOTICE.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/NOTICE.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/NOTICE.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Third-party notices

The code in this repository belongs to the WarOne project and is under the MIT license (the
[LICENSE](../../../LICENSE) file). It uses and mentions third-party material, listed here.

## Dear ImGui

The console interface is drawn with [Dear ImGui](https://github.com/ocornut/imgui), version 1.89.9, by
Omar Cornut and contributors, under the MIT license. The files are in `dll/terceiros/imgui`, unmodified,
with the original license in `dll/terceiros/imgui/LICENSE.txt`.

## Fonts

The console distributes no font at all. It loads Segoe UI and Consolas from the Windows fonts folder of
whoever uses it; they belong to Microsoft and already ship with the system. If they are missing, the font
built into Dear ImGui is used.

## Icons and flags

The repository carries three assets in `dll/terceiros/` for the next version of the console. The DLL of
version 1.1.0 uses none of them.

| Asset | Version | License | Where |
|---|---|---|---|
| [Font Awesome Free](https://fontawesome.com), Solid icon font | 6.7.2 | SIL OFL 1.1 for the font, CC BY 4.0 for the icons | `dll/terceiros/fontawesome/` |
| [IconFontCppHeaders](https://github.com/juliettef/IconFontCppHeaders), icon codepoints | commit `8a381189ecfe` | zlib | `dll/terceiros/iconfontcppheaders/` |
| [flag-icons](https://github.com/lipis/flag-icons), five flags | 7.5.0 | MIT | `dll/terceiros/flag-icons/` |

## The game and the emulator

This repository has no file from the game or from the emulator.

- **Warface** belongs to Crytek and its publishers. The console is a tool for the staff of a private
  server, made for the 2015 client (version `1.11700.452.21500`).
- **IgEmulator** is the server emulator in which the admin commands are installed. The installer in
  `servidor/` changes its files in the place where they already are: what is kept here are the changes
  (the new text and the fingerprint of the old line), not the files.
- **The pictures of the panel lists** belong to the game. The repository holds only the tool that cuts them
  out (`ferramentas/gerar_imagens.py`): the `imagens.bin` file is built on each installation, from the game's
  own files, and is not published.

## Names taken from the game's texts

The pick lists and the documentation use the name the game gives each item, box, achievement and mission.
Those names come from the game's own texts and belong to its owners. They are in:

| File | What it has |
|---|---|
| `dll/dados/dados.txt` | items, boxes and achievements for the panel lists |
| `servidor/emulador/scripts/admin_nomes.json` | the same names, for the chat commands |
| `servidor/dados/*.json` | items, achievements and shop offers as the emulator knows them |
| `docs/ITENS.md`, `docs/itens.csv`, `docs/WARBOX.md` | the guides generated from them |

> [!IMPORTANT]
> The game names and data listed above are derived from Warface text and are not covered by the code's
> MIT license. Publishing this repository does not claim rights to the game or grant a license to that
> material; Warface belongs to its rights holders.
