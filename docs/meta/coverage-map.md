# 全仓逆向覆盖索引（自动生成，勿手改）

> 生成:`python3 tools/re/coverage.py --write`。
> 用途:**转写任何函数前先 `coverage.py --addr <地址>`**,确认是否已有实现,
> 避免在已有代码上重复新增。

## 1. 分组规模

| 目录 | 文件 | 行数 | 类 | 唯一地址 | cited 标记 |
|---|---:|---:|---:|---:|---:|
| `Actions` | 22 | 1789 | 16 | 156 | 18 |
| `App` | 20 | 3329 | 9 | 327 | 75 |
| `Editor/Config` | 33 | 4230 | 24 | 370 | 68 |
| `Editor/Engine` | 35 | 12579 | 61 | 1274 | 463 |
| `Ext` | 1 | 25 | 0 | 4 | 0 |
| `Protocols` | 3 | 348 | 3 | 0 | 0 |
| `Pty` | 10 | 1252 | 6 | 0 | 0 |
| `Pty/Public` | 1 | 6 | 0 | 0 | 0 |
| `Sessions/Bridges` | 14 | 1230 | 8 | 165 | 9 |
| `Sessions/Commanders` | 16 | 3281 | 11 | 81 | 44 |
| `Sessions/Core` | 34 | 3881 | 23 | 579 | 35 |
| `Sessions/Transfers` | 26 | 2518 | 17 | 87 | 9 |
| `Sessions/Transports` | 24 | 919 | 10 | 35 | 5 |
| `Sessions/Tunnels` | 8 | 414 | 4 | 12 | 1 |
| `Stubs` | 1 | 25 | 0 | 1 | 0 |
| `Terminal` | 18 | 6596 | 15 | 335 | 80 |
| `Utility` | 43 | 2706 | 26 | 5 | 14 |
| `Widgets` | 6 | 741 | 3 | 4 | 0 |
| `Widgets/Bars` | 40 | 1813 | 18 | 68 | 22 |
| `Widgets/Controls` | 100 | 5228 | 67 | 437 | 79 |
| `Widgets/Dialogs` | 87 | 4747 | 53 | 408 | 109 |
| `Widgets/Palette` | 4 | 182 | 1 | 1 | 0 |
| `Widgets/Panes` | 26 | 1465 | 18 | 155 | 21 |
| `Widgets/Settings` | 26 | 3378 | 27 | 350 | 109 |
| `Widgets/Views` | 50 | 3775 | 24 | 128 | 60 |
| `Windows/Kit` | 14 | 2844 | 11 | 447 | 43 |
| `Windows/Mux` | 12 | 2947 | 9 | 635 | 27 |
| **合计** | **674** | **72248** | **464** | **5570** | **1291** |

## 2. 被引用最多的地址（多为共享腿，不要重复实现）

