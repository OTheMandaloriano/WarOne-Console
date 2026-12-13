# DEV20 x64 客户端
通用安装程序读取 `instalador/alvos.json`，根据所选 `Game.exe` 检测 V1 x86 或 DEV20 x64，并校验 build 哈希。两个客户端分别安装在不同目录。

此目标与 2015 年的旧客户端分开。它为 `GameClient\Bin64\Game.exe` 构建 x64 DLL，旧实现保留在 `dll\compilar.bat`。

## 已验证的版本身份

| 模块 | 版本 | 映像大小 | SHA-256 |
|---|---|---:|---|
| `Game.exe` | `1.22400.5519.45100` | `0x4D000` | `5359D542CB587F3F177F8C2EB4C5C0F44A36E93C3D8D90E74426988962102507` |
| `CrySystem.dll` | `1.22400.5519.45100` | `0xD90000` | `97E9A829C17B2B2CA11B92424FF643CE9A050D4E1A7687BE990441E1D6E7CC01` |
| `CryGame.dll` | `1.22400.5519.45100` | `0xF16000` | `3692C3D0F928B96F9107041EF160D67D5EC7D10CD7CEB91B3BFDF731FF663852` |
| `CryOnline.dll` | `1.0.0.1` | `0x162000` | `21269613210714CE2AADB75A01CA89AE44A525003C7A11435198152864B98704` |

解析器会检查 x64 PE、映像大小和文件哈希，也会核对 `CrySystem.dll` 中使用的 `IConsole` 签名与槽位；RVA 位于 `dll\src\dev20_build.h`。这些不是运行时 VA。

## 控制台与面板

- x64 proxy 将其余导出转发给 Windows 的 `d3d9.dll`，并跟踪游戏创建的 D3D9/D3D9Ex 接口。
- proxy 仅在 DEV20 build/hash 匹配时启用，并会转发 server/dedicated 进程；不依赖 `-uid`。`admin_cmd` 仍由 Masterserver 授权。
- proxy 在验证 DEV20 build/hash 和专用服务器标志后启用，不依赖命令行中的 `-uid`。`admin_cmd` 仍由 Masterserver 授权。
- 安装 hooks 前，proxy 会固定到进程结束；这样指向 DLL 的 vtable 和 admin callback 在进程结束前仍有效。
- 通过 COM vtable hook `Present`、`Reset`、`PresentEx` 和 `ResetEx`。克隆保留公开槽位，并遍历同一分配中的相邻区域，最多扫描 2,048 个可执行项以保留私有方法。尾部准确长度仍未知；每个 hook 都会记录安装结果。不使用旧的 320 项表或 x86 汇编。
- “变量”页提供两个可搜索视图：通过 `IConsole::VisitVariables` 获取当前 CVar，以及当前 `IConsole` 树中的名称。`?文本` 会在 WarOne 中搜索名称；选择名称后点“原生帮助”，或输入 `名称 ?`，即可查询 IConsole，并在“控制台”页显示由 `IOutputPrintSink` 捕获的输出。
- 默认面板有 13 个分组和 118 个控件，可按标签/名称/命令搜索，并标记未经确认的候选项。向专用服务器转发 `g_cheats` 不会关闭反作弊；DLL 保留游戏的 `CHEAT` 保护。
- Cheats 页汇总已整理的操作和带 `CHEAT` 标记的 CVar；控制台树视图显示动态 `IConsole` 名称。Toast 会说明“已发送”和对应操作，在收到回复/读回前不会声称成功。
- WarOne 默认使用引号/Ё 和 F1 打开；F2/F3 不是 overlay 热键。有一条运行时反馈称，某个场景下 F1 也会切换镜头，但在已检查的 PAK 和 `online.cfg` 中没有找到该绑定。WndProc 会拦截已配置按键消息，并新增对 `WM_INPUT` 的保留。`GetAsyncKeyState` 路径未过滤；由于未加载 `DINPUT.dll`，DirectInput 拦截尚未确认。
- D3D9 渲染、ImGui WndProc 处理器和 `Reset` 周期共用一个可重入临界区。Overlay 发生 SEH 异常时会记录地址和线程、停用后续 overlay 帧，并让 Game 继续运行。
- 内存监视器会区分物理 RAM 空闲量（`ullAvailPhys`）与 Windows commit 余量（`ullAvailPageFile`）。`aviso_de_memoria` 检查 commit 余量而非物理 RAM；余量过低可能导致新分配失败。
- 读取和执行使用 `ICVar::GetString` 与 `IConsole::ExecuteString`；同步引擎消息通过 `IConsole::AddOutputPrintSink` 捕获。WarOne 使用静默执行，避免在原生控制台重复回显输入。游戏自己的规则继续生效，包括 `CHEAT` 保护。
- 物品、箱子和成就列表由 `XmppServer`、DEV20 XML 和 `Portuguese.pak` 生成；没有翻译时仍可按内部名称搜索。


## 崩溃诊断

