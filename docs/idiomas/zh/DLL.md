<!-- idiomas -->
<p align="right">
<a href="../../../dll/README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/DLL.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/DLL.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/DLL.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="DLL.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# dll

控制台：在游戏内部运行、在屏幕上绘制控制台和面板的 DLL。

| 文件夹或文件 | 说明 |
|---|---|
| `src/` | 源代码，每个主题一个文件。文件一览见 [ARQUITETURA.md](ARQUITETURA.md) |
| `dados/dados.txt` | 选择列表所用的物品、箱子和成就。由 `servidor/ferramentas/gerar_lista_de_itens.py` 生成 |
| `dados/painel.txt`、`dados/config.txt` | 默认面板和默认配置，与 DLL 创建的完全一致。由测试更新 |
| `terceiros/imgui/` | Dear ImGui 1.89.9，未作修改 |
| `testes/` | 模拟游戏的程序、测试脚本和截图检查 |
| `compilar.bat` | 编译旧版 V1 x86 客户端 |
| `compilar-dev20.bat` | 编译 DEV20 x64 客户端；接收游戏 workspace 路径 |
| `saida/` | 编译生成的内容。不进入仓库 |

## 编译和测试

需要 Visual Studio 的 C++ x86/x64 工具、MASM，以及用于生成 DEV20 数据的 Python 3。

```
compilar.bat                                  生成 saida\d3d9.dll
powershell -File testes\rodar_teste.ps1       编译，在游戏外运行并检查
```

测试检查的内容见 [TESTES.md](TESTES.md)。

## 如何修改版本号

两个目标各有唯一版本源：V1 使用 `src/versao.h`，DEV20 使用 `src/versao_dev20.h`。安装程序根据 PE 架构和 `Game.exe` 哈希选择 DLL；`instalador/alvos.json` 记录支持的 build 和包版本。修改目标时，请同步更新五种语言的 changelog、重新构建两个目标并生成通用安装包。

## 如何修改默认面板或默认配置

默认面板写在 `src/painel.cpp` 中，默认配置写在 `src/registro.cpp` 中。修改之后请运行测试：它会把新 DLL
创建的文件复制到 `dados/`。
