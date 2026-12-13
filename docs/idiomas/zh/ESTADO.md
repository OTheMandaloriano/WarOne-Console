<!-- idiomas -->
<p align="right">
<a href="../../ESTADO.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/ESTADO.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/ESTADO.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/ESTADO.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="ESTADO.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# 现状与后续计划

Console WarOne 目前的状态、还缺什么，以及每一项缺失的功能应该做什么。这是项目的记忆：它放在仓库里，随仓库一起
迁移。这里的某一项交付或确定之后，本文件要在同一个提交中更新。

最后更新：2026 年 12 月 12 日。

## 目前的状态

| 部分 | 状态 |
|---|---|
| 版本 | V1 1.1.0 稳定版；DEV20 2.0.0-rc.3 预发布版。清单只允许安装哈希已知的 build |
| 控制台和面板 | 界面支持五种语言；x86 和 x64 目标均已编译；安装程序根据 `Game.exe` 自动选择 |
| 服务器命令 | V1：17 条命令。DEV20：帮助中有 20 个规范名称和 5 个分派别名 |
| 验证 | DLL harness 和安装程序套件已通过。`cryaction.dll` 崩溃后，DEV20 游戏内稳定性仍待验证 |
| 安装包 | V1 1.1.0 仍为稳定版；V1/DEV20 通用包 2.0.0-rc.3 已作为 GitHub 预发布版发布 |

## 还缺什么

项目目前仍待处理的事项。

### 1. 在面板中选择任务并开始

- 现在：`funmap` 只能更换已有房间的任务，而列表是服务器当天的轮换，其中合作任务很少。
- 需求：在面板中勾选一个或多个任务，点击“开始”。房间随即打开并加载其中一个勾选的任务，不需要事先进入房间。列表中必须包含合作任务。
- 已知情况：模拟器的游戏数据中有 220 个合作任务，轮换来自 `mission_generation_configuration.xml`，每个任务的图片在服务器缓存中。
- 依赖：服务器端的新命令，以及一次真实对局的测试。

### 2. 列表中的任务图片

- 与武器、物品、箱子和成就已有的做法相同。服务器需要说明每个任务使用哪张图片。与第 1 项一起完成。

### 3. 移除物品

- 按玩家、按活动系列（节日物品）以及按团队的发放活动移除。
- 始终先模拟、要求确认，并保存被移除的内容，以便归还。

### 4. 供团队使用的测试功能

- 不受伤害和直接完成任务。这个游戏版本没有 `g_godmode` 变量：办法是通过已有的桥接，在对局服务器上运行脚本。

### 5. 其他语言的命令帮助

- 控制台已经翻译 73 条服务器回复。还缺 `ajuda` 命令的文字。

### 6. 视觉方案的遗留项

- `painel.txt` 中可选的 `icone=`、`acao=` 和 `risco=` 属性、阅读区域的不透明度下限，以及在对局中和 0.8、2.0 缩放下的验证。

### 7. 服务器端的日志

- 为桥接的回复文件设置大小上限，并清理已不存在的端口留下的文件。

## 待定的决定

| 事项 | 状态 |
|---|---|
| 验证 DEV20 游戏内稳定性 | 待办：WER 未保留 `cryaction.dll` 崩溃的转储或调用栈 |
| 支持其他游戏 build | 待办：需要该 build 的 `Game.exe`、模块及二进制兼容性验证 |
| 将仓库设为公开 | 已提出请求；待清理 Git 历史并配置私密漏洞报告渠道 |

## 如何重新截取文档图片

```
python ferramentas\no_jogo\fotos_por_idioma.py
```

它用控制台的测试脚本把游戏打开五次，每种语言一次，并把每种语言的 16 个画面保存到
`docs/imagens/<语言>/`。需要服务器在运行、游戏已关闭、一个团队账号，以及控制台文件夹中的 `imagens.bin`。
结束时会把 `config.txt` 恢复原样。