截至 2026-12-11 00:30，Application 日志记录了 11 次 `ucrtbase.dll+0xA527E` 的 `c0000409`，参数 1 为 `7`（`FAST_FAIL_FATAL_APP_EXIT`）；也记录了 `c0000374` 和 `c0000005`。Fail-fast 代码不能证明内存不足，归档 WER 报告只有 `Report.wer`，没有 crash 栈或 dump。[Microsoft 将 `0xC0000409` 说明为 fail-fast](https://learn.microsoft.com/en-us/shows/inside/c0000409)。

在 2026-12-11 00:50 的 snapshot 中，commit 余量降至 1,000 MB，物理 RAM 降至 602 MB，Game 使用 1,863 MB commit；00:51 时余量恢复到 2,780 MB。这说明该会话存在内存压力，但不能确定 WER 故障原因。当前构建串行化 Present、WndProc 和 Reset；界面启动时确认安装了三个 D3D9 hook。调试期间，x64dbg 在 `gdi32full.dll` 的 first-chance 异常处反复暂停 Game；分离后，进程恢复响应。这解释了 debugger 会话无响应，并不能解释之前的 fail-fast。

## 管理命令
面板功能、管理员命令、testmode 预设和 PAK CVar 候选项的完整清单位于 [DEV20 构建目录](../../../catalogos/dev20/1.22400.5519.45100/catalogo.md)。文档区分静态名称与运行时注册；当前会话的完整列表请查看 Console tree。


客户端使用 `CryGame.dll` 的 XMPP `admin_cmd` handler；访问权限仍由服务器决定。当前 dispatcher 位于 `XmppServer\Masterserver\modules\admin_cmd.js`。

| 命令 | 当前 backend 状态 |
|---|---|
| `help`、`item`、`giveitem`、`caixas`、`premios`、`chances`、`findachievements`、`giveachievement`、`online`、`kick`、`ban`、`king` | 已在 Masterserver 实现 |
| `observer`、`funmap` | 使用房间原生协议，并保留房主和对局状态检查 |
| `screen` | 向专用服务器发送请求；XmppServer 不保存或返回图像 |
| `test1` | 旧版测试命令：尝试向管理员档案发送 `rg01_shop` 和 `rg01_zsd01_shop`；通知确认前就会回复 |
| `tu` | 在当前房间中将管理员档案设为未准备，并增加房间修订号 |
| `pausar`、`soltar` | `admin_cmd.js` 会为 `admin_ponte.lua` 写入请求；Lua 只接受 `sys_AI 0/1`，确认数值并在任务切换时释放 AI。DEV20 安装器保留已编译的 bootstrap：将 PAK 中 `scripts/Tweaks.lua` 的常量改为 `scripts/WarOneTweaks.lua`；wrapper 先加载原 Tweaks，再加载桥接脚本。 |

先运行 `python servidor\instalar_ponte_dev20.py --workspace "<workspace>"` 查看计划。加上 `--aplicar` 会备份 PAK 和 Masterserver 文件，安装 `Scripts\admin_ponte.lua` 与 `Scripts\WarOneTweaks.lua`，创建请求目录并设置 `admin_ponte.pasta`。`--remover --backup <目录>` 会在安装文件未被修改时恢复原件。Game.exe 或 DedicatedServer.exe 打开 PAK 时，安装器会拒绝替换。

PAK 的 CVar/testmode 预设中包含 CVar 名称和 `cl_ds_command`，但这不能证明它们已在正式客户端注册。该 build 的运行时截图显示，`?hack` 列出 `cl_hack_sway`（不是 `cl_hack_sway_h`），且 `g_hack_magnet_offset` 为 10；面板采用观测到的名称、保留旧名称为未确认候选，并提供 4 和 10 两个距离值。对已检查的 PAK/config 文本搜索未发现 F1/F2/F3 绑定；F1 相机动作的来源尚未确认。`r_GetScreenShot` 仍是未确认候选。`test1` 和 `tu` 已加入面板与 `/remote help`。

随包生成的 `XmppServer\Masterserver\scripts\admin_nomes_dev20.json` 避免 Masterserver 循环内扫描 PAK 和解析数千个 XML。

## 构建和打包
通用 ZIP 由 `ferramentas/empacotar.ps1` 生成，V1 和 DEV20 DLL 分开放置，不包含游戏 PAK 或 `imagens.bin`。

在 PowerShell 中：

```powershell
.\dll\compilar.bat
.\dll\compilar-dev20.bat "<workspace>"
powershell -File .\ferramentas\empacotar.ps1
```

输出位于 `dll\saida\DEV20-x64\`：`d3d9.dll`、含 `dados.txt`、`painel.txt`、`config.txt` 和 `imagens.bin` 的 `ConsoleWarOne`，以及含 `admin_ponte.lua`、`admin_ponte.js` 和 `WarOneTweaks.lua` 的 `Servidor\AdminPonte`。此 build 的 `GameData.pak` 和 `GameScriptsC_x64.pak` 都是 ZIP。仅重新生成数据：

```powershell
python .\ferramentas\gerar_dados_dev20.py --workspace "<workspace>" --verbose
```

列表生成器读取 `<workspace>\XmppServer\Masterserver\cache_json\items.json`；图片生成器直接把 `<workspace>\GameClient\Game\GameData.pak` 当作 ZIP 读取。预览覆盖此版本资源中存在的图标。

截至 2026-12-12，WER 记录了两种不同崩溃：写入 cl_hack_recoil 后，ucrtbase.dll 出现 c0000409；随后进入 bw_hideout 时，cryaction.dll+0x5c4b8 出现 c0000005。最新 Game.log 显示 no_masterserver，并且在加载本地地图前 cl_ds_command g_cheats 1/0 发送失败。静态反汇编确认在 0x10 发生空指针读取；WER 没有保留转储，因此尚未找到调用方。崩溃时 D3D9 代理已加载，但这本身不能证明它导致崩溃。通用预发布版 2.0.0-rc.3 包含 V1 x86 和 DEV20 x64；游戏稳定性仍需在游戏内验证。
