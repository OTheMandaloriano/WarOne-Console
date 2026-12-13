<div align="center">

<a href="../../README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=26" alt="Português" title="Português" /></a>
&nbsp;
<a href="README.en.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=26" alt="English" title="English" /></a>
&nbsp;
<a href="README.es.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=26" alt="Español" title="Español" /></a>
&nbsp;
<a href="README.ru.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=26" alt="Русский" title="Русский" /></a>
&nbsp;
<a href="README.zh.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=26" alt="中文" title="中文" /></a>

# Console WarOne

**为 Warface 私人服务器管理团队打造的游戏内控制台与操作面板**

> **两个目标：**通用安装程序会检测 `Game.exe` build 并安装匹配的 DLL。V1 使用 x86，DEV20 使用 x64。若要两者都用，请分别安装到各自的游戏目录。详见 [DEV20](zh/DEV20.md) 和[安装](zh/INSTALACAO.md)。

[![C++](https://img.shields.io/badge/C%2B%2B-MSVC_x86_%2B_x64-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](../../dll/)
[![Dear ImGui](https://img.shields.io/badge/Dear_ImGui-1.89.9-1F6FEB?style=for-the-badge)](zh/NOTICE.md)
[![Direct3D 9](https://img.shields.io/badge/Direct3D-9-0078D6?style=for-the-badge&logo=windows11&logoColor=white)](zh/ARQUITETURA.md)
[![Node.js](https://img.shields.io/badge/Node.js-%E6%A8%A1%E6%8B%9F%E5%99%A8-339933?style=for-the-badge&logo=nodedotjs&logoColor=white)](../../servidor/)
[![Python](https://img.shields.io/badge/Python-%E5%B7%A5%E5%85%B7-3776AB?style=for-the-badge&logo=python&logoColor=white)](../../servidor/ferramentas/)
[![PowerShell](https://img.shields.io/badge/PowerShell-%E5%AE%89%E8%A3%85%E7%A8%8B%E5%BA%8F-5391FE?style=for-the-badge&logo=powershell&logoColor=white)](../../instalador/)

[![安装包](https://img.shields.io/badge/%E5%AE%89%E8%A3%85%E5%8C%85-2.0.0--rc.3-00D96A?style=flat-square)](zh/CHANGELOG.md)
[![游戏](https://img.shields.io/badge/%E6%B8%B8%E6%88%8F-V1_x86_%7C_DEV20_x64-F97316?style=flat-square)](#game-version)
[![平台](https://img.shields.io/badge/%E5%B9%B3%E5%8F%B0-Windows_10_%7C_11-0078D6?style=flat-square)](zh/INSTALACAO.md)
[![测试](https://img.shields.io/badge/%E6%B5%8B%E8%AF%95-DLL_%7C_%E5%AE%89%E8%A3%85%E7%A8%8B%E5%BA%8F_%7C_%E6%9C%8D%E5%8A%A1%E5%99%A8-22C55E?style=flat-square)](zh/TESTES.md)
[![语言](https://img.shields.io/badge/%E8%AF%AD%E8%A8%80-PT_%7C_EN_%7C_ES_%7C_RU_%7C_ZH-8B5CF6?style=flat-square)](./)
[![许可证](https://img.shields.io/badge/%E8%AE%B8%E5%8F%AF%E8%AF%81-MIT-EAB308?style=flat-square)](../../LICENSE)

<br>

<img src="../imagens/zh/painel.jpg" alt="Console WarOne 的 Painel（面板）标签页，显示在游戏大厅之上" width="900" />

</div>

---

Console WarOne 可通过设定按键或 F1 在受支持的 Warface build 上打开。它将用于查看变量和发送管理员命令的
**控制台**，与包含按钮、列表和滑块的**面板**结合起来，便于执行相同操作。

它由两个协同工作的部分组成：

| 部分 | 运行位置 | 说明 |
|---|---|---|
| **V1 控制台**（[dll/](../../dll/)） | 旧版 Warface x86 | `d3d9.dll` 1.1.0，对应 `1.11700.452.21500` |
| **DEV20 控制台**（[zh/DEV20.md](zh/DEV20.md)） | Warface DEV20 x64 | `d3d9.dll` 2.0.0，对应 `1.22400.5519.45100` |
| **命令**（[servidor/](../../servidor/)） | 模拟器和专用服务器中 | 管理员命令按服务器 build 区分，并提供帮助和示例 |

> [!NOTE]
> 控制台界面提供五种语言：用窗口顶部带国旗的按钮选择。命令的回复也会用所选语言显示。命令的帮助文字和
> 物品名称仍然是巴西葡萄牙语，命令名称也保持不变：`ajuda` 意为“帮助”，`pausar` 意为“暂停”，`soltar` 意为“放开”，`premios` 意为“奖品”。
> 指南则提供[五种语言](#docs)的版本。

**[截图](#screenshots) · [功能](#features) · [适用的游戏版本](#game-version) · [安装与卸载](#install) · [使用方法](#usage) · [谁可以使用](#access) · [已知限制](#limitations) · [目录结构](#layout) · [开发](#development) · [文档](#docs) · [后续计划](#roadmap)**

---

<a name="screenshots"></a>

<h2><img src="https://api.iconify.design/solar/gallery-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;截图</h2>

这些截图是由控制台自带的测试脚本在游戏内的大厅中拍摄的。

| 控制台：管理员命令 | 控制台：游戏变量 |
|---|---|
| <img src="../imagens/zh/console-administrador.jpg" alt="控制台：管理员命令" /> | <img src="../imagens/zh/console-variaveis.jpg" alt="控制台：游戏变量" /> |

| 面板 | 箱子概率 |
|---|---|
| <img src="../imagens/zh/painel.jpg" alt="面板" /> | <img src="../imagens/zh/painel-chances.jpg" alt="箱子概率" /> |

| 带图片的武器 | 另一把武器 |
|---|---|
| <img src="../imagens/zh/painel-arma-1.jpg" alt="带图片的武器" /> | <img src="../imagens/zh/painel-arma-2.jpg" alt="另一把武器" /> |

| 带图片的装备 | 另一件装备 |
|---|---|
| <img src="../imagens/zh/painel-equipamento-1.jpg" alt="带图片的装备" /> | <img src="../imagens/zh/painel-equipamento-2.jpg" alt="另一件装备" /> |

| 箱子 | 成就 |
|---|---|
| <img src="../imagens/zh/painel-caixa.jpg" alt="箱子" /> | <img src="../imagens/zh/painel-conquista.jpg" alt="成就" /> |

| 来自服务器的任务 | 切换语言 |
|---|---|
| <img src="../imagens/zh/painel-missoes.jpg" alt="来自服务器的任务" /> | <img src="../imagens/zh/idiomas.jpg" alt="切换语言" /> |

<details>
<summary><b>更多截图：设置、变量、帮助和启动提示</b></summary>

<br>

| 游戏设置 | 变量 |
|---|---|
| <img src="../imagens/zh/painel-ajustes.jpg" alt="游戏设置" /> | <img src="../imagens/zh/variaveis.jpg" alt="变量" /> |

<img src="../imagens/zh/ajuda.jpg" alt="帮助" width="900" />

按键提示在游戏启动时显示在屏幕顶部，5 秒后自动消失：

<img src="../imagens/zh/aviso-de-abertura.jpg" alt="屏幕顶部的按键提示" width="600" />

</details>

---

<a name="features"></a>

<h2><img src="https://api.iconify.design/solar/widget-5-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;功能</h2>

<table>
<tr>
<td width="50%" valign="top">

**控制台**

- 查看和修改游戏控制台的 **1749 个变量**：`cl_fov` 显示当前值，`cl_fov 80` 修改它
- Tab 键补全名称，上方向键重复已经输入过的内容
- 向服务器发送管理员命令：`pausar` 与在聊天中输入 `/remote pausar` 效果相同
- 直接在控制台中显示服务器的回复

</td>
<td width="50%" valign="top">

**面板**

- 按钮、复选框、滑块和列表都定义在一个由团队编辑的文本文件中
- **无需记忆内部名称**：350 件武器、171 件装备、27 种箱子和 432 个成就都可以在带搜索的列表中选择；
  任务列表来自服务器
- 只需要输入玩家昵称和数值（数量、期限）
- 发放物品时，把鼠标移到按钮上就能看到将要发送的完整命令
- 鼠标移到列表的某一行上，会显示该武器、物品、箱子或成就的图片
- 每个箱子的概率在面板的一个页面中调整，旁边显示原始数值，并有按钮恢复为游戏自带的设置

</td>
</tr>
<tr>
<td width="50%" valign="top">

**管理员命令**

- V1：17 条命令。DEV20：帮助中有 20 个规范名称和 5 个分派别名。
- `pausar` 和 `soltar` 可以让对局中的敌人停下和恢复行动
- `item` 按名称查找物品；`giveitem` 发放物品
- `premios` 显示任意箱子的奖品以及每件奖品的概率

</td>
<td width="50%" valign="top">

**低调且易于移除**

- 按键提示会自动消失；控制台关闭时不绘制任何内容
- 只在团队账号上启用；在其他任何账号上都保持关闭
- 双击即可安装或卸载，卸载后游戏文件夹与安装前逐字节完全相同
- 不修改任何游戏文件

</td>
</tr>
</table>

---

<a name="game-version"></a>

<h2><img src="https://api.iconify.design/solar/target-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;适用的游戏版本</h2>

| 目标 | 游戏 build | 架构 | 可执行文件目录 |
|---|---|---|---|
| V1 1.1.0 控制台 | `1.11700.452.21500` | x86 | `Bin32Release` |
| DEV20 2.0.0 控制台 | `1.22400.5519.45100` | x64 | `GameClient/Bin64` |

下表详细说明 V1。

### V1 旧版客户端详情

| | |
|---|---|
| **游戏** | Warface，2015 年在巴西发行的客户端 |
| **版本** | `1.11700.452.21500` |
| **可执行文件** | `Bin32Release\Game.exe`，32 位 |
| **服务器** | IgEmulator，模拟器和专用服务器位于同一台机器上 |

> [!IMPORTANT]
> 每个 DLL 都会先验证自身对应的游戏 build，再使用游戏地址。安装程序会检查 PE 架构和 `Game.exe` 的 SHA-256；未知 build 会在写入文件前被拒绝。

---

<a name="install"></a>

<h2><img src="https://api.iconify.design/solar/download-minimalistic-bold.svg?color=%2322C55E&width=26" align="top" /> &nbsp;安装与卸载</h2>

### 控制台：安装在每位团队成员的游戏中

1. 在 [Releases](https://github.com/OTheMandaloriano/WarOne-Console/releases) 下载该版本的安装包，并解压到
   任意文件夹。
2. 关闭游戏。
3. 双击 **`INSTALAR.bat`**（安装）。它会查找游戏文件夹（找不到时会弹出窗口让你选择），列出将要执行的操作
   并请你确认。

卸载时，双击 **`REMOVER.bat`**（卸载）。游戏文件夹会恢复到与安装前完全相同的状态。

安装程序会从所选游戏目录检测 V1 x86 或 DEV20 x64。要使用两种 build，请分别对每个游戏目录运行一次。也可以使用 `-Alvo Legado` 或 `-Alvo DEV20` 明确选择，但架构和哈希仍必须匹配。

> [!NOTE]
> 安装程序使用葡萄牙语。当它请求确认时，输入 `S`（sim，即“是”）或 `Y`，然后按 Enter。

命令行显式选择示例：

```text
INSTALAR.bat -Alvo Legado -Jogo "<Bin32Release 文件夹>"
INSTALAR.bat -Alvo DEV20 -Jogo "<Bin64 文件夹>"
```

进入游戏文件夹的只有以下内容。下例是 V1；DEV20 的基础目录为 `Bin64`：

```
Bin32Release\
  d3d9.dll                    控制台的 DLL
  ConsoleWarOne\
    dados.txt                 选择列表所用的物品、箱子和成就
    painel.txt                面板（可以编辑）
    config.txt                按键、大小、不透明度、鼠标指针（可以编辑）
    instalacao.json           安装记录，卸载时据此原样撤销
    registro.log              日志，由控制台在游戏启动时创建
```

### 命令：安装在服务器上

需要 Python 3。在 `servidor` 文件夹中执行：

```
python instalar_ponte.py --kit "<服务器套件>"             模拟运行，只显示将要发生的改动
python instalar_ponte.py --kit "<服务器套件>" --aplicar 正式安装并保存可恢复备份

设置 `WARONE_LEGACY_KIT` 或通过 `--kit` 指定服务器套件。
```

之后需要先重启 Masterserver，再重启专用服务器。

完整的步骤说明、手动安装方法以及每个安装程序所做的检查，见
[INSTALACAO.md](zh/INSTALACAO.md)。

---

<a name="usage"></a>

<h2><img src="https://api.iconify.design/solar/keyboard-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;使用方法</h2>

| 按键 | 作用 |
|---|---|
| Esc 下方的按键，或 F1 | 打开和关闭控制台 |
| Esc | 关闭 |
| Tab | 补全变量或命令的名称 |
| 上、下方向键 | 重复已经输入过的内容 |
| 控制台打开时按 Shift + Esc 下方的按键 | 输入该字符，而不是关闭控制台 |

在 **Console** 标签页中：

```
cl_fov                          显示变量的值
cl_fov 80                       修改变量
ajuda                           列出管理员命令
ajuda giveitem                  解释某一条命令并显示示例
pausar                          让你所在房间的对局中的敌人停下
item m249                       查找名称中包含该文字的物品
giveitem Fulano ar01_shop e 7d  把这件武器发给玩家 Fulano，期限 7 天
premios m249                    显示该箱子的奖品以及每件奖品的概率
```

在 **Painel** 标签页中，同样的操作都做成了按钮。面板是一个文本文件 `painel.txt`，用记事本即可编辑：
[PAINEL.md](zh/PAINEL.md) 说明了每一种控件。

全部管理员命令及示例见 [COMANDOS.md](zh/COMANDOS.md)。物品列表见 [docs/ITENS.md](../ITENS.md)，各种
箱子及每件奖品的概率见 [docs/WARBOX.md](../WARBOX.md)。这两份列表保留游戏中显示的葡萄牙语名称。

---

<a name="access"></a>

<h2><img src="https://api.iconify.design/solar/shield-keyhole-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;谁可以使用</h2>

控制台是管理团队的工具。有三道彼此独立的防线，防止它成为玩家的优势：

| 防线 | 工作方式 |
|---|---|
| **文件不对外分发** | 安装程序会把 `d3d9.dll` 和 `ConsoleWarOne` 文件夹加入排除清单，它们永远不会进入文件清单，也不会进入玩家的安装包 |
| **DLL 只在团队账号上启用** | 它会读取启动游戏时所用的账号。在账号 1 和 2 之外，它只转发 Direct3D 调用：不绘制、不读取键盘、不写入任何文件 |
| **最终由服务器决定** | 每一条管理员命令都由服务器根据当前登录的账号进行核对。非管理员账号会被断开连接，无论是否装有控制台 |

> [!WARNING]
> 第二道防线只是为了方便，并不是安全措施：懂技术的人可以修改 DLL。真正保护服务器的是第三道防线。
> 控制台不会给任何人服务器没有授予该账号的权限：游戏中受保护的变量依然受保护，团队以外的人发出的命令
> 依然会被拒绝。

详细说明以及文件泄露后的处理办法，见 [SECURITY.md](zh/SECURITY.md)。

---

<a name="limitations"></a>

<h2><img src="https://api.iconify.design/solar/danger-triangle-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;已知限制</h2>

| 限制 | 原因 |
|---|---|
| 仅支持 `instalador/alvos.json` 中的 build | 安装程序会校验架构和 SHA-256，并拒绝未知 build |
| 1749 个变量中有 231 个无法修改 | 它们是游戏的受保护变量：游戏只允许在开发模式下修改。控制台会给出提示，变量值保持不变 |
| `pausar` 和 `soltar` 要求模拟器和专用服务器在同一台机器上 | 两者之间通过文件通信 |
| 服务器帮助文本和原始物品名称保留葡萄牙语 | 物品与 Warbox 指南提供五种语言；界面和已翻译的回复使用所选语言 |
| `screen` 只发出请求 | 模拟器不会接收也不会保存图像 |
| `d3d9.dll` 没有数字签名 | 杀毒软件可能会对这个名称的 DLL 产生怀疑。它在文件属性中标明自己是 Console WarOne |
| 不能与文件夹中的另一个 `d3d9.dll` 共存 | 同一位置只能放一个。安装程序会保存原有的文件，并在卸载时还原 |
| 任务列表只有在大厅中才能获取 | 列表来自服务器，而在进入大厅之前账号尚未连接 |
| 列表的图片不随控制台提供 | 图片属于游戏：每个安装都要用 `ferramentas\gerar_imagens.py` 生成自己的 `imagens.bin`。没有这个文件，面板照常工作，只是没有图片 |

---

<a name="layout"></a>

<h2><img src="https://api.iconify.design/solar/folder-with-files-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;目录结构</h2>

```
INSTALAR.bat, REMOVER.bat   在游戏文件夹中安装和卸载控制台
dll/                        控制台：在游戏内运行的 DLL
  src/                      源代码（每个主题一个文件：窗口与鼠标、游戏、面板、界面）
  dados/                    放入游戏文件夹的内容：列表、默认面板和默认配置
  terceiros/imgui/          Dear ImGui 1.89.9，未作修改
  testes/                   模拟游戏的程序，以及为每个标签页拍照的脚本
compilar.bat              编译 V1 x86 客户端
  compilar-dev20.bat        编译 DEV20 x64 客户端
compilar-dev20.bat        编译 DEV20 x64 客户端
servidor/                   管理员命令
  emulador/scripts/         模拟器的新增文件（帮助、名称、桥接）
  jogo/Scripts/             在专用服务器内运行的脚本
  instalar_ponte.py         在服务器套件中安装和卸载，并保存备份
  ferramentas/              生成列表和指南，重启服务器
  testes/                   离线测试，不需要游戏和服务器
instalador/                 通用安装程序、目标清单 alvos.json 和安装测试
ferramentas/                仓库卫生检查、译文检查和发布包的打包脚本
docs/                       使用指南、架构、测试和截图
  idiomas/                  README 和指南的英语、西班牙语、俄语和中文版本
```

文件夹和文件的名称是葡萄牙语：`servidor` 是服务器，`instalador` 是安装程序，`ferramentas` 是工具，
`testes` 是测试，`dados` 是数据，`terceiros` 是第三方，`idiomas` 是语言。

---

<a name="development"></a>

<h2><img src="https://api.iconify.design/solar/code-square-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;开发</h2>

需要 Visual Studio 的 C++ x86/x64 工具、MASM，以及用于生成 DEV20 数据的 Python 3。

```
dll\compilar.bat                                         构建 V1 x86 目标
dll\compilar-dev20.bat "<workspace>"                    构建 DEV20 x64 目标
dll\compilar-dev20.bat "<workspace>"                    构建 DEV20 x64 目标
powershell -File dll\testes\rodar_teste.ps1              编译并在游戏外测试
powershell -File instalador\testes\testar_instalador.ps1 在模拟的游戏文件夹中测试安装和卸载
python servidor\testes\teste_instalador.py --kit "<kit>" 在套件副本上测试命令
python ferramentas\conferir.py                           检查个人数据、密钥和编码问题
python ferramentas\idiomas.py                            检查译文是否跟上原文
powershell -File ferramentas\empacotar.ps1               生成通用安装包和 SHA-256
```

| 文档 | 用途 |
|---|---|
| [ARQUITETURA.md](zh/ARQUITETURA.md) | 控制台如何进入游戏，命令如何到达专用服务器 |
| [TESTES.md](zh/TESTES.md) | 每项测试检查什么，以及哪些内容已在游戏内验证 |
| [AGENTS.md](zh/AGENTS.md) | 面向 AI 代理和新成员的仓库规则 |
| [CONTRIBUTING.md](zh/CONTRIBUTING.md) | 如何提交改动以及如何编写提交说明 |
| [CHANGELOG.md](zh/CHANGELOG.md) | 每个版本的变更内容 |

---

<a name="docs"></a>

<h2><img src="https://api.iconify.design/solar/book-2-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;文档</h2>

每份文档都有五种语言的版本。原文是葡萄牙语的那一份。

<!-- documentos -->
| 文档 | <img src="https://api.iconify.design/flag/br-4x3.svg?width=20" alt="Português" title="Português" /> | <img src="https://api.iconify.design/flag/us-4x3.svg?width=20" alt="English" title="English" /> | <img src="https://api.iconify.design/flag/es-4x3.svg?width=20" alt="Español" title="Español" /> | <img src="https://api.iconify.design/flag/ru-4x3.svg?width=20" alt="Русский" title="Русский" /> | <img src="https://api.iconify.design/flag/cn-4x3.svg?width=20" alt="中文" title="中文" /> |
|---|:-:|:-:|:-:|:-:|:-:|
| 安装 | [pt](../INSTALACAO.md) | [en](en/INSTALACAO.md) | [es](es/INSTALACAO.md) | [ru](ru/INSTALACAO.md) | [zh](zh/INSTALACAO.md) |
| 面板 | [pt](../PAINEL.md) | [en](en/PAINEL.md) | [es](es/PAINEL.md) | [ru](ru/PAINEL.md) | [zh](zh/PAINEL.md) |
| 管理员命令 | [pt](../COMANDOS.md) | [en](en/COMANDOS.md) | [es](es/COMANDOS.md) | [ru](ru/COMANDOS.md) | [zh](zh/COMANDOS.md) |
| 架构 | [pt](../ARQUITETURA.md) | [en](en/ARQUITETURA.md) | [es](es/ARQUITETURA.md) | [ru](ru/ARQUITETURA.md) | [zh](zh/ARQUITETURA.md) |
| 测试 | [pt](../TESTES.md) | [en](en/TESTES.md) | [es](es/TESTES.md) | [ru](ru/TESTES.md) | [zh](zh/TESTES.md) |
| 现状与后续计划 | [pt](../ESTADO.md) | [en](en/ESTADO.md) | [es](es/ESTADO.md) | [ru](ru/ESTADO.md) | [zh](zh/ESTADO.md) |
| 安全 | [pt](../../.github/SECURITY.md) | [en](en/SECURITY.md) | [es](es/SECURITY.md) | [ru](ru/SECURITY.md) | [zh](zh/SECURITY.md) |
| 如何贡献 | [pt](../../.github/CONTRIBUTING.md) | [en](en/CONTRIBUTING.md) | [es](es/CONTRIBUTING.md) | [ru](ru/CONTRIBUTING.md) | [zh](zh/CONTRIBUTING.md) |
| 行为准则 | [pt](../../.github/CODE_OF_CONDUCT.md) | [en](en/CODE_OF_CONDUCT.md) | [es](es/CODE_OF_CONDUCT.md) | [ru](ru/CODE_OF_CONDUCT.md) | [zh](zh/CODE_OF_CONDUCT.md) |
| MIT 许可证 | [pt](../LICENCA.md) | [en](en/LICENCA.md) | [es](es/LICENCA.md) | [ru](ru/LICENCA.md) | [zh](zh/LICENCA.md) |
| 更新日志 | [pt](../../CHANGELOG.md) | [en](en/CHANGELOG.md) | [es](es/CHANGELOG.md) | [ru](ru/CHANGELOG.md) | [zh](zh/CHANGELOG.md) |
| 第三方声明 | [pt](../../NOTICE.md) | [en](en/NOTICE.md) | [es](es/NOTICE.md) | [ru](ru/NOTICE.md) | [zh](zh/NOTICE.md) |
| AI 代理指南 | [pt](../../AGENTS.md) | [en](en/AGENTS.md) | [es](es/AGENTS.md) | [ru](ru/AGENTS.md) | [zh](zh/AGENTS.md) |
| dll 文件夹 | [pt](../../dll/README.md) | [en](en/DLL.md) | [es](es/DLL.md) | [ru](ru/DLL.md) | [zh](zh/DLL.md) |
| servidor 文件夹 | [pt](../../servidor/README.md) | [en](en/SERVIDOR.md) | [es](es/SERVIDOR.md) | [ru](ru/SERVIDOR.md) | [zh](zh/SERVIDOR.md) |
| 物品目录（指南已翻译，目录中的游戏名称保留葡萄牙语） | [pt](../ITENS.md) | [en](en/ITENS.md) | [es](es/ITENS.md) | [ru](ru/ITENS.md) | [zh](zh/ITENS.md) |
| 箱子与概率（指南已翻译，目录中的游戏名称保留葡萄牙语） | [pt](../WARBOX.md) | [en](en/WARBOX.md) | [es](es/WARBOX.md) | [ru](ru/WARBOX.md) | [zh](zh/WARBOX.md) |
<!-- /documentos -->

---

<a name="roadmap"></a>

<h2><img src="https://api.iconify.design/solar/map-arrow-right-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;后续计划</h2>

| 内容 | 状态 |
|---|---|
| 在面板中选择任务并开始，包含合作任务和每个任务的图片 | 计划中 |
| 按玩家、按活动和按发放活动移除物品 | 计划中 |
| 供团队使用的测试功能（不受伤害、完成任务） | 研究中 |

每一项的细节，以及其他还缺的内容，见[现状与后续计划](zh/ESTADO.md)。

---

<a name="license"></a>

<h2><img src="https://api.iconify.design/solar/document-text-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;许可证与致谢</h2>

WarOne 代码采用 MIT 许可证。请阅读[中文摘要](zh/LICENCA.md)和 [LICENSE](../../LICENSE) 中的正式法律文本。
界面使用 [Dear ImGui](https://github.com/ocornut/imgui)，同样采用 MIT 许可证。游戏、模拟器以及取自游戏文本的名称
归各自所有者所有，归属信息见 [NOTICE.md](zh/NOTICE.md)。
