<!-- idiomas -->
<p align="right">
<a href="../../PAINEL.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/PAINEL.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/PAINEL.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/PAINEL.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="PAINEL.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# 面板

**Painel**（面板）标签页是根据一个文本文件生成的：`ConsoleWarOne\painel.txt`，位于游戏可执行文件所在的
文件夹。用记事本编辑并保存，然后在 Painel 标签页中点击 **Recarregar**（重新加载）即可，不需要关闭
游戏。

默认面板见 [dll/dados/painel.txt](../../../dll/dados/painel.txt)。

<img src="../../imagens/zh/painel.jpg" alt="Painel 标签页" width="900" />

## 文件的写法

每一行变成一个控件。一行中的各个部分用竖线（`|`）分隔。以 `#` 开头的行是注释。关键字是葡萄牙语，
必须按下表原样书写。

| 行 | 变成什么 |
|---|---|
| `[标题]` | 开始一组控件 |
| `botao \| 标签 \| 命令行 \| 提示` | 执行该命令行的按钮 |
| `entrega \| 标签 \| 列表` | 向玩家发放物品。列表为 `armas`、`equipamentos` 或 `itens` |
| `caixa \| 标签 \| 变量 \| 关闭值 \| 开启值` | 复选框。两个值就是写入变量的内容 |
| `barra \| 标签 \| 变量 \| 最小值 \| 最大值 \| 步长` | 滑块 |
| `lista \| 标签 \| 变量 \| 名称=值 \| 名称=值 ...` | 某个变量的选择列表 |
| `texto \| 标签 \| 变量` | 用来输入值的文本框 |
| `nota \| 任意文字` | 一行文字 |

一行的最后一部分如果有多余，就是鼠标悬停时显示的提示。

以 `/remote` 开头的命令行会发往服务器，和在聊天中输入一样。其他命令行发往游戏的控制台。

## 按钮的字段

命令行中花括号里的内容，会变成发送之前需要填写的字段：

| 命令行中的写法 | 变成什么 | 示例 |
|---|---|---|
| `{apelido}` | 一个输入框。花括号里的名称就是输入框中显示的提示 | `/remote kick {apelido}` |
| `{caixa:caixas}` | 带搜索的选择列表，内容取自现成的列表 | `/remote premios {caixa:caixas}` |
| `{prazo:1d=1 dia,7d=7 dias}` | 选择列表，选项直接写在这里，格式为 值=名称 | `/remote giveitem {apelido} booster_03 e {prazo:1d=1 dia,7d=7 dias,1m=1 mês}` |

现成的列表：

| 列表 | 内容 | 数量 |
|---|---|---|
| `armas` | 武器，按游戏中的名称显示 | 350 |
| `equipamentos` | 头盔、防弹衣、手套、鞋和套装 | 171 |
| `itens` | 所有可以用命令发放的物品 | 922 |
| `caixas` | 商店中出售的箱子，附带概率摘要 | 27 |
| `conquistas` | 成就，按名称显示 | 432 |
| `missoes` | 服务器当前拥有的 PvE 任务 | 来自服务器 |

列表打开后，输入名称的一部分即可筛选。不需要重音符号，也不区分大小写；输入两个词时，会同时按两个词
筛选。

<img src="../../imagens/zh/painel-equipamento-1.jpg" alt="按 colete（防弹衣）一词筛选的装备列表" width="900" />

任务列表是在你打开列表时向服务器请求的，不会在聊天中写入任何内容。只有游戏处于大厅并且使用管理员账号时，
列表才会返回。

<img src="../../imagens/zh/painel-missoes.jpg" alt="任务列表" width="900" />

## 发放物品

`entrega` 行会自动生成 `giveitem` 命令的四个字段：昵称、物品、形式和值。

```
entrega | Entregar arma | armas
```

选择物品后，形式会自动填成游戏商店出售该物品时使用的形式。只有形式需要值的时候，才会要求填写值：

| 形式 | 玩家得到什么 | 值 |
|---|---|---|
| 永久，有磨损 | 永久拥有该物品，使用时会磨损，可在维修处修理 | 没有 |
| 永久，无磨损 | 永久拥有该物品 | 没有 |
| 限时 | 在一段时间内拥有该物品 | `12h`、`7d` 或 `1m` |
| 数量 | 若干个消耗型物品 | 数字 |

把鼠标移到 **Entregar**（发放）按钮上，可以看到将要发送的命令行。

## 变量控件

`caixa`、`barra`、`lista` 和 `texto` 会显示变量在游戏中的当前值，你一动控件，变量就随之改变。变量的
名称显示在旁边。

<img src="../../imagens/zh/painel-ajustes.jpg" alt="变量的滑块、复选框和列表" width="900" />

受保护的变量游戏不允许修改：面板会把对应的控件显示为灰色。**Variáveis**（变量）标签页列出全部变量，
并标明哪些是受保护的。

## 示例

一个把同一件武器发给所有在线玩家、期限一天的按钮：

```
botao | Tavor para todos por 1 dia | /remote giveitem @online ar01_shop e 1d
```

一个要求填写昵称和数量的按钮：

```
botao | Dar moedas de ressurreição | /remote giveitem {apelido} coin_01 q {quantidade}
```

一组画面设置：

```
[Imagem]
barra | Campo de visão | cl_fov | 50 | 100 | 1
caixa | Sincronia vertical | r_VSync | 0 | 1
lista | Qualidade geral | sys_spec | Baixa=1 | Média=2 | Alta=3 | Muito alta=4
```

## 某一行写错时

面板照样可以打开。它看不懂的那一行会以红色显示在标签页顶部，并附上该行在文件中的行号，面板的其余部分
正常工作。

## 更新

安装程序不会替换你编辑过的面板。它会把新版本的默认面板放在旁边，名为 `painel.padrao.txt`，你可以从中
复制需要的内容。从未编辑过的面板会被换成新版本的。
