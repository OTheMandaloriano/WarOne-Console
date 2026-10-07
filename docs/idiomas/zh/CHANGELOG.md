<!-- idiomas -->
<p align="right">
<a href="../../../CHANGELOG.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/CHANGELOG.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/CHANGELOG.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/CHANGELOG.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="CHANGELOG.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# 更新日志

格式遵循 [Keep a Changelog](https://keepachangelog.com/zh-CN/1.1.0/)，版本号遵循
[语义化版本](https://semver.org/lang/zh-CN/)。

## [1.1.0] - 2026-10-06

在这个仓库中发布的第一个版本。它把控制台（DLL）和服务器上的管理员命令合在了一起，此前它们是两个独立的
项目。

### 新增

**控制台**

- 带有**可搜索选择列表**的面板：350 件武器、171 件装备、共 922 件物品、27 种箱子和 432 个成就都按名称
  选择。只需要输入玩家昵称和数值。
- **来自服务器的任务列表**，在打开列表时静默请求：聊天中不会出现任何内容。
- 面板中的 `entrega` 控件，它生成 `giveitem` 命令的四个字段，并自动给出商店出售该物品时使用的发放形式。
- 按钮命令行中花括号内的字段：`{apelido}` 用于输入，`{caixa:caixas}` 用于从现成的列表中选择，
  `{modo:a=Fácil,b=Difícil}` 用于从直接写在这里的选项中选择。
- DLL **只在团队账号上启用**。在其他任何账号以及专用服务器上，它只转发 Direct3D 调用：不绘制，不读取
  键盘，也不写入文件。
- 配置项 `seta_do_mouse`（`auto`、`console`、`sistema`）和 `aviso_segundos`。
- DLL 在文件属性中标明自己的身份（产品名 Console WarOne，并带有版本号）。

**服务器命令**

- `premios` 命令：任意箱子的奖品以及每件奖品的概率，根据抽奖所用的权重计算。
- 桥接的请求文件夹不进入文件清单，也不进入玩家的安装包。

**安装与工具**

- `INSTALAR.bat` 和 `REMOVER.bat`：双击即可安装和卸载。卸载之后，游戏文件夹与原来逐字节完全相同。
- 安装程序会保存其他程序的 `d3d9.dll` 并在卸载时还原，不替换编辑过的面板和配置，并且在游戏正在运行或
  游戏是 64 位时拒绝执行。
- 安装程序的测试（37 项检查）和仓库卫生检查。
- 五种语言的 README 和指南：葡萄牙语、英语、西班牙语、俄语和中文。
- 游戏内的测试脚本，运行期间游戏收不到键盘和鼠标输入。

### 变更

- 控制台在游戏文件夹中的所有文件都放在可执行文件旁边的同一个文件夹 `ConsoleWarOne` 里。以前它们是
  散放的。
- **按键提示**在游戏启动时出现在屏幕顶部，5 秒后**自动消失**。以前它一直留在屏幕上。
- 游戏的列表只在发生变化时才复制，而不是每一帧都复制。
- 两个安装程序都以带标记的代码块写入服务器套件的脚本，彼此互不依赖。

### 修复

- **控制台打开时鼠标指针消失。** 控制台绘制的指针，大小随界面的缩放比例变化，而库会把这个大小向下取整：
  屏幕高度低于 1000 像素时，缩放比例小于 1，大小就变成了零。指针被绘制出来，但没有大小。现在它不会
  小于正常尺寸，并且在大厅中显示的就是 Windows 自己的指针。
- 用来移动控制台指针的鼠标移动量没有送达：游戏从设备状态读取鼠标，而控制台只看了队列。Windows 指针被
  隐藏时，控制台的指针不会移动。
- 服务器发来新列表期间，面板中选好的任务会丢失。
- 服务器套件中账号 1 的登录文件用的是更换密码之前的旧密码，游戏会以“账号或密码错误”的提示关闭。
- 游戏文本中的连接号在列表里改成了连字符：面板的字体和聊天都没有这个符号。

### 安全

- `d3d9.dll` 和 `ConsoleWarOne` 文件夹已加入“永远不发给玩家”的清单，文件清单和客户端安装包中都是如此。
- 不会仅仅因为面板显示在屏幕上就向服务器发送命令：任务列表是在用户打开列表时才请求的。

### 已知问题

- 鼠标指针尚未在真实对局中验证。已在游戏内验证的是等效的情况，即通过模拟隐藏指针。
- 完整列表见 [README](../README.zh.md#limitations)。

## [1.0.0] - 2026-10-06

内部工作版本，未发布。

### 新增

- 显示在游戏画面上的控制台，用 Esc 下方的按键或 F1 打开，有四个标签页：Console、Painel、Variáveis 和
  Ajuda。
- 读取游戏控制台的 1749 个变量及其当前值，并标出 231 个受保护的变量。
- 通过控制台使用管理员命令，走的是与聊天相同的通道，服务器的回复显示在屏幕上。
- 由文本文件描述的面板，包含按钮、复选框、滑块、列表和文本框。
- 服务器上：`pausar` 和 `soltar`（与专用服务器之间的桥接），带有每条命令说明和示例的 `ajuda`，`item`，
  `caixas`，从俄语翻译过来的命令回复，以及物品、成就和任务的葡萄牙语名称。

[1.1.0]: https://github.com/OTheMandaloriano/WarOne-Console/releases/tag/v1.1.0
