# AGENTS.md — WindTerm 逆向工程指南

> 目标:完全逆向 WindTerm 2.7.0(含 bug 原封不动)。一切结论以**二进制 + 反编译语料**为准。

## 四大条件(用户指令,最高优先级)

1. **禁止编译**(禁 `cmake`/`make`)
2. **禁止添加测试代码**(不写、不跑任何测试)
3. **以逆向代码为主要任务,尽快落代码**(语料 → `src/`,不写文档流水、不折腾工具)
4. **落的代码必须有依据**(出处地址/语料行;没依据不写,宁 cited 不猜)

> 每批只做**语料转写 + 引用出处 + commit**。语法/类型/链接错误留到构建期集中处理。
> `tests/` 已删除,不恢复、不新增。构建与测试只按用户当时指令执行。

## 0. 基线(以二进制为准)

| 项 | 位置 |
|---|---|
| **基线二进制** | **`./WindTerm`**(仓库内,2.7.0,与 `/opt/WindTerm_2.7.0/WindTerm` 逐字节同一) |
| 主反编译语料 | `tools/re/decomp/*.c`(49M,每函数带 `entry=ADDR name= size=N` 头) |
| 数据面参考 | `terminal/` `global/`(`global/wind.actions` = 动作配置源) |
| 运行时库 | `/opt/WindTerm_2.7.0/lib`(跑原版取证用) |

- 文档与代码冲突时**回二进制取证**,不许以"文档这么写"为依据。
- IDA 地址 = Ghidra − 0x400000。`.rodata` 取串:`file_offset = addr − 0x400000`;
  `.data.rel.ro` 偏移不同,用 `readelf -SW` 现算,**勿手算**。

## 1. 冷启动顺序

**必读(约 700 行,按序)**:`AGENTS.md`(本文件)→ `tools/re/handoff.md`(单页当前态,
「现役队列」第 1 条 = 下一批起点)→ `docs/index.md` → `docs/plan.md` →
`docs/phase5.md` 顶部「结论快照」→ `docs/quirks.md`(原版怪癖,动代码前扫一遍)。

**状态核对(3 条)**:`git log --oneline -5` / `git status --short`(应空) /
`git rev-list --count origin/dev..dev`(领先量)。

**转写前必查(防重复造已有实现)**:

```bash
python3 tools/re/coverage.py --addr 006b35a6   # 该函数全仓在哪?已有则改它,不新建
python3 tools/re/coverage.py --ledger          # 工作总账:真实现/半成品/引用档/未触及
```

**按任务取**:界面 → `tools/re/gui-map.md` + `docs/pending-attribution.md`;
子系统 → `docs/subsystems/<名字>.md`;vtable/枚举 → `docs/meta/{vtable-map,king-enums,impl-addresses}.md`;
外部库 → `docs/ext-boundary.md`;src 三类归属 → `src/README.md`。

**禁忌**:不全量读 `docs/history/`;不以文档反驳二进制;不因"构建未引用"删参考材料
(踩坑 14,删除必须登记 `docs/cleanup.md`)。

## 2. src/ 归位(新增代码必须归位,防漂移)

| 层 | 内含 |
|---|---|
| `src/App/` | 应用与启动 |
| `src/Windows/` | `Kit/`(窗口)`Mux/`(MuxWindow·MuxPane*) |
| `src/Widgets/` | `Dialogs/` `Settings/` `Bars/` `Controls/` `Panes/` `Views/`;根目录 = B 类开源件 |
| `src/Actions/` | 命令层 |
| `src/Sessions/` | `Core/` `Transports/` `Bridges/` `Commanders/` `Transfers/` |
| `src/Terminal/` | Screen / ScreenData / TerminalCore / TermViewFace |
| `src/Editor/` | `Engine/` `Config/` |
| `src/Utility/` `src/Ext/` `src/Stubs/` | 基元 / 外库声明面 / 生成桩 |
| `src/Protocols/` `src/Pty/` | 第一方开源(B 类),勿逆向 |

**归位三步**:①先判层(窗口/控件/对话框/连接/终端/编辑)→ ②再判组(同装配链同组;
页与对话框不同层,如 `TriggerPage`→`Widgets/Settings` 而 `TriggerDialog`→`Widgets/Dialogs`)
→ ③`coverage.py --addr` 查重,已存在就改它,不新建。一条命令判文件类别:
`python3 tools/re/coverage.py --what <文件名>`(序:C 第三方 → D Ext → E Stubs →
B 开源 → A 逆向 → 都不命中 = 违规)。

