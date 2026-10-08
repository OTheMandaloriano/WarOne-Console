<!-- idiomas -->
<p align="right">
<a href="../../COMANDOS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/COMANDOS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/COMANDOS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/COMANDOS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="COMANDOS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# 管理员命令

一共 17 条命令。有三种使用方式，效果相同：

| 位置 | 写法 |
|---|---|
| 游戏聊天中 | `/remote pausar` |
| Console 标签页中 | `pausar` 或 `/remote pausar` |
| Painel 标签页中 | 点击对应的按钮 |

只有服务器的管理员账号（登录号 1 和 2）可以使用。其他账号一旦尝试，就会被服务器断开连接。

在游戏中，`/remote ajuda` 列出全部命令，`/remote ajuda 名称` 解释其中一条并给出示例。命令的名称和回复
都是葡萄牙语。

<img src="../../imagens/zh/console-administrador.jpg" alt="Console 标签页中的命令列表" width="900" />

## 概览

| 命令 | 写法 | 作用 |
|---|---|---|
| [`ajuda`](#ajuda) | `/remote ajuda [命令]` | 列出全部命令，或解释其中一条 |
| [`pausar`](#pausar-和-soltar) | `/remote pausar` | 让你所在房间的对局中的敌人停下 |
| [`soltar`](#pausar-和-soltar) | `/remote soltar` | 放开被暂停的敌人 |
| [`item`](#item) | `/remote item 文字` | 按名称查找物品，并显示如何发放 |
| [`giveitem`](#giveitem) | `/remote giveitem 昵称 物品 类型 值` | 向玩家发放物品 |
| [`caixas`](#caixas) | `/remote caixas [昵称]` | 显示某位玩家的箱子保底计数 |
| [`premios`](#premios) | `/remote premios 箱子` | 显示某种箱子的奖品以及每件奖品的概率 |
| [`chances`](#chances) | `/remote chances 箱子` | 显示并调整箱子中每个奖品的概率 |
| [`findachievements`](#成就) | `/remote findachievements 文字` | 列出名称中包含该文字的成就的编号和名称 |
| [`giveachievement`](#成就) | `/remote giveachievement 昵称 编号` | 发放成就 |
| [`online`](#online) | `/remote online` | 显示有多少玩家在线 |
| [`kick`](#kick-和-ban) | `/remote kick 昵称` | 把玩家从服务器断开 |
| [`ban`](#kick-和-ban) | `/remote ban 昵称` | 封禁玩家的账号并断开连接 |
| [`king`](#king) | `/remote king` | 把房间的控制权交给你 |
| [`observer`](#observer) | `/remote observer 昵称` | 让你房间里的某位玩家在玩家和观察者之间切换 |
| [`funmap`](#funmap) | `/remote funmap [编号]` | 列出 PvE 任务，或更换你房间的任务 |
| [`screen`](#screen) | `/remote screen 昵称 宽度比例 高度比例` | 请求某位玩家的两张屏幕截图 |

`ajuda` 也可以写成 `help` 或 `comandos`，`item` 可以写成 `itens`，`caixas` 可以写成 `caixa`，`premios`
可以写成 `premio`。

## ajuda

```
/remote ajuda
/remote ajuda giveitem
```

不带参数时，列出全部 17 条命令，每条一行。带上某条命令的名称时，只解释那一条，并给出可以直接使用的
示例，其中已经填好你的昵称。

## pausar 和 soltar

```
/remote pausar
/remote soltar
```

你必须在房间里，并且对局正在进行。敌人会停在原地，直到执行 `soltar`。对局结束或加载另一个任务时，
它们会自动恢复：暂停只对发出请求的那一局有效。

专用服务器确认之后才会出现回复。如果它在 3 秒内没有确认，回复就是 `[Sem resposta]`（无回复）：几乎
都是因为安装之后没有重启专用服务器。

## item

```
/remote item gold
/remote item m249 para
/remote item colete
```

同时在葡萄牙语名称和内部名称中查找，不区分重音符号和大小写。每一行给出内部名称、游戏中的名称、物品
类别和发放形式。每次最多显示 8 条：结果太多时，多输入几个字母或再加一个词。

在面板中不需要这条命令：选择列表本身就按名称查找。

## giveitem

```
/remote giveitem 昵称 物品 类型 值
```

始终是四个部分。

| 部分 | 填什么 |
|---|---|
| `昵称` | 玩家的昵称。`@online` 发给所有在线的人，`@all` 发给所有账号 |
| `物品` | 物品的内部名称。查找方法：`/remote item 文字`，或查看 [ITENS.md](../../ITENS.md) 中的列表 |
| `类型` 和 `值` | 发放的形式，见下表 |

| 类型 | 玩家得到什么 | 值 |
|---|---|---|
| `d` | 永久物品，有磨损：使用时会磨损，可在维修处修理 | `0` |
| `u` | 永久物品，无磨损 | `0` |
| `e` | 限时物品 | `12h`、`7d` 或 `1m`（小时、天、月） |
| `q` | 若干个消耗型物品 | 数量 |

```
/remote giveitem Fulano mg07_gold01_shop d 0            永久的 M249 Para Gold
/remote giveitem Fulano ar01_shop e 7d                  Tavor TAR-21，期限 7 天
/remote giveitem Fulano coin_01 q 5                     5 枚复活币
/remote giveitem Fulano exp_item_01 q 5000              5000 点经验
/remote giveitem @online game_money_item_01 q 10000     给所有在线的人 10000 GP
```

玩家在线时，物品在 10 秒内到达。玩家不在线时，物品会先保存下来，等他上线时到达。

> [!NOTE]
> 对已经拥有该物品的玩家再次使用 `d`，会给同一件物品增加耐久度；再次使用 `e` 会延长期限。再次使用 `u`
> 会在仓库中产生一件重复的物品：每位玩家只用一次。

模拟器不能通过物品发放 Cash，也不能发放箱子钥匙：对于这些物品，命令会回复该物品不能通过命令发放，
而不是声称已经发放。

## caixas

```
/remote caixas
/remote caixas Fulano
```

不带昵称时，显示你自己的计数。只有含 Gold 武器的箱子才有保底：Gold 武器保证在同一种箱子的第 1000 个
开出，开出之后计数归零。其他箱子没有计数。

## premios

```
/remote premios m249
/remote premios random_box_30
```

按葡萄牙语名称或内部名称查找箱子，并从最稀有到最常见列出奖品以及每件奖品的概率，概率根据模拟器抽奖
所用的权重计算。适用于所有箱子。

每个箱子从每一组中各给出一件奖品。再次抽到玩家已经拥有的永久武器时，只会给同一件武器增加耐久度：
仓库中不会出现新武器，所以常常让人觉得什么都没开出来。

所有箱子的表格见 [WARBOX.md](../../WARBOX.md)。

## chances

```
/remote chances random_box_30
/remote chances restaurar random_box_30
```

`chances` 意为“概率”。它显示箱子中每个奖品的概率，包括原始权重和当前权重，并让团队进行调整。面板的
**箱子概率**页面使用的就是这个命令：在那里选择箱子，修改某个奖品的概率（同组的其他奖品按相同比例调整），
然后点击**应用到服务器**。

- 调整对之后的抽取生效，无需重启服务器。
- 模拟器的文件不会改动：调整保存在脚本旁边的 `admin_chances.json` 中，并记录是谁在什么时候修改的。
  `chances restaurar 箱子` 会把箱子恢复为游戏自带的设置。
- 默认值仍然是原版游戏的数值。只有管理员账号可以使用。

## 成就

```
/remote findachievements dano
/remote giveachievement Fulano 51
```

`findachievements` 按名称查找成就的编号，不区分重音符号和大小写，每次最多显示 12 条。
`giveachievement` 按编号发放。昵称的位置也可以写 `@online` 和 `@all`。

## online

```
/remote online
```

## kick 和 ban

```
/remote kick Fulano
/remote ban Fulano
```

使用 `kick` 之后，玩家可以重新进入。

> [!WARNING]
> `ban` 的时长约为 10 年，并且没有撤销的命令：只能直接修改数据库。

## king

```
/remote king
```

你会成为所在房间的房主。

## observer

```
/remote observer Fulano
```

你和该玩家必须在同一个房间里。再执行一次命令即可撤销切换。

## funmap

```
/remote funmap
/remote funmap 3
```

不带编号时，列出 PvE 任务以及每个任务的编号，顺序与命令计数的顺序一致。带上编号时，更换你所在房间的
任务。请在开始对局之前使用。

服务器上的任务会不时更换，每个任务的编号也随之变化。在面板中，任务列表是在你打开列表的那一刻向服务器
请求的。

## screen

```
/remote screen Fulano 1 1
```

对局必须正在进行，并且该玩家必须在你的房间里。两个数字分别是宽度和高度的比例。

> [!NOTE]
> 这个模拟器只发出请求。它不会接收也不会保存图像。

## 聊天中不能用的内容

游戏聊天不会还原撇号和引号的编码，并且会截断超过 110 个字符的内容。因此，命令的任何回复都不使用这些
符号，也不超过这个长度。测试会对所有回复检查这两点。
