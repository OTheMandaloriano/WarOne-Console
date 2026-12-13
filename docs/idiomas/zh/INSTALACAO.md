<!-- idiomas -->
<p align="right">
<a href="../../INSTALACAO.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/INSTALACAO.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/INSTALACAO.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/INSTALACAO.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="INSTALACAO.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# 安装

本项目由两个部分组成，分别安装在不同的位置：

| 部分 | 由谁安装 | 安装位置 |
|---|---|---|
| 控制台（`d3d9.dll`） | 每位团队成员 | 自己的游戏文件夹 |
| 管理员命令 | 负责服务器的人，只需一次 | 服务器套件 |

通用安装包包含两个目标。安装程序根据 `Game.exe` 的架构和 SHA-256 选择对应版本：

| 控制台 | 游戏版本 | 架构 | 可执行文件目录 |
|---|---|---|---|
| V1 1.1.0 | `1.11700.452.21500` | x86 | `Bin32Release` |
| DEV20 2.0.0 | `1.22400.5519.45100` | x64 | `GameClient/Bin64` |

不在此矩阵中的 build 会被拒绝。要支持其他版本，必须验证该 build 的可执行文件和模块，并编译兼容 DLL。启动器显示的版本号或架构本身不足以证明兼容性；安装程序要求哈希已登记。

如果要使用两个版本，请分别对每个游戏目录运行安装程序。每个目录只能放置一个 D3D9 DLL。

没有新命令，控制台也能使用，但这时只能用模拟器原有的命令，而且回复是俄语。

## 控制台

### 使用安装程序

1. 下载该版本的安装包，并把整个文件夹解压出来。直接在压缩包里运行 `INSTALAR.bat` 是不行的：它需要
   放在旁边的那些文件。
2. 关闭游戏。
3. 双击 `INSTALAR.bat`。

安装程序会在解压目录的上层和常见游戏位置查找。如果找到多个，会让你选择；找不到时会打开文件夹选择窗口。随后显示检测到的目标，V1 x86 或 DEV20 x64。

写入之前，它会显示将要执行的操作并请你确认。安装程序使用葡萄牙语；下面是它的输出，回答时输入 `S`
（sim，即“是”）或 `Y`：

```
Console WarOne
Pasta do jogo: D:\Jogo\Bin32Release
Alvo detectado: Legado x86, Warface 1.11700.452.21500
Console WarOne 1.1.0, SHA-256 de Game.exe confirmado.

A instalação da versão 1.1.0 vai:
  copiar d3d9.dll (arquivo novo)
  copiar ConsoleWarOne\dados.txt (itens, caixas e conquistas das listas de escolha)
  copiar ConsoleWarOne\painel.txt (o painel padrão)
  copiar ConsoleWarOne\config.txt (a configuração padrão)

Instalar o console nesta pasta? Digite S e Enter para continuar, ou só Enter para desistir
```

| 选项 | 作用 |
|---|---|
| `INSTALAR.bat -Simular` | 模拟运行：显示将要执行的操作，不写入任何内容 |
| `INSTALAR.bat -Alvo Auto -Jogo "D:\游戏目录"` | 检测 `Game.exe` 的架构和 build |
| `INSTALAR.bat -Alvo Legado` | 选择 V1 x86，架构和哈希必须匹配 |
| `INSTALAR.bat -Alvo DEV20` | 选择 DEV20 x64，架构和模块哈希必须匹配 |
| `INSTALAR.bat -Jogo "D:\文件夹"` | 安装到指定的文件夹，不再查找 |
| `REMOVER.bat` | 卸载，并把游戏文件夹恢复原状 |
| `REMOVER.bat -Simular` | 显示将要删除的内容，不删除任何东西 |
| `REMOVER.bat -GuardarPainel` | 删除之前，把你的 `painel.txt` 保存到 `REMOVER.bat` 旁边 |

### 安装程序会检查什么

| 情况 | 它的处理 |
|---|---|
| 游戏正在运行 | 停止，并要求先关闭游戏。游戏运行时 Windows 不允许替换 DLL |
| 架构与所选目标不匹配 | 写入文件前停止 |
| `Game.exe` 的哈希未知 | 停止，不安装不兼容的 DLL |
| DEV20 模块哈希不匹配 | `CrySystem.dll`、`CryGame.dll` 或 `CryOnline.dll` 与验证过的版本不同时停止 |
| 已经有其他程序的 `d3d9.dll` | 保存到 `ConsoleWarOne\original`，卸载时还原 |
| 已经装有其他版本的控制台 | 替换 DLL 和数据 |
| 你编辑过 `painel.txt` 或 `config.txt` | 保留你的文件，并把新的默认文件放在旁边，名为 `painel.padrao.txt` 或 `config.padrao.txt`，方便对比 |
| 面板或配置是上一个版本的默认文件，没有编辑过 | 换成新版本的 |
| 没有写入权限 | 停止，并提示以管理员身份运行 |