**禁止**:按命名后缀分桶(`Faces/` `Misc*` `Utils/`);按"是否逆向过"分目录;不同层的类
塞一个文件;`Actions/` 放控件、`Widgets/` 放业务逻辑、`Sessions/` 放 QWidget。

**改完目录/新增文件后**:`coverage.py --audit`(0 未标注);include 必须能按 `src/` 根
相对解析;新增顶层目录须加进 `CMakeLists.txt` 的 `WT_SOURCES` 与 `WT_MOC_HEADERS`。

Qt 边界:`#include <Q...>` 是外部头;反的是我们的 XFace 类,Qt 基类行为不转写。

## 3. 铁律

1. **每行代码有出处**:真实现引用 `FUN_XXXXXXXX` / 裸地址 `0064ab10` / 符号名
   `s_CheckList_534e62`(三种写法都被 coverage.py 索引);纯 moc 声明类用一句
   「出处:QMetaObject 元数据」。**既无地址也无说明 = 违规**(`--audit` 会报)。
2. **bug 原封不动**:不修、不美化。疑似 bug 只记录到 `docs/quirks.md`。
3. **禁止捏造**:语料里没有的行不写。不确定用 `// cited` 空实现,宁留空不猜。
4. **禁用脚本批量替换 case 体**:每条 case 手工读语料、手工写;脚本只做机械收尾。
5. **以语料裁决,不按教科书**:原版怪癖记 quirks.md 并保持原样,禁止按"应该怎样"改。
6. **产品代码零自研**:每个行为必须有落点(语料转写或 cited);开源移植须
   `docs/calibration.md` 逐句记录;实验/推测引出的行为代码一律禁止入库。
7. **不编译、不测试**(见顶部四大条件)。
8. **只提交,不主动推送**:push 仅用户明示时执行,必带
   `-c http.proxy=http://192.168.1.106:7890`;commit 与 push 永不同命令行。

## 4. 工具优先

| 工具 | 用途 |
|---|---|
| `tools/re/decomp/*.c` | **主语料**:`grep -n "entry=ADDR"` 直达,`sed -n` 截函数体 |
| `tools/re/xref_scan.py ./WindTerm --callers 0xADDR` | 交叉引用(调用者/refs/imports) |
| `tools/re/ehframe_fdes.py ./WindTerm` | 30566 函数边界 |
| `tools/re/qmo_extract.py ./WindTerm` | QMetaObject:类/方法/Q_ENUM(**枚举值权威**) |
| `tools/re/vtable_scan.py ./WindTerm --vtable/--addr` | vtable → 真实类名(715 条) |
| `tools/re/coverage.py` | 全仓覆盖索引:`--addr/--dups/--check/--audit/--what/--ledger` |
| **rea MCP**(opencode Code Mode `tools.rea.*`) | 反编译/取证主入口(207 工具) |
| kuna CLI(`~/.local/share/rea/bin/kuna`) | 反编译(支持 `--addr`);Ghidra 12.1.4 包装 |
| `objdump -d --start-address=… --stop-address=…` | **折叠实参必回 asm 取寄存器**(踩坑 18) |
| IDA(若开着) | 基址差 −0x400000;仅 spot check |

杀进程用 `pkill -f 'pat[t]ern'` 括号法,避免自匹配(踩坑 15)。

## 5. 分层体系(三档)

| 档 | 标记 | 何时升级 |
|---|---|---|
| 真实现 | 无标注(默认) | 反编译已解、语义可写 |
| 转发 | `→ FUN_XXXX(…)` | 目标已真身化,此函数仅重定向 |
| 引用(cited) | `// FUN_XXXX — cited` | 体量 >500B 或下行层未开,标注入口地址即可 |

引用档 → 真实现 = 读语料 entry → 转写为代码 → 删除 cited 标记。

## 6. 混合架构边界(不要越线)

```
QVariant dispatch(cmd, a, b)
 ├─ cmd ≥ 20163 (EXT/WT)  → customDispatch     ← WindTerm 自有(逆向)
 └─ cmd ≤ 4033 (标准 SCI) → scintillaDelegate  ← 真 Scintilla 4.4.6
```