| 地址 | 文件数 | 位置 |
|---|---:|---|
| `FUN_006b2420` | 17 | src/Widgets/Dialogs/DefaultEditorDialogFace.h<br>src/Widgets/Dialogs/FocusModeDialogFace.cpp<br>src/Widgets/Dialogs/FocusModeDialogFace.h<br>src/Widgets/Dialogs/HighlightTextDialogFace.cpp |
| `FUN_00692ef0` | 11 | src/Actions/ToolBarBuilder.cpp<br>src/Actions/ToolBarBuilder.h<br>src/Editor/Config/CGlobalConfigFace.h<br>src/Windows/Kit/KitWindowAssemblyFace.cpp |
| `FUN_00692a70` | 10 | src/Actions/ActionRegistryFace.h<br>src/Actions/ToolBarBuilder.h<br>src/Editor/Config/CGlobalConfigFace.cpp<br>src/Editor/Config/CGlobalConfigFace.h |
| `FUN_00809d78` | 9 | src/Editor/Config/CGlobalConfigFace.cpp<br>src/Editor/Config/CGlobalConfigFace.h<br>src/Editor/Config/CTerminalConfig.cpp<br>src/Editor/Config/CTerminalConfig.h |
| `FUN_007664a2` | 9 | src/App/StartupChain.cpp<br>src/App/StartupChain.h<br>src/Sessions/Core/WorkspaceLoader.cpp<br>src/Windows/Kit/KitBar.cpp |
| `FUN_006926c2` | 9 | src/Actions/ToolBarBuilder.cpp<br>src/Editor/Config/CGlobalConfigFace.cpp<br>src/Editor/Config/CGlobalConfigFace.h<br>src/Widgets/Bars/KingMenuBar.h |
| `FUN_008d2f7e` | 8 | src/App/StartupChain.cpp<br>src/App/StartupChain.h<br>src/App/StateStore.cpp<br>src/Sessions/Core/WorkspaceLoader.cpp |
| `FUN_008a71e4` | 8 | src/Editor/Config/CGlobalConfigBaseCtor.cpp<br>src/Editor/Config/CGlobalConfigFace.h<br>src/Editor/Config/CTerminalConfig.h<br>src/Editor/Config/CTerminalConfigDtor.cpp |
| `FUN_0076b9ec` | 8 | src/App/StartupChain.cpp<br>src/App/StartupChain.h<br>src/App/StateStore.h<br>src/Editor/Engine/KeymapEngine.cpp |
| `FUN_0075c480` | 8 | src/App/SuperApplicationFace.cpp<br>src/App/SuperApplicationFace.h<br>src/Editor/Config/CTerminalConfig.cpp<br>src/Editor/Config/TerminalConfigSignalFace.cpp |
| `FUN_0064b102` | 8 | src/App/JsEngine.cpp<br>src/App/JsEngine.h<br>src/App/StartupChain.cpp<br>src/Windows/Mux/MuxPane.cpp |
| `FUN_0058dac2` | 8 | src/Widgets/Bars/BreadCrumbFace.cpp<br>src/Widgets/Bars/BreadCrumbFace.h<br>src/Widgets/Controls/SearchEditFace.cpp<br>src/Widgets/Controls/SearchEditFace.h |
| `FUN_00b422d0` | 7 | src/Editor/Engine/CodecMemo.cpp<br>src/Editor/Engine/CodecMemo.h<br>src/Editor/Engine/EditorEngine.cpp<br>src/Editor/Engine/MatchEngine.cpp |
| `FUN_008c9ee4` | 7 | src/Editor/Config/CGlobalConfigFace.cpp<br>src/Editor/Config/CGlobalConfigFace.h<br>src/Windows/Kit/KitWindowAssemblyFace.cpp<br>src/Windows/Kit/KitWindowAssemblyFace.h |
| `FUN_008062b6` | 7 | src/Sessions/Core/SessionManager.cpp<br>src/Sessions/Core/SessionManager.h<br>src/Sessions/Core/WorkspaceLoader.cpp<br>src/Sessions/Core/WorkspaceLoader.h |

## 3. 疑似重复实现（同一地址在 2+ 个 .cpp 带实现标记）

判定:函数定义紧邻注释块中带 `真身`/字节数/`===` 的那一行,取首个地址作为该函数出处;含 `同构` 的行不计。共 **0** 处。
逐条核对:共享腿(合理,补交叉引用)还是重复转写(应合并)。

| 地址 | 文件 |
|---|---|

## 4. 第一方开源件（B 类·勿逆向）

文件带 `[B-OPENSOURCE]` 标记;清单 `tools/re/data/open_source_files.txt`;校验 `coverage.py --audit`。

| 文件 |
|---|
| `src/Protocols/Protocol.h` |
| `src/Protocols/TelnetProtocol.cpp` |
| `src/Protocols/TelnetProtocol.h` |
| `src/Pty/ConPty.cpp` |
| `src/Pty/ConPty.h` |
| `src/Pty/Pty.cpp` |
| `src/Pty/Pty.h` |
| `src/Pty/Public/Spin.h` |
| `src/Pty/ShellProcess.h` |
| `src/Pty/UnixPty.cpp` |
| `src/Pty/UnixPty.h` |
| `src/Pty/WinPty.cpp` |
| `src/Pty/WinPty.h` |
| `src/Utility/CircularBuffer.h` |
| `src/Utility/Cryptographic.cpp` |
| `src/Utility/Cryptographic.h` |
| `src/Utility/MemoryPointer.h` |
| `src/Utility/ScopeGuard.h` |
| `src/Utility/Spin.h` |
| `src/Utility/ThreadLocal.cpp` |
| `src/Utility/ThreadLocal.h` |
| `src/Widgets/PopupWidget.cpp` |
| `src/Widgets/PopupWidget.h` |
| `src/Widgets/ScrollBar.cpp` |
| `src/Widgets/ScrollBar.h` |
| `src/Widgets/Splitter.h` |
