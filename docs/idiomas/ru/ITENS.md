<!-- idiomas -->
<p align="right">
<a href="../../ITENS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/ITENS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/ITENS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="ITENS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/ITENS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Руководство по каталогу предметов

Это руководство переведено. Полный сгенерированный каталог сохраняет названия и идентификаторы из португальских данных игры: [открыть полный список](../../ITENS.md).

## Выдать предмет

```text
/remote giveitem игрок предмет тип значение
```

| Тип | Выдача | Значение |
|---|---|---|
| `d` | Постоянный предмет с износом | `0` |
| `e` | Предмет на срок | Срок, например `12h`, `7d` или `1m` |
| `q` | Количество расходуемого предмета | Количество |
| `u` | Постоянный предмет без износа | `0`; выдавать игроку один раз |

Имя игрока и ID предмета должны совпадать с данными сервера. Команда `/remote item текст` ищет по локализованному или внутреннему имени и типу. Выдача может занять до 10 секунд; если игрок не в сети, предмет будет выдан после входа.
