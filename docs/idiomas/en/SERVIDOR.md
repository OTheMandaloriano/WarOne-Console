<!-- idiomas -->
<p align="right">
<a href="../../../servidor/README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="SERVIDOR.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/SERVIDOR.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/SERVIDOR.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/SERVIDOR.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# servidor

The admin commands: what gets installed in the emulator and in the dedicated server.

| Folder or file | What it is |
|---|---|
| `instalar_ponte.py` | Installs and uninstalls in the kit selected with `--kit` or `WARONE_LEGACY_KIT` |
| `emulador/scripts/` | New emulator files: the help (`admin_ajuda.js`), the Portuguese names (`admin_nomes.js` and `admin_nomes.json`) and the emulator side of the bridge (`admin_ponte.js`) |
| `jogo/Scripts/admin_ponte.lua` | The script that runs inside the dedicated server and executes `pausar` and `soltar` |
| `dados/` | Items, achievements and shop offers as the emulator knows them, exported from the kit |
| `ferramentas/` | Generate the lists and the guides, restart the servers |
| `testes/` | Dry tests, with no game and no server |

## Usage

```
python instalar_ponte.py --kit "<legacy kit>"             dry run of the install
python instalar_ponte.py --kit "<legacy kit>" --aplicar installs with a reversible backup
python instalar_ponte.py --kit "<legacy kit>" --remover --aplicar undoes the install
Set `WARONE_LEGACY_KIT` to avoid repeating `--kit`.
```

After installing or uninstalling, restart the Masterservers and the dedicated servers:

```
powershell -File ferramentas\reiniciar_masterservers.ps1 -Kit "<kit>" -Aplicar
powershell -File ferramentas\reiniciar_servidores_de_partida.ps1 -Aplicar
```

The walkthrough is in [INSTALACAO.md](INSTALACAO.md), the commands in [COMANDOS.md](COMANDOS.md) and how
the bridge works in [ARQUITETURA.md](ARQUITETURA.md).

## Generating the lists again

After changing items or the shop in the kit:

```
node ferramentas\exportar_dados_do_kit.js
python ferramentas\gerar_lista_de_itens.py
```

The first step only reads the kit and writes into `dados`. The second builds `admin_nomes.json`, the DLL's
`dados.txt` and the guides `ITENS.md`, `itens.csv` and `WARBOX.md` in `docs/`. The game texts come from the
folder given in `--textos`.

## Adding a match command

1. `emulador/scripts/admin_ponte.js`, table `COMANDOS`: the name of the command and the console lines.
2. `jogo/Scripts/admin_ponte.lua`, table `PERMITIDAS`: the variable has to be there, otherwise the line is
   refused.
3. `emulador/scripts/admin_ajuda.js`: the description and the examples in Portuguese.
4. `instalar_ponte.py`, in `CMD_CASE_NOVO`: the `case` of the new command.
5. `dll/src/motor.cpp`, in `COMANDOS_DE_ADMINISTRADOR`: so the console accepts the name without `/remote`.

The game chat does not decode the apostrophe or the quotation mark: no text that goes to chat can have
those characters, and no line goes past 110 characters. The tests check it.
