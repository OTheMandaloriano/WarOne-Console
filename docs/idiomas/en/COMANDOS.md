<!-- idiomas -->
<p align="right">
<a href="../../COMANDOS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="COMANDOS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/COMANDOS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/COMANDOS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/COMANDOS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Admin commands

There are 17 commands. They work in three ways, and the result is the same:

| Where | How to write it |
|---|---|
| In the game chat | `/remote pausar` |
| In the Console tab | `pausar` or `/remote pausar` |
| In the Painel tab | With the matching button |

Only the server's administrator accounts (logins 1 and 2) can use them. Any other account that tries is
disconnected by the server.

Inside the game, `/remote ajuda` lists all of them and `/remote ajuda name` explains one, with examples.
The command names and the replies are in Portuguese.

<img src="../../imagens/en/console-administrador.jpg" alt="The command list in the Console tab" width="900" />

## Summary

| Command | How to write it | What it does |
|---|---|---|
| [`ajuda`](#ajuda) | `/remote ajuda [command]` | Lists the commands, or explains a single one |
| [`pausar`](#pausar-and-soltar) | `/remote pausar` | Freezes the enemies of the match in your room |
| [`soltar`](#pausar-and-soltar) | `/remote soltar` | Releases the enemies that were frozen |
| [`item`](#item) | `/remote item text` | Finds an item by name and shows how to give it |
| [`giveitem`](#giveitem) | `/remote giveitem nickname item type value` | Gives an item to a player |
| [`caixas`](#caixas) | `/remote caixas [nickname]` | Shows a player's box guarantee count |
| [`premios`](#premios) | `/remote premios box` | Shows the prizes of a box and the chance of each one |
| [`chances`](#chances) | `/remote chances box` | Shows and adjusts the odds of each prize of a box |
| [`findachievements`](#achievements) | `/remote findachievements text` | Lists the number and name of the achievements that have that text |
| [`giveachievement`](#achievements) | `/remote giveachievement nickname number` | Gives an achievement |
| [`online`](#online) | `/remote online` | Shows how many players are connected |
| [`kick`](#kick-and-ban) | `/remote kick nickname` | Disconnects the player from the server |
| [`ban`](#kick-and-ban) | `/remote ban nickname` | Blocks the player's account and disconnects |
| [`king`](#king) | `/remote king` | Makes you the owner of the room |
| [`observer`](#observer) | `/remote observer nickname` | Switches a player in your room between player and observer |
| [`funmap`](#funmap) | `/remote funmap [number]` | Lists the PvE missions, or changes your room's mission |
| [`screen`](#screen) | `/remote screen nickname scaleW scaleH` | Asks for two screenshots of a player's screen |

`help` and `comandos` also work in place of `ajuda`, `itens` in place of `item`, `caixa` in place of
`caixas` and `premio` in place of `premios`.

## ajuda

```
/remote ajuda
/remote ajuda giveitem
```

`ajuda` means help. With nothing after it, it lists the 17 commands, one line each. With the name of a
command, it explains only that one and shows ready-made examples, with your own nickname in the right place.

## pausar and soltar

```
/remote pausar
/remote soltar
```

`pausar` means pause and `soltar` means release. You have to be in the room, with the match running. The
enemies stay where they are until `soltar`. When the match ends, or another mission loads, they come back
by themselves: the pause only holds for the match in which it was requested.

The reply only shows after the dedicated server confirms. If it does not confirm within 3 seconds, the
reply is `[Sem resposta]` (no reply): almost always the dedicated server was not restarted after the install.

## item

```
/remote item gold
/remote item m249 para
/remote item colete
```

Searches the Portuguese name and the internal name, ignoring accents and capital letters. Each line has
the internal name, the in-game name, what the item is and how to give it. It shows up to 8 at a time: if
too much comes back, type more letters or one more word.

In the panel you do not need this: the pick lists already search by name.

## giveitem

```
/remote giveitem nickname item type value
```

There are always four parts.

| Part | What to write |
|---|---|
| `nickname` | The player's nickname. `@online` gives to everyone connected and `@all` to all accounts |
| `item` | The internal name of the item. To find it: `/remote item text`, or the list in [ITENS.md](../../ITENS.md) |
| `type` and `value` | The form of the delivery, in the next table |

| Type | The player gets | Value |
|---|---|---|
| `d` | The item for good, with wear: it wears out with use and is repaired in the workshop | `0` |
| `u` | The item for good, without wear | `0` |
| `e` | The item for a period | `12h`, `7d` or `1m` (hours, days, months) |
| `q` | An amount of a consumable item | the amount |

```
/remote giveitem Fulano mg07_gold01_shop d 0            M249 Para Gold, permanent
/remote giveitem Fulano ar01_shop e 7d                  Tavor TAR-21 for 7 days
/remote giveitem Fulano coin_01 q 5                     5 resurrection coins
/remote giveitem Fulano exp_item_01 q 5000              5,000 experience
/remote giveitem @online game_money_item_01 q 10000     10,000 GP to everyone connected
```

The item arrives within 10 seconds if the player is connected. If the player is offline, it is kept and
arrives when they log in.

> [!NOTE]
> Repeating `d` for someone who already has the item adds durability to the same item, and repeating `e`
> adds time. Repeating `u` creates a duplicate item in the inventory: use it only once per player.

The emulator does not give Cash by item, nor box keys: for those the command replies that the item cannot
be given by command, instead of saying it was delivered.

## caixas

```
/remote caixas
/remote caixas Fulano
```

`caixas` means boxes. Without a nickname, it shows your own count. Only the boxes with a Gold weapon have
a guarantee: the Gold weapon is guaranteed on box 1000 of the same kind, and the count goes back to zero
when it drops. The other boxes have no count.

## premios

```
/remote premios m249
/remote premios random_box_30
```

`premios` means prizes. It finds the box by its Portuguese name or its internal name and lists the prizes
from the rarest to the most common, with the chance of each one, computed from the weights the emulator's
draw uses. It works for every box.

Each box gives one prize from each group. Winning again a permanent weapon the player already owns adds
durability to that same weapon: no new weapon shows up in the inventory, and this usually looks as if
nothing dropped.

The table of all the boxes is in [WARBOX.md](../../WARBOX.md).

## chances

```
/remote chances random_box_30
/remote chances restaurar random_box_30
```

`chances` means odds. It shows the odds of each prize of a box, with the original weight and the current one,
and lets the staff adjust them. It is the command behind the **Box odds** screen of the panel: there you pick
the box, change the odds of a prize (the others of the group adjust in the same proportion) and press **Apply on the server**.

- The adjustment applies to the next draws, with no server restart.
- The emulator files do not change: the adjustment lives in `admin_chances.json`, next to the scripts, with who
  changed it and when. `chances restaurar box` puts the box back to what the game ships.
- The default is still the original game. Only admin accounts can use it.

## achievements

```
/remote findachievements dano
/remote giveachievement Fulano 51
```

`findachievements` finds the number of an achievement by its name, ignoring accents and capital letters,
and shows up to 12 at a time. `giveachievement` gives it by number. `@online` and `@all` work in place of
the nickname.

## online

```
/remote online
```

## kick and ban

```
/remote kick Fulano
/remote ban Fulano
```

With `kick` the player can log in again.

> [!WARNING]
> `ban` lasts about 10 years and there is no command to undo it: only by editing the database.

## king

```
/remote king
```

You become the owner of the room you are in.

## observer

```
/remote observer Fulano
```

You and the player have to be in the same room. Repeating the command undoes the switch.

## funmap

```
/remote funmap
/remote funmap 3
```

Without a number, it lists the PvE missions with the number of each one, in the order the command counts
them. With the number, it changes the mission of the room you are in. Use it before starting the match.

The missions change on the server from time to time, and the number of each one changes with them. In the
panel, the mission list is requested from the server at the moment you open the list.

## screen

```
/remote screen Fulano 1 1
```

The match has to be running, and the player has to be in your room. The two numbers are the scale of the
width and of the height.

> [!NOTE]
> This emulator only makes the request. It does not receive or store the image.

## What does not work in chat

The game chat does not decode the apostrophe or the quotation mark, and cuts whatever goes past 110
characters. That is why no command reply uses those characters or goes past that length. The tests check
both things in every reply.