### 手动安装，V1 x86

安装只是复制文件。把安装包里的以下内容复制到游戏可执行文件所在的文件夹（`Bin32Release`）：

```
arquivos\d3d9.dll            ->  Bin32Release\d3d9.dll
arquivos\ConsoleWarOne\      ->  Bin32Release\ConsoleWarOne\
```

卸载时，删除 `d3d9.dll` 和 `ConsoleWarOne` 文件夹即可。控制台不会在这个文件夹之外写入任何内容。

DEV20 x64 请把 `arquivos/dev20-x64` 中的文件复制到游戏的 `Bin64` 文件夹。安装包将两个 DLL 分开放置，也不包含 `imagens.bin`，图标库需要从本地游戏数据生成。

### 在服务器套件中

当游戏文件夹属于服务器套件时（往上两级的文件夹里有 `_scripts\GERAR-MANIFESTO.ps1` 和
`_scripts\EMPACOTAR.ps1`），安装程序会在这两个脚本中各加入一个带标记的代码块：

```powershell
# >>> Console WarOne: ferramenta da equipe, nunca vai para os jogadores
$forasDeSerie += 'd3d9.dll'
$pastasDeFora += 'ConsoleWarOne'
# <<< Console WarOne
```

这样，DLL 和控制台文件夹就永远不会进入启动器核对的文件清单，也不会进入客户端安装包。卸载时会去掉这个
代码块，并用 SHA-256 核对脚本已经恢复原样。

> [!WARNING]
> 如果你用别的方式制作玩家的安装包，请手动把 `d3d9.dll` 和 `ConsoleWarOne` 文件夹排除在外。控制台是
> 团队的工具。

## 管理员命令

服务器所在的机器需要 Python 3.8 或更高版本。在 `servidor` 文件夹中执行：

```
python instalar_ponte.py --kit "<服务器套件>"             模拟安装，不写入文件
python instalar_ponte.py --kit "<服务器套件>" --aplicar 安装并创建可恢复备份
python instalar_ponte.py --kit "<服务器套件>" --remover 模拟卸载
python instalar_ponte.py --kit "<服务器套件>" --remover --aplicar 撤销安装
python instalar_ponte.py --kit "D:\其他文件夹" ...
```

设置 `WARONE_LEGACY_KIT`，或在每条命令中传入 `--kit`。替换已安装版本时：
`--remover --aplicar`，再执行 `--aplicar`。

### 安装做了什么，全部在服务器套件内

| 步骤 | 文件 |
|---|---|
| 复制 5 个新文件 | `admin_ponte.lua` 放到 `Warface\Game\Scripts`；`admin_ponte.js`、`admin_ajuda.js`、`admin_nomes.js` 和 `admin_nomes.json` 放到 `IgEmulator\Masterserver\scripts` |
| 创建请求文件夹 | `Warface\Game\Scripts\admin_ponte` |
| 在游戏中启用脚本 | 在 `main.lua` 中增加一行 |
| 翻译并扩充命令 | `modules\admin_cmd.js`：回复改为葡萄牙语，新增 6 条命令，增加出错保护 |
| 翻译剩余的俄语 | 模拟器的 9 个文件，几乎都是注释或已停用的代码。不改变任何规则 |
| 让请求文件夹不进入玩家的安装包 | 在 `_scripts\GERAR-MANIFESTO.ps1` 和 `_scripts\EMPACOTAR.ps1` 中各加一个带标记的代码块（服务器套件有这两个脚本时） |

卸载会把每个文件恢复原样。如果有人在安装之后编辑过其中某个文件，卸载只撤销它自己写入的部分，并保留
那些编辑；而对于加入了新内容的 `main.lua` 和 `admin_cmd.js`，它会停下并给出提示。

### 安装或卸载之后

需要先重启 Masterserver，再重启专用服务器（专用服务器可能不会自己重新注册）：

