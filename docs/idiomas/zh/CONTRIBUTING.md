<!-- idiomas -->
<p align="right">
<a href="../../../.github/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="CONTRIBUTING.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# 如何贡献

## 动手之前

请阅读 [AGENTS.md](AGENTS.md)：里面是仓库的规则，对人和 AI 代理同样适用。最重要的三条：

1. 仓库中**不能有任何个人数据和密钥**。人名、电脑的用户名、用户文件夹内的路径、电子邮箱、密码、
   令牌。
2. **没有测试过的东西不算完成。** 说明哪些已经验证，哪些没有。
3. 控制台**不修改任何游戏文件**。安装程序改动服务器套件时，先模拟运行，再做备份，卸载时恢复原有的
   内容。

## 一次改动的流程

```
1. 修改代码
2. powershell -File dll\testes\rodar_teste.ps1                   改动了 DLL 时
   powershell -File instalador\testes\testar_instalador.ps1      改动了安装程序时
   python servidor\testes\teste_instalador.py                    改动了命令时
   python servidor\testes\teste_ponte.py                         改动了桥接时
3. python ferramentas\conferir.py                                每次都要
4. 更新五种语言的文档和 CHANGELOG.md
5. python ferramentas\idiomas.py                                 改动了文档时
6. 提交
```

如果改动影响到用户看到的内容，请在游戏内用测试脚本重新截图（[TESTES.md](TESTES.md)），并替换
`docs/imagens` 中的图片。

文档有五种语言：葡萄牙语原文，以及 `docs/idiomas/` 中的译文。对一份文档的改动要在同一次提交中写进
五种语言，`python ferramentas\idiomas.py` 会检查有没有哪一份落下。

## 写作

- 巴西葡萄牙语，带重音符号，用于代码（注释、名称、消息）和原始文档。
- 不使用破折号和连接号。请用逗号、括号或冒号。
- 句子要短。说明它做什么、为什么，而不是你是怎么做出来的。
- `.bat` 文件保持 ASCII：选用不带重音符号的词。
- 发往游戏聊天的文本不能含有撇号和引号，也不能超过 110 个字符。

## 提交

每次改动一个提交，标题格式为 `[类别] 描述`：

| 类别 | 用途 |
|---|---|
| `feat` | 新功能 |
| `fix` | 修复缺陷 |
| `docs` | 文档 |
| `test` | 测试 |
| `infra` | 编译、打包、安装程序和工具 |
| `refactor` | 不改变行为的重组 |
| `security` | 安全 |
| `chore` | 不属于以上各类的维护工作 |

这些类别与 WarOne 主仓库相同。

标题说明改了什么。正文（如果有）说明为什么：不明显的原因、走不通的路、测量到的数据。不带工具签名。
提交信息用葡萄牙语书写，例如：

```
[fix] A seta do mouse aparece com a tela abaixo de 1000 pontos de altura

O tamanho da seta desenhada pelo console acompanha a escala da interface, e
a biblioteca arredonda esse tamanho para baixo. Com a escala menor que 1 ele
virava zero: a seta era desenhada, mas com tamanho nenhum.
```

## 版本

版本号位于 `dll/src/versao.h`。发布一个版本时：改好那里的两行，在 `CHANGELOG.md` 中完成该版本的小节，
运行全部测试，并用 `ferramentas\empacotar.ps1` 生成发布包。
