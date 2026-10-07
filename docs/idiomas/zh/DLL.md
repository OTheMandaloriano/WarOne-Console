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
| `compilar.bat` | 用已安装的 Visual Studio 编译 |
| `saida/` | 编译生成的内容。不进入仓库 |

## 编译和测试

需要 Visual Studio，带“使用 C++ 的桌面开发”工作负载和 32 位工具。

```
compilar.bat                                  生成 saida\d3d9.dll
powershell -File testes\rodar_teste.ps1       编译，在游戏外运行并检查
```

测试检查的内容见 [TESTES.md](TESTES.md)。

## 如何修改版本号

版本号只写在一处，即 `src/versao.h`，共两行（文本和数字）。它会显示在屏幕上、日志中和 `d3d9.dll` 文件的
属性里，安装程序和打包脚本就是从属性中读取它的。修改版本号时，请在根目录的 `CHANGELOG.md` 中增加一条
记录。

## 如何修改默认面板或默认配置

默认面板写在 `src/painel.cpp` 中，默认配置写在 `src/registro.cpp` 中。修改之后请运行测试：它会把新 DLL
创建的文件复制到 `dados/`。
