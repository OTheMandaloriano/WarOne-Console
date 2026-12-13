<!-- idiomas -->
<p align="right">
<a href="../../../NOTICE.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/NOTICE.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/NOTICE.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/NOTICE.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="NOTICE.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# 第三方声明

本仓库中的代码属于 WarOne 项目，以 MIT 许可证发布（见 [LICENSE](../../../LICENSE) 文件）。它使用并提及了
以下第三方材料。

## Dear ImGui

控制台的界面使用 [Dear ImGui](https://github.com/ocornut/imgui) 1.89.9 版绘制，作者为 Omar Cornut 和各位
贡献者，采用 MIT 许可证。文件位于 `dll/terceiros/imgui`，未作修改，原始许可证见
`dll/terceiros/imgui/LICENSE.txt`。

## 字体

控制台不分发任何字体。它从用户电脑的 Windows 字体文件夹加载 Segoe UI 和 Consolas；这两种字体属于
Microsoft，系统已经自带。如果找不到，就使用 Dear ImGui 内置的字体。

## 图标和国旗

仓库的 `dll/terceiros/` 中有三份供控制台下一个版本使用的材料。1.1.0 版的 DLL 没有使用其中任何一份。

| 材料 | 版本 | 许可证 | 位置 |
|---|---|---|---|
| [Font Awesome Free](https://fontawesome.com), Solid 图标字体 | 6.7.2 | 字体采用 SIL OFL 1.1，图标采用 CC BY 4.0 | `dll/terceiros/fontawesome/` |
| [IconFontCppHeaders](https://github.com/juliettef/IconFontCppHeaders), 图标的码位 | commit `8a381189ecfe` | zlib | `dll/terceiros/iconfontcppheaders/` |
| [flag-icons](https://github.com/lipis/flag-icons), 五面国旗 | 7.5.0 | MIT | `dll/terceiros/flag-icons/` |

## 游戏和模拟器

本仓库中没有任何游戏文件或模拟器文件。

- **Warface** 属于 Crytek 及其发行商。控制台是为私人服务器的管理团队制作的，针对 2015 年的客户端
  （版本 `1.11700.452.21500`）。
- **IgEmulator** 是服务器模拟器，管理员命令就安装在它里面。`servidor/` 中的安装程序在这些文件原有的
  位置上直接修改：这里只保存改动的内容（新文本和旧行的指纹），而不保存文件本身。
- **面板列表的图片**属于游戏。本仓库只提供裁切图片的工具（`ferramentas/gerar_imagens.py`）：`imagens.bin`
  文件在每个安装中由游戏自己的文件生成，不会发布。

## 取自游戏文本的名称

选择列表和文档使用游戏给每个物品、箱子、成就和任务起的名称。这些名称取自游戏自身的文本，属于游戏的
所有者。它们位于以下文件中：

| 文件 | 内容 |
|---|---|
| `dll/dados/dados.txt` | 面板列表所用的物品、箱子和成就 |
| `servidor/emulador/scripts/admin_nomes.json` | 同样的名称，供聊天命令使用 |
| `servidor/dados/*.json` | 模拟器所知道的物品、成就和商店出售项 |
| `docs/ITENS.md`、`docs/itens.csv`、`docs/WARBOX.md` | 根据它们生成的指南 |

> [!IMPORTANT]
> 上述游戏名称和数据来自 Warface 文本，不受代码所采用的 MIT 许可证覆盖。公开本仓库并不主张
> 对游戏享有权利，也不授予这些材料的许可；Warface 的权利归其权利持有人所有。
