<!-- idiomas -->
<p align="right">
<a href="../../../.github/SECURITY.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/SECURITY.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/SECURITY.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/SECURITY.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="SECURITY.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# 安全

## 这个项目是什么

Console WarOne 是给私人服务器管理团队使用的工具。它运行在团队成员的游戏内部，并向服务器发送管理员命令。
本页说明什么在保护服务器，什么不能保护服务器，以及出了问题该怎么办。

## 谁可以使用什么

| 层 | 检查什么 | 位置 |
|---|---|---|
| **服务器** | `admin_cmd` 决定哪些 profile 可执行命令；DLL 不会替代这项检查 | Masterserver 中的 `modules/admin_cmd.js` |
| **V1 DLL** | 仅团队名单中的账号会启用 overlay | `dll/src/comum.h` 中的 `CONTAS_DA_EQUIPE` |
| **DEV20 DLL** | 验证 DEV20 build 和哈希；命令仍须经过 Masterserver 授权 | `dll/src/dev20_build.h` 和 `modules/admin_cmd.js` |
| **分发** | 公开发行版包含管理端 build；玩家客户端安装包不包含这些文件 | `ferramentas/empacotar.ps1` 和服务器套件脚本中的标记代码块 |

真正的保护是第一层。另外两层用来避免干扰和误用，不应被当作屏障：懂技术的人可以修改 DLL。

## 如果 `d3d9.dll` 被安装到玩家客户端

对服务器没有任何影响。

- 管理员命令会被拒绝，账号会被断开连接，因为服务器核对的是当前登录的账号。
- 游戏的受保护变量依然受保护：控制台用游戏本身的正常函数来修改变量，而这个函数会拒绝受保护的变量。
- 控制台能修改的变量，本来就是游戏允许任何玩家修改的那些。

管理端发行版与发给玩家的客户端分开。请检查服务器套件脚本，确保 `d3d9.dll` 和 `ConsoleWarOne`
不会被复制到客户端安装包中。

## 绝对不要做的事

> [!WARNING]
> - 不要把游戏 API 的端口暴露到互联网。它没有身份验证。
> - 不要把密码、令牌或服务器地址放进这个仓库。控制台和安装程序都不需要它们。
> - 管理端安装包必须与发给玩家的客户端分开。

## 控制台在电脑上写入什么

只写在游戏可执行文件旁边的 `ConsoleWarOne` 文件夹内：配置、面板、列表数据、安装记录和 `registro.log`。
日志记录控制台在游戏中识别到了什么，不包含命令行、账号和密码。输入过的内容只有在游戏执行该行出错时才会
出现在日志中。

控制台不会打开任何连接。管理员命令走的是游戏本身用于聊天的那条通道。

## 报告问题

请通过 [GitHub 私密安全报告表单](https://github.com/OTheMandaloriano/WarOne-Console/security/advisories/new)报告漏洞；启用私密漏洞报告后即可使用。不要在 issue 中公开漏洞利用细节。

请说明发生了什么、如何重现以及控制台的版本（显示在 Console 标签页顶部和 `d3d9.dll` 的属性中）。必要时
请附上 `registro.log`。
