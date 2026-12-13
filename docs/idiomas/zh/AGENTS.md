<!-- idiomas -->
<p align="right">
<a href="../../../AGENTS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/AGENTS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/AGENTS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/AGENTS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="AGENTS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# 给 AI 代理和新成员的指南

改动任何东西之前，请先读这份文档。它说明这个项目是什么、每样东西在哪里、如何验证改动，以及哪些事
绝对不能做。

## 一句话介绍项目

为 Warface 私人服务器管理团队提供游戏内控制台和操作面板。仓库保留了 2015 年的旧版 x86 客户端
（`1.11700.452.21500`）和单独的 DEV20 x64 目标（`1.22400.5519.45100`），以及模拟器中的葡萄牙语管理员命令。

## 每样东西在哪里

| 你想改什么 | 去哪里 |
|---|---|
| 屏幕上显示的内容（标签页、控件、文字） | `dll/src/interface.cpp` |
| 按键、对游戏输入的拦截、鼠标指针 | `dll/src/entrada.cpp` |
| 与游戏的通信（变量、命令、回复） | `dll/src/motor.cpp`（旧版）、`dll/src/motor_dev20.cpp`（DEV20） |
| 默认面板和 `painel.txt` 的读取 | `dll/src/painel.cpp` |
| 默认配置和日志 | `dll/src/registro.cpp` |
| overlay 的账号门控 | 旧版：`dll/src/comum.h` 中的 `CONTAS_DA_EQUIPE`；DEV20：proxy 校验 build/hash，Masterserver 授权 `admin_cmd` |
| 控制台版本 | `dll/src/versao.h`（V1）、`dll/src/versao_dev20.h`（DEV20） |
| 支持的游戏 build 和包版本 | `instalador/alvos.json` |
| 命令的说明和示例 | 旧版：`servidor/emulador/scripts/admin_ajuda.js`；DEV20：`XmppServer/Masterserver/modules/admin_cmd.js` |
| 模拟器命令的回复 | 旧版：`servidor/instalar_ponte.py` 中的 `TROCAS_CMD`；DEV20：`XmppServer/Masterserver/modules/admin_cmd.js` |
| 对局用的新命令 | [SERVIDOR.md](SERVIDOR.md)，“如何添加对局用的命令”一节 |
| 物品、箱子和成就的列表 | 旧版：`servidor/ferramentas/gerar_lista_de_itens.py`；DEV20：`ferramentas/gerar_dados_dev20.py` |
| 控制台的安装和卸载 | `instalador/Instalar-Console.ps1` |

各部分之间如何衔接，见 [ARQUITETURA.md](ARQUITETURA.md)。

## 客户端目标

- `dll/compilar.bat` 构建 V1 x86。`dll/compilar-dev20.bat` 构建 DEV20 x64 并接收 workspace 路径；checkout 与 workspace 相邻时会自动检测。
- `ferramentas/empacotar.ps1` 构建 V1/DEV20 通用安装包；不会包含 PAK 或 `imagens.bin`。
- `proxy.cpp` 和 `motor.cpp` 仍只用于旧版。当前目标使用 `proxy_dev20.cpp`、`proxy64_thunks.asm` 和 `motor_dev20.cpp`。
- DEV20 的身份、哈希、映像大小、RVA 和已确认的槽位都在 `dll/src/dev20_build.h`。不要复制 x86 版本的地址。
- DEV20 面板数据从 `<workspace>/XmppServer/Masterserver/cache_json/items.json`、DEV20 XML 和 `Portuguese.pak` 生成；不要复用旧版的 `dll/dados/dados.txt`。
- 当前 dispatcher 是 `XmppServer/Masterserver/modules/admin_cmd.js`。`pausar` 和 `soltar` 需要经过验证的专用服务器桥接；桥接出现前不要称其可执行。

## 如何验证改动

```
powershell -File dll\testes\rodar_teste.ps1                   编译 DLL 并在游戏外测试
.\dll\compilar-dev20.bat "<workspace>"                     编译并打包 DEV20 x64 目标
powershell -File ferramentas\empacotar.ps1                    生成通用包及 SHA-256
powershell -File instalador\testes\testar_instalador.ps1      在假的游戏文件夹中安装和卸载
python servidor\testes\teste_instalador.py --kit "<kit>" 在服务器套件文件副本上测试
python servidor\testes\teste_ponte.py                         与专用服务器之间的桥接
python ferramentas\conferir.py                                个人数据、密钥和编码
python ferramentas\idiomas.py                                 译文没有落后于原文
```

它们都以 `RESULTADO: tudo certo` 这一行结束，否则会说明哪里没有通过。运行与你的改动有关的那些，而
`conferir.py` 每次都要运行。每项测试检查什么，以及如何在游戏内测试，见 [TESTES.md](TESTES.md)。

## 不容商量的规则

1. **仓库中不能有任何个人数据。** 人名、电脑的用户名、机器名、用户文件夹内的路径、电子邮箱。代码、
   注释、文档、图片和提交信息都适用。`conferir.py` 会查找这些内容。
2. **不能有任何密钥。** 密码、令牌、密钥、服务器地址。绝不要显示游戏的命令行和服务器套件中登录文件的
   内容：里面写着账号的密码。
