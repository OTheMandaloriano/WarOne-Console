<!-- idiomas -->
<p align="right">
<a href="../../../.github/SECURITY.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="SECURITY.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/SECURITY.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/SECURITY.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/SECURITY.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Security

## What this project is

Console WarOne is a tool for the staff of a private server. It runs inside the game of each staff member
and sends admin commands to the server. This page says what protects the server, what does not, and what
to do if something goes wrong.

## Who can use what

| Layer | What it checks | Where |
|---|---|---|
| **Server** | `admin_cmd` decides which profiles may run commands; the DLL does not replace that check | `modules/admin_cmd.js`, in the Masterserver |
| **V1 DLL** | The overlay only turns on for accounts listed as staff | `CONTAS_DA_EQUIPE`, in `dll/src/comum.h` |
| **DEV20 DLL** | Validates the DEV20 build and hashes; commands still require Masterserver authorization | `dll/src/dev20_build.h` and `modules/admin_cmd.js` |
| **Distribution** | The public release contains the admin builds; the players' client package does not | `ferramentas/empacotar.ps1` and marked blocks in the kit scripts |

The real protection is the first one. The other two avoid noise and mistakes, and must not be treated as
a barrier: a DLL can be modified by someone with technical knowledge.

## If `d3d9.dll` is installed in a player's client

Nothing changes for the server.

- The admin commands are refused, and the account is disconnected, because the server checks the logged-in
  account.
- The game's protected variables stay protected: the console uses the game's normal function to change a
  variable, and it refuses the protected ones.
- The variables the console can change are the ones the game already lets any player change.

The admin release is separate from the client distributed to players. Check the kit scripts to make sure
`d3d9.dll` and `ConsoleWarOne` are not copied into the client package.

## What never to do

> [!WARNING]
> - Do not expose the game's API port to the internet. It has no authentication.
> - Do not put a password, token or server address in this repository. The console and the installers do
>   not need any.
> - Keep the admin package separate from the client distributed to players.

## What the console writes on the computer

Only inside the `ConsoleWarOne` folder, next to the game executable: the settings, the panel, the list
data, the install record and `registro.log`. The log has what the console recognized in the game and has
no command line, account or password. What was typed only shows up in it if the game fails while running
the line.

The console opens no connection at all. The admin commands leave through the path the game itself already
uses for chat.

## Reporting a problem

Report vulnerabilities through [GitHub's private security report form](https://github.com/OTheMandaloriano/WarOne-Console/security/advisories/new), available when private vulnerability reporting is enabled. Do not publish exploit details in issues.

Say what happens, how to reproduce it and the console version (it shows at the top of the Console tab and
in the properties of `d3d9.dll`). If it applies, send `registro.log`.