不要把 SCI_* 移入 customDispatch,不要把 EXT/WT 移入 scintillaDelegate。同一策略:
**libssh** 认证族委托真库、**yaml-cpp** ConfigBridge 委托真库 —— 标准行为委托真库,
fork 特性才逆向自研。

## 7. 外部库边界

- B 类开源与逆向代码混放;识别:文件头 `[B-OPENSOURCE]`、清单
  `tools/re/data/open_source_files.txt`、校验 `--audit`。看到标记就别逆向,按
  `docs/calibration.md` 移植。
- 外部资产三归属:被编译源码进 `src/<lib>/`;API 头快照进 `inc/<lib>/`(复刻前勿删,
  踩坑 14);运行时程序/数据留 `vendors/<name>/`。
- 静态嵌入库(boost/yaml-cpp/jsoncpp/dtl/zstd/fmt+spdlog)实现不逆向;命中
  `docs/ext-boundary.md` → 转写调用接口面(`src/Ext/`),行为委托真库或 no-op。
- 例外:外库数据布局被业务消费的部分(SGR 位/行格)仍属逆向范围。

## 8. 领域锚点(索引见 `docs/index.md`)

| 子系统 | 关键文件 |
|---|---|
| 终端状态机 | `docs/subsystems/state-machine.md`;`Screen.cpp` |
| SSH 认证 | `docs/subsystems/ssh-internals.md`;`SuperSessionPrivate.cpp` |
| Scintilla | `src/Scintilla/src/` + `docs/subsystems/editor-engine-commands.md` |
| 会话/工作区 | `docs/subsystems/session-config-layer.md` |
| 终端配置 | `CTerminalConfig` 单例(0x00809d78);`wind.config`=JSON |
| King 枚举 | `src/Utility/KingEnums.h`(QMetaObject 权威) |
| 界面重建 | `tools/re/gui-map.md` + `docs/pending-attribution.md` |
| 语料怪癖 | `docs/quirks.md`(勿修) |

## 9. 踩坑台账(重复同样的错就在此追加)

1. **偏移语义 ≥2 源一致才可写**(曾把 `m_sgrBits` 当字符串指针;新成员先 `grep "0xXXX"` 查重)。
2. **静态函数先声明后使用**:文件头部集中 `// fwd:` 前向声明区。
3. **stub 与真实现共文件会撞**:真身化前先 grep 函数名(尤其 `gen_stubs.cpp`),删旧加新;
   不写全局作用域 stub。
4. **头文件先 grep 确认唯一声明点**再改签名。
5. **嵌入字符串 ≠ 库版本**:上游源码零 diff 才入库。
6. **反编译 warning 不是 error**:Ghidra 告警是反编译器痕迹,不修。
7. **bash 引号嵌套**:长命令用 heredoc;sed 大段用 `python3 - <<EOF`;commit message
   含反引号用单引号包整条。
8. **QMetaObject 枚举值权威** > 声明池字符串(曾把声明序当值,全错)。
9. **CASE 标签注释是唯一溯源**(editor-engine-commands.md),改代码时绝不能删。
10. **修订后首轮必自查**:`git status` + 领先量;push 前必须能在本轮用户消息里找到
    "推送/push"字样,找不到 = 不执行。
11. **连续锚点编辑互相踩**:每轮编辑后 `grep -n -A14` 复核;连续编辑同一函数改用
    单次全函数重写;模板式 replace 改完必复核(静默不命中、锚点在中部会切掉后半文件)。
12. **QByteArray(const char*) 在 \x00 截断**:含 `\x00` 字节流用
    `QByteArray(lit, sizeof(lit)-1)` 显式长度。
13. **折叠实参必须回 asm 取寄存器**,不许猜;"原版确定行为"裁决前先核测量脚本的状态
    前提(reset/基线)。
14. **批量替换用 `s.replace(旧块, 新块, 1)`** 且旧块唯一完整;改完立刻
    `grep -c "类::"` 比函数条数,对不上就回滚重做,不在残缺文件上续改。
15. **参考材料删除判据**:复刻完成前不动(`inc/` 等);删除动作登记 `docs/cleanup.md`。

## 10. 提交规范

- **中文 commit**;一条 commit = 一批改动 + 相应 `.md` 更新。
- 只提交不推送(见铁律 8)。收尾自查:`git status` 干净 + `git diff --shortstat` 与报告一致。
