<!-- idiomas -->
<p align="right">
<a href="../../ITENS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="ITENS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/ITENS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/ITENS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/ITENS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Item catalog guide

This guide is translated. The complete generated catalog contains item names and IDs as supplied by the Portuguese game data: [open the full item list](../../ITENS.md).

## Send an item

```text
/remote giveitem player item type value
```

| Type | Delivery | Value |
|---|---|---|
| `d` | Permanent item with durability | `0` |
| `e` | Item for a period | A duration such as `12h`, `7d`, or `1m` |
| `q` | Consumable quantity | The quantity |
| `u` | Permanent item without wear | `0`; use once per player |

The player name and item ID must match the server data. Use `/remote item text` to search by the localized name, internal name, or item type. Delivery can take up to 10 seconds; offline deliveries wait until the player joins.
