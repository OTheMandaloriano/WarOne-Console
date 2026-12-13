<!-- idiomas -->
<p align="right">
<a href="../../ITENS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/ITENS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/ITENS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/ITENS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="ITENS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# 物品目录指南

本指南已翻译。生成的完整目录保留游戏葡萄牙语数据中的物品名称和 ID：[打开完整物品列表](../../ITENS.md)。

## 发送物品

```text
/remote giveitem 玩家 物品 类型 数值
```

| 类型 | 发放方式 | 数值 |
|---|---|---|
| `d` | 有耐久度的永久物品 | `0` |
| `e` | 限时物品 | 例如 `12h`、`7d` 或 `1m` |
| `q` | 消耗品数量 | 数量 |
| `u` | 无损耗的永久物品 | `0`；每位玩家只发放一次 |

玩家昵称和物品 ID 必须与服务器数据一致。使用 `/remote item 文本` 可按本地化名称、内部名称或类型搜索。发放最多可能需要 10 秒；玩家离线时，物品会在其上线后送达。
