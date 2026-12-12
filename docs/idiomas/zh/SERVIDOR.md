<!-- idiomas -->
<p align="right">
<a href="../../../servidor/README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/SERVIDOR.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/SERVIDOR.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/SERVIDOR.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="SERVIDOR.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# servidor

管理员命令：安装到模拟器和专用服务器中的内容。

| 文件夹或文件 | 说明 |
|---|---|
| `instalar_ponte.py` | 在通过 `--kit` 或 `WARONE_LEGACY_KIT` 指定的服务器套件中安装和卸载 |
| `emulador/scripts/` | 模拟器的新增文件：帮助（`admin_ajuda.js`）、葡萄牙语名称（`admin_nomes.js` 和 `admin_nomes.json`）以及桥接在模拟器一侧的部分（`admin_ponte.js`） |
| `jogo/Scripts/admin_ponte.lua` | 在专用服务器内部运行、执行 `pausar` 和 `soltar` 的脚本 |
| `dados/` | 模拟器所知道的物品、成就和商店出售项，从服务器套件导出 |
| `ferramentas/` | 生成列表和指南，重启服务器 |
| `testes/` | 离线测试，不需要游戏和服务器 |

## 用法

```
python instalar_ponte.py --kit "<服务器套件>"             模拟安装
python instalar_ponte.py --kit "<服务器套件>" --aplicar 正式安装并保存可恢复备份
python instalar_ponte.py --kit "<服务器套件>" --remover --aplicar 撤销安装
设置 `WARONE_LEGACY_KIT` 可免去重复指定 `--kit`。
```

安装或卸载之后，请重启 Masterserver 和专用服务器：

```
powershell -File ferramentas\reiniciar_masterservers.ps1 -Kit "<kit>" -Aplicar
powershell -File ferramentas\reiniciar_servidores_de_partida.ps1 -Aplicar
```

分步说明见 [INSTALACAO.md](INSTALACAO.md)，命令见 [COMANDOS.md](COMANDOS.md)，桥接的工作原理见
[ARQUITETURA.md](ARQUITETURA.md)。

## 如何重新生成列表

修改了服务器套件中的物品或商店之后：

```
node ferramentas\exportar_dados_do_kit.js
python ferramentas\gerar_lista_de_itens.py
```

第一步只读取服务器套件，并写入 `dados`。第二步生成 `admin_nomes.json`、DLL 用的 `dados.txt`，以及
`docs/` 中的指南 `ITENS.md`、`itens.csv` 和 `WARBOX.md`。游戏文本取自 `--textos` 指定的文件夹。

## 如何添加对局用的命令

1. `emulador/scripts/admin_ponte.js`，`COMANDOS` 表：命令的名称和控制台命令行。
2. `jogo/Scripts/admin_ponte.lua`，`PERMITIDAS` 表：变量必须在其中，否则该行会被拒绝。
3. `emulador/scripts/admin_ajuda.js`：葡萄牙语的说明和示例。
4. `instalar_ponte.py`，`CMD_CASE_NOVO` 中：新命令的 `case` 分支。
5. `dll/src/motor.cpp`，`COMANDOS_DE_ADMINISTRADOR` 中：让控制台接受不带 `/remote` 的名称。

游戏聊天不会还原撇号和引号的编码：发往聊天的任何文本都不能含有这些符号，任何一行都不能超过 110 个
字符。测试会检查这些。