3. **没有验证过的东西不算完成。** 说明测试了什么、在哪里测试的，以及哪些没有测试。游戏外的测试不等于
   游戏内的测试。
4. **控制台不修改任何游戏文件。** DLL 跟踪函数表，并替换保存在对象中的地址。不要写入游戏的代码。
5. **改动服务器套件只能这样做：先模拟运行，再做备份，卸载时恢复原有的内容。** 两个安装程序已经是这样
   做的：请保持这个顺序。
6. **忠于原版游戏。** 没有服务器负责人的明确要求，不要改动概率、价格和游戏规则。
7. **控制台属于团队。** `d3d9.dll` 和 `ConsoleWarOne` 文件夹永远不发给玩家。

## 写作

- 巴西葡萄牙语，**带重音符号**，处处如此：代码、注释、消息和原始文档。
- **不使用破折号和连接号。** 请用逗号、括号或冒号。
- 写清楚这是什么、有什么用。文档里不写施工日记：改了什么，写进 `CHANGELOG.md`。
- 用测量到的数字代替形容词。

## 五种语言的文档

每份文档的原文都是巴西葡萄牙语，留在原来的位置。英语、西班牙语、俄语和简体中文的译文位于
`docs/idiomas/`：

```
docs/idiomas/README.en.md, README.es.md, README.ru.md, README.zh.md    README
docs/idiomas/en/, es/, ru/, zh/                                         其余文档，四个文件夹中的文件名相同
```

- **改了一份文档，就在同一次提交中改全五份。** 过时的译文比没有译文更糟：每位读者都相信自己读到的
  内容。
- `python ferramentas\idiomas.py` 检查每份译文的结构是否与原文相同（标题、代码块、表格、列表），以及
  链接是否存在。加上 `--atualizar` 参数时，它会重写每份文档中的国旗行和 README 中的文档表格：这两部分
  不要手写。
- 像母语者那样写，而不是逐字翻译。关于破折号的规则在五种语言中都有效。
- 命令、文件和文件夹的名称不翻译。请解释它们的意思。
- `docs/ITENS.md` 和 `docs/WARBOX.md` 是生成的目录，游戏名称和数据保留葡萄牙语。`docs/idiomas/<语言>/` 中的本地化指南翻译操作说明并链接到完整列表；内部名称和 ID 不翻译。
- `.github/` 中的 issue 和 pull request 模板只有葡萄牙语：GitHub 只使用一份。
- **屏幕上的文字同样有五种语言。** DLL 在窗口中写出的所有文字都经过 `T("texto em português")`，并在
  `dll/src/idiomas.cpp` 的表格中有自己的一行，包含五个版本。表格中没有对应行的新文字，在其他语言下会
  显示为葡萄牙语。选择器的国旗在 `dll/src/bandeiras.h` 中，不要手工修改：它由
  `python ferramentas\gerar_bandeiras.py` 生成。

## 我们踩过的坑

| 坑 | 怎么办 |
|---|---|
| 在 bash 的 `heredoc` 中，反斜杠会丢失（`\n`、`\r`、`\\`、Windows 路径） | 用文件工具写入文件，或用 `chr(92)` 拼出反斜杠 |
| 含重音字符却没有 UTF-8 标记的 `.ps1` 文件 | Windows PowerShell 5.1 会把它当作 ANSI 读取，重音字符会变成乱码。`conferir.py --corrigir` 会补上标记 |
| 含重音字符的 `.bat` 文件 | `cmd` 会把它变成乱码。`.bat` 文件保持 ASCII：选用不带重音符号的词 |
| 服务器套件的脚本（`_scripts\*.ps1`）是 ASCII，没有标记，使用 CRLF | 加进去的任何内容都必须保持一致。安装程序是逐字节写入的 |
| 游戏聊天不会还原撇号和引号的编码 | 发往聊天的文本不使用这些符号，也不超过 110 个字符 |
| 界面库在应用缩放比例时，会把鼠标指针的大小向下取整 | 缩放比例小于 1 时大小变成零，指针就消失了。`interface.cpp` 固定了最小值；不要去掉它 |
| 标题字体在打开窗口之前压入，在打开窗口之后弹出 | 文字会变成实心方块。每个窗口有自己的字体栈 |
| Direct3D 函数表的副本只有 119 个公开条目 | 游戏在第一次呈现画面时崩溃。条目共有 320 个 |
| 专用服务器在同一台机器上运行时，游戏会询问 "There is already an application running" | 这是游戏自己的提问。回答“是” |
| 重启 Masterserver 之后，专用服务器可能不会重新注册 | 把专用服务器也重启 |
| 开发用的机器内存不多 | 有对局开着的时候，不要编译，也不要运行繁重的分析 |

## 不进入仓库的内容

- `dll/saida/`：编译生成的一切，包括 DLL。它随发布包发布。
- `pacotes/`：由 `ferramentas/empacotar.ps1` 生成的发布包。
- 游戏、模拟器或服务器套件的任何文件。

## 提交

标题格式为 `[类别] 描述`，用葡萄牙语书写，不带工具签名。类别和示例见
[CONTRIBUTING.md](CONTRIBUTING.md)。