```
powershell -File ferramentas\reiniciar_masterservers.ps1 -Kit "<kit>" -Aplicar
powershell -File ferramentas\reiniciar_servidores_de_partida.ps1 -Aplicar
```

这两个脚本都会用原来的参数重启每个进程，如果有游戏正在运行则拒绝执行。

## 控制台的配置

`ConsoleWarOne\config.txt` 文件在下次启动游戏时生效。

| 键 | 默认值 | 说明 |
|---|---|---|
| `tecla_abrir` | `aspas` | 打开和关闭控制台的按键。名称：`aspas`（Esc 下方的按键）、`F1` 到 `F12`、`insert`、`home`、`end`、`pause`、`delete`、`nenhuma`（无），或按键的编号 |
| `tecla_abrir_2` | `F1` | 默认第二个快捷键；设为 `nenhuma` 可关闭 |
| `aviso_segundos` | `5` | 游戏启动时，按键提示在屏幕顶部显示多少秒。设为 `0` 则不显示 |
| `escala` | `auto` | 文字大小：`auto`（根据屏幕高度）或 0.8 到 2.0 之间的数字 |
| `opacidade` | `0.94` | 窗口的不透明度，0.3 到 1 |
| `seta_do_mouse` | `auto` | `auto`：游戏显示 Windows 指针时使用 Windows 的指针，游戏隐藏指针时绘制控制台自己的指针。`console`：始终由控制台绘制。`sistema`：始终使用 Windows 的指针 |
| `aviso_de_memoria` | `1500` | commit 可用余量阈值（MB），不是物理 RAM 空闲量。新内存分配可能失败时提示。设为 `0` 则不提示 |
| `idioma` | `pt` | 界面语言：`pt`、`en`、`es`、`ru` 或 `zh`。也可以用窗口顶部带国旗的按钮切换，这时立即生效 |
| `imagens` | `sim` | 在面板列表中显示物品、箱子或成就的图片。`nao` 关闭。需要 `imagens.bin` 文件（见下文） |

## 列表的图片

`ConsoleWarOne` 文件夹中有 `imagens.bin` 文件时，鼠标移到列表的某一行上，面板就会显示该武器、物品、箱子或成就的
图片。没有这个文件，面板照常工作，只是没有图片。

图片属于游戏，所以安装包里没有这个文件：每个安装都要用游戏自己的文件生成一份。

```
python ferramentas\gerar_imagens.py GAMEDATA --saida "D:\Game\Bin32Release\ConsoleWarOne\imagens.bin"
```

- `GAMEDATA` 是游戏的 `GameData.pak`：一个普通的 `.zip` 或一个文件夹。DEV20 `1.22400.5519.45100` 中的文件是标准 ZIP，可直接使用。其他版本可能使用自定义加密 PAK；本脚本不会解密这种格式。
- 需要 Python 以及能写出 DXT5 的 Pillow 版本（已用 12.2 验证）。
- 文件约 19 MB：922 个物品中的 917 个、27 个箱子和 432 个成就。内存中只保留索引。鼠标经过时才读取图片，并且
  只保留最近的 12 张。
- 生成之后，在“面板”标签页点击 **重新加载**，或者重新打开游戏。
- `REMOVER.bat` 会把这个文件连同 `ConsoleWarOne` 文件夹一起删除。

## 如果出了问题

| 现象 | 检查什么 |
|---|---|
| 游戏启动时没有出现按键提示 | 游戏是用团队账号启动的吗？在其他账号上 DLL 会故意保持关闭。然后看看有没有 `ConsoleWarOne\registro.log`：如果没有，说明 DLL 没有被加载 |
| 控制台打开后提示无法识别游戏 | `Game.exe` 不是 `1.11700.452.21500` 版本 |
| 管理员命令没有回复 | 你是否在大厅中，并且使用的是管理员账号？新命令是否已经安装到服务器，服务器是否已经重启？ |
| `pausar` 回复说专用服务器没有确认 | 安装命令之后没有重启专用服务器 |
| 控制台打开时鼠标指针消失 | 在 `config.txt` 中写入 `seta_do_mouse = console`，并把情况连同 `registro.log` 一起反馈 |
| 游戏因内存错误自行关闭 | 检查电脑的内存。客户端是 32 位的，当 Windows 没有内存可分配时就会关闭 |

`registro.log` 在每次启动游戏时都会重写，记录控制台识别到了什么、哪些按键有效，以及由谁绘制鼠标指针。上一次的日志保存在 `registro.anterior.log` 中，每个文件上限为 256 KB。
