# 逆向工作总账（自动生成，勿手改）

> 生成:`python3 tools/re/coverage.py --write`(或 `--ledger` 只打印)。
> 分母 = 语料 `.text` 内 38748 条(排除 PLT/数据);
> 同一件事有两个量纲 —— **函数数**与**字节数**,两者差一倍以上,所以下表两列都给。

## 1. 四状态口径

| 状态 | 判据 |
|---|---|
| 真实现 | 函数定义紧邻注释里带出处,且函数体去掉注释/空白后 >40 字符 |
| 半成品 | 带出处,但函数体近乎空壳(只有注释 / `Q_UNUSED`) |
| 引用档 | 地址只在别处被引用(接口声明、调用点、`cited` 注释),没有本函数定义 |
| 未触及 | 地址不出现在 `src/` 任何文件 |

**已知盲区(不修,只声明)**:只枚举 `Class::method` 与 `Class::~Class`;自由函数、文件内 `static` 函数(如 `Utility/Format.cpp` 的 `formatDuration`)未计入 → **真实现/半成品两档略偏低**(数量级为数十,不影响量级判断)。

## 2. 总账

| 状态 | 函数 | 函数占比 | 字节 | 字节占比 |
|---|---:|---:|---:|---:|
| 真实现 | 1150 | 2.97% | 557224 | 7.26% |
| 半成品 | 34 | 0.09% | 14217 | 0.19% |
| 引用档 | 2307 | 5.95% | 817642 | 10.66% |
| 未触及(真工作) | 20251 | 52.26% | 5291050 | 68.97% |
| 异常清理块(非函数) | 13937 | 35.97% | 768955 | 10.02% |
| Qt 元数据桩(非逆向对象) | 1069 | 2.76% | 222347 | 2.90% |
| **合计** | **38748** | 100% | **7671435** | 100% |
| **真工作分母** | **23742** | — | — | — |

> 真工作分母 = 合计 − 异常清理块 − Qt 元数据桩。「未触及(真工作)」一栏才是真正的待办量。

## 3. 按文件（有落点的）

`未触及` 无法按文件分(它没有落点),故只列三档。

| 文件 | 真实现 | 半成品 | 引用档 |
|---|---:|---:|---:|
| `src/Terminal/Screen.cpp` | 132 | 3 | 131 |
| `src/Terminal/Screen.h` | 114 | 3 | 95 |
| `src/Terminal/TerminalCore.cpp` | 82 | 0 | 19 |
| `src/Terminal/TerminalCore.h` | 82 | 0 | 13 |
| `src/Widgets/Controls/TabGroup.cpp` | 46 | 1 | 28 |
| `src/Widgets/Controls/TabGroup.h` | 44 | 1 | 32 |
| `src/Windows/Mux/MuxPaneGroup.cpp` | 45 | 0 | 38 |
| `src/Widgets/Settings/TriggerPageFace.cpp` | 42 | 1 | 36 |
| `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 | 35 |
| `src/Windows/Kit/KitWindowAssemblyFace.cpp` | 42 | 0 | 48 |
| `src/Widgets/Dialogs/TriggerDialogFace.h` | 35 | 0 | 24 |
| `src/Widgets/Dialogs/TriggerDialogFace.cpp` | 34 | 0 | 33 |
| `src/Windows/Mux/MuxWindow.cpp` | 34 | 0 | 48 |
| `src/Windows/Kit/KitWindowFace.h` | 33 | 0 | 23 |
| `src/Editor/Engine/SuperKeymap.cpp` | 32 | 0 | 36 |
| `src/Windows/Mux/MuxPaneGroup.h` | 32 | 0 | 11 |
| `src/Sessions/Commanders/SuperCommander.cpp` | 27 | 0 | 27 |
| `src/Windows/Mux/MuxWindow.h` | 26 | 0 | 23 |
| `src/App/StateStore.cpp` | 24 | 0 | 25 |
| `src/Editor/Engine/EditorEngine.cpp` | 22 | 0 | 501 |
| `src/Widgets/Settings/SettingsPageFace.cpp` | 22 | 0 | 20 |
| `src/Widgets/Settings/SettingsPageFace.h` | 22 | 0 | 20 |
| `src/App/StartupChain.cpp` | 21 | 0 | 40 |
| `src/Sessions/Core/WorkspaceLoader.cpp` | 20 | 0 | 38 |
| `src/Windows/Kit/KitWindowAssemblyFace.h` | 20 | 0 | 14 |
| `src/App/StateStore.h` | 18 | 0 | 24 |
| `src/Editor/Config/CGlobalConfigFace.h` | 18 | 0 | 22 |
| `src/Sessions/Transfers/Modem.cpp` | 18 | 0 | 14 |
| `src/Sessions/Transfers/Modem.h` | 17 | 1 | 4 |
| `src/Sessions/Transfers/XYModem.h` | 17 | 1 | 3 |
| `src/Sessions/Core/WorkspaceLoader.h` | 17 | 0 | 31 |
| `src/Sessions/Transfers/XYModem.cpp` | 17 | 0 | 0 |
| `src/Windows/Kit/KitBar.cpp` | 17 | 0 | 13 |
| `src/Windows/Kit/KitDockFace.cpp` | 17 | 0 | 18 |
| `src/Windows/Kit/KitWindowFactory.cpp` | 17 | 0 | 4 |
| `src/Windows/Mux/MuxPaneView.h` | 16 | 0 | 14 |
| `src/Actions/ActionFactory.cpp` | 15 | 0 | 3 |
| `src/App/StartupChain.h` | 14 | 0 | 17 |
| `src/Editor/Config/CGlobalConfigFace.cpp` | 14 | 0 | 14 |
| `src/Editor/Engine/SuperKeymap.h` | 14 | 0 | 22 |
| `src/Widgets/Views/LockScreenFace.cpp` | 12 | 2 | 15 |
| `src/Editor/Config/DeepEngineFace.cpp` | 13 | 0 | 19 |
| `src/Editor/Config/DeepEngineFace.h` | 13 | 0 | 19 |
| `src/Sessions/Transfers/ZModem.cpp` | 13 | 0 | 4 |
| `src/Widgets/Views/LockScreenFace.h` | 11 | 2 | 4 |
| `src/Windows/Kit/KitDockFace.h` | 13 | 0 | 10 |
| `src/App/SuperApplicationFace.cpp` | 12 | 0 | 29 |
| `src/Editor/Config/KitRecentHistory.cpp` | 12 | 0 | 21 |
| `src/Sessions/Bridges/ProxyCommandSocket.h` | 12 | 0 | 12 |
| `src/Windows/Kit/KitWindowFactory.h` | 12 | 0 | 23 |
| `src/Windows/Mux/MuxPaneView.cpp` | 12 | 0 | 11 |
| `src/Actions/ToolBarBuilder.cpp` | 11 | 0 | 6 |
| `src/Sessions/Bridges/ProxyCommandSocket.cpp` | 11 | 0 | 14 |
| `src/Sessions/Transfers/ModemProcess.h` | 10 | 1 | 0 |
| `src/Widgets/Controls/SearchEditFace.cpp` | 10 | 1 | 10 |
| `src/Widgets/Controls/SearchEditFace.h` | 10 | 1 | 10 |
| `src/App/JsEngine.h` | 10 | 0 | 2 |
| `src/Sessions/Bridges/TcpBridge.cpp` | 10 | 0 | 13 |
| `src/Sessions/Bridges/TelnetBridge.h` | 10 | 0 | 10 |
| `src/Actions/ToolBarBuilder.h` | 9 | 0 | 8 |
| `src/App/SuperApplicationFace.h` | 9 | 0 | 12 |
| `src/Editor/Engine/CodecMemo.cpp` | 9 | 0 | 24 |
| `src/Editor/Engine/CodecMemo.h` | 9 | 0 | 10 |
| `src/Editor/Engine/KeymapEngine.h` | 9 | 0 | 7 |
| `src/Sessions/Bridges/TcpBridge.h` | 9 | 0 | 10 |
| `src/Sessions/Transfers/ModemProcess.cpp` | 8 | 1 | 0 |
| `src/Widgets/Controls/SplitterGroup.h` | 9 | 0 | 13 |
| `src/Widgets/Views/TextViewConfig.cpp` | 9 | 0 | 33 |
| `src/Windows/Kit/KitBar.h` | 9 | 0 | 8 |
| `src/App/JsEngine.cpp` | 8 | 0 | 2 |
| `src/Editor/Config/TerminalConfigSignalFace.cpp` | 6 | 2 | 3 |
| `src/Editor/Engine/KeymapEngine.cpp` | 8 | 0 | 7 |
| `src/Sessions/Bridges/TelnetBridge.cpp` | 8 | 0 | 12 |
| `src/Sessions/Core/SuperSessionPrivate.cpp` | 8 | 0 | 45 |
| `src/Sessions/Transfers/ZModem.h` | 8 | 0 | 0 |
| `src/Sessions/Transports/TelnetSession.h` | 8 | 0 | 9 |
| `src/Widgets/Controls/CompleterFace.cpp` | 6 | 2 | 1 |
| `src/Actions/ActionFactory.h` | 7 | 0 | 2 |
| `src/Actions/SlipButtonFace.cpp` | 7 | 0 | 7 |
| `src/Actions/SlipButtonFace.h` | 7 | 0 | 2 |
| `src/Sessions/Core/SuperSessionPrivate.h` | 7 | 0 | 35 |
| `src/Widgets/Controls/CompleterFace.h` | 5 | 2 | 0 |
| `src/Windows/Mux/MuxPane.h` | 7 | 0 | 1 |
| `src/Actions/ActionRegistryFace.h` | 6 | 0 | 13 |
| `src/Editor/Config/ConfigProfilePaths.cpp` | 6 | 0 | 3 |
| `src/Sessions/Commanders/TelnetCommander.cpp` | 6 | 0 | 18 |
| `src/Widgets/Dialogs/OneKeyDialogBuild.cpp` | 5 | 1 | 9 |
| `src/App/ApplicationTheme.cpp` | 5 | 0 | 10 |
| `src/App/ApplicationTheme.h` | 5 | 0 | 1 |
| `src/Editor/Config/CTerminalConfig.cpp` | 5 | 0 | 7 |
| `src/Editor/Engine/MatchEngine.h` | 5 | 0 | 27 |
| `src/Sessions/Commanders/TelnetCommander.h` | 5 | 0 | 11 |
| `src/Widgets/Controls/SafeEditBehavior.cpp` | 5 | 0 | 1 |
| `src/Widgets/Controls/SplitterGroup.cpp` | 5 | 0 | 9 |
| `src/Widgets/Dialogs/ExpectUsernameFill.h` | 5 | 0 | 6 |
| `src/Widgets/Dialogs/NameDialogFace.cpp` | 5 | 0 | 3 |
| `src/Widgets/Dialogs/NameDialogFace.h` | 5 | 0 | 3 |
| `src/Actions/ActionRegistryFace.cpp` | 4 | 0 | 13 |
| `src/Actions/SlipButtonAnimation.cpp` | 4 | 0 | 0 |
| `src/Editor/Config/CTerminalConfig.h` | 4 | 0 | 4 |
| `src/Editor/Engine/MarkersStore.h` | 4 | 0 | 134 |
| `src/Editor/Engine/ModTrack.h` | 4 | 0 | 38 |
| `src/Widgets/Bars/BarFaces.cpp` | 4 | 0 | 6 |
| `src/Widgets/Bars/BarFaces.h` | 4 | 0 | 6 |
| `src/Widgets/Bars/BreadCrumbFace.cpp` | 4 | 0 | 4 |
| `src/Widgets/Bars/BreadCrumbFace.h` | 4 | 0 | 4 |
| `src/Widgets/Bars/QuickBarRefresh.h` | 4 | 0 | 3 |
| `src/Widgets/Bars/StatusBarFace.cpp` | 4 | 0 | 1 |
| `src/Widgets/Bars/StatusBarFace.h` | 4 | 0 | 0 |
| `src/Widgets/Dialogs/ExpectUsernameFill.cpp` | 4 | 0 | 6 |
| `src/Widgets/Dialogs/InsertFileDialogFace.cpp` | 3 | 1 | 2 |
| `src/Widgets/Dialogs/InsertFileDialogFace.h` | 3 | 1 | 2 |
| `src/Widgets/Dialogs/OneKeyLockLeg.h` | 4 | 0 | 0 |
| `src/Widgets/Dialogs/OneKeyMoveLeg.h` | 4 | 0 | 4 |
| `src/Widgets/Dialogs/ProfileDialogFace.cpp` | 2 | 2 | 5 |
| `src/Widgets/Dialogs/ProfileDialogFace.h` | 2 | 2 | 5 |
| `src/Widgets/Dialogs/SessionDialogFace.cpp` | 4 | 0 | 6 |
| `src/Widgets/Dialogs/SessionDialogFace.h` | 4 | 0 | 4 |
| `src/Widgets/Dialogs/SyncInputDialogFace.cpp` | 3 | 1 | 2 |
| `src/Widgets/Dialogs/SyncInputDialogFace.h` | 3 | 1 | 2 |
| `src/Widgets/Panes/PaneVariantCast.cpp` | 3 | 1 | 17 |
| `src/Widgets/Panes/ViewBase.h` | 4 | 0 | 25 |
| `src/Widgets/Settings/SettingsFace.cpp` | 4 | 0 | 6 |
| `src/Widgets/Views/TextViewConnectSignals.cpp` | 4 | 0 | 7 |
| `src/Widgets/Views/TextViewCore.cpp` | 4 | 0 | 11 |
| `src/Widgets/Views/TextViewIndentEmit.cpp` | 4 | 0 | 4 |
| `src/Widgets/Views/TextViewMarginFace.cpp` | 4 | 0 | 0 |
| `src/Widgets/Views/TextViewMargins.cpp` | 4 | 0 | 0 |
| `src/Widgets/Views/TextViewTermOps.cpp` | 4 | 0 | 1 |
| `src/Windows/Kit/MainWindowFace.h` | 4 | 0 | 13 |
| `src/Actions/SlipButtonBusyText.h` | 3 | 0 | 0 |
| `src/Actions/SlipButtonToggle.h` | 3 | 0 | 0 |
| `src/App/ThemeIcons.cpp` | 3 | 0 | 3 |
| `src/App/ThemeIcons.h` | 3 | 0 | 1 |
| `src/Editor/Config/CGlobalConfigBaseCtor.cpp` | 3 | 0 | 4 |
| `src/Editor/Config/CTerminalConfigDtor.cpp` | 3 | 0 | 2 |
| `src/Editor/Engine/EditorContext.h` | 3 | 0 | 119 |
| `src/Editor/Engine/EditorEngine.h` | 3 | 0 | 1 |
| `src/Sessions/Bridges/SessionProtocol.h` | 3 | 0 | 9 |
| `src/Sessions/Commanders/SuperCommander.h` | 3 | 0 | 0 |
| `src/Sessions/Core/SuperSession.h` | 3 | 0 | 2 |
| `src/Sessions/Transports/TelnetSession.cpp` | 3 | 0 | 3 |
| `src/Widgets/Bars/MenuItemWidget.h` | 3 | 0 | 2 |
| `src/Widgets/Bars/QuickBarRefresh.cpp` | 3 | 0 | 4 |
| `src/Widgets/Bars/QuickDialogSlots.cpp` | 3 | 0 | 6 |
| `src/Widgets/Bars/QuickGroupAction.h` | 3 | 0 | 0 |
| `src/Widgets/Bars/QuickUuidRun.cpp` | 3 | 0 | 8 |
| `src/Widgets/Controls/SearchEditMatch.h` | 3 | 0 | 0 |
| `src/Widgets/Dialogs/FocusModeDialogFace.cpp` | 2 | 1 | 2 |
| `src/Widgets/Dialogs/FocusModeDialogFace.h` | 2 | 1 | 2 |
| `src/Widgets/Dialogs/HighlightTextDialogFace.cpp` | 2 | 1 | 1 |
| `src/Widgets/Dialogs/HighlightTextDialogFace.h` | 2 | 1 | 1 |
| `src/Widgets/Dialogs/OneKeyDeleteRow.cpp` | 3 | 0 | 3 |
| `src/Widgets/Dialogs/OneKeyDeleteRow.h` | 3 | 0 | 4 |
| `src/Widgets/Dialogs/OneKeyDialogPages.cpp` | 2 | 1 | 2 |
| `src/Widgets/Dialogs/OneKeyLockLeg.cpp` | 3 | 0 | 1 |
| `src/Widgets/Dialogs/PlaySoundDialogFace.cpp` | 2 | 1 | 0 |
| `src/Widgets/Dialogs/PlaySoundDialogFace.h` | 2 | 1 | 2 |
| `src/Widgets/Dialogs/RemoteFileDialogFace.cpp` | 3 | 0 | 0 |
| `src/Widgets/Dialogs/RemoteFileDialogFace.h` | 3 | 0 | 0 |
| `src/Widgets/Dialogs/SessionGroupDialogFace.cpp` | 2 | 1 | 1 |
| `src/Widgets/Dialogs/SessionGroupDialogFace.h` | 2 | 1 | 1 |
| `src/Widgets/Dialogs/SessionTriggerDialogFace.cpp` | 2 | 1 | 2 |
| `src/Widgets/Dialogs/SessionTriggerDialogFace.h` | 2 | 1 | 2 |
| `src/Widgets/Dialogs/SettingDialogFace.cpp` | 2 | 1 | 0 |
| `src/Widgets/Dialogs/SettingDialogFace.h` | 2 | 1 | 0 |
| `src/Widgets/Dialogs/TextMarkDialogFace.cpp` | 3 | 0 | 6 |
| `src/Widgets/Dialogs/TitleLabelBuild.h` | 3 | 0 | 0 |
| `src/Widgets/Dialogs/TriggerActionDialogFace.cpp` | 2 | 1 | 1 |
| `src/Widgets/Dialogs/TriggerActionDialogFace.h` | 2 | 1 | 1 |
| `src/Widgets/Settings/SettingsFace.h` | 3 | 0 | 0 |
| `src/Widgets/Views/TextViewAutoCompleteTimer.cpp` | 2 | 1 | 1 |
| `src/Widgets/Views/TextViewOptionChanged.cpp` | 3 | 0 | 10 |
| `src/Widgets/Views/TextViewSave.cpp` | 2 | 1 | 8 |
| `src/Actions/SlipButtonAnimation.h` | 2 | 0 | 0 |
| `src/Actions/SlipButtonBusy.h` | 2 | 0 | 0 |
| `src/Actions/SlipButtonToggle.cpp` | 2 | 0 | 0 |
| `src/Editor/Engine/ENodes.h` | 2 | 0 | 51 |
| `src/Editor/Engine/MatchEngine.cpp` | 2 | 0 | 15 |
| `src/Sessions/Transfers/XModem.cpp` | 2 | 0 | 1 |
| `src/Sessions/Transfers/YModem.cpp` | 2 | 0 | 1 |
| `src/Sessions/Transports/SshSession.cpp` | 2 | 0 | 3 |
| `src/Utility/DirScanerFace.h` | 2 | 0 | 0 |
| `src/Utility/Format.cpp` | 2 | 0 | 0 |
| `src/Utility/Format.h` | 2 | 0 | 0 |
| `src/Widgets/Bars/AddressBarFace.cpp` | 2 | 0 | 3 |
| `src/Widgets/Bars/AddressBarFace.h` | 2 | 0 | 3 |
| `src/Widgets/Bars/KingMenuBar.h` | 2 | 0 | 0 |
| `src/Widgets/Bars/QuickBarWire.h` | 2 | 0 | 3 |
| `src/Widgets/Bars/QuickDialogSlots.h` | 2 | 0 | 6 |
| `src/Widgets/Bars/QuickLabelHeap.h` | 2 | 0 | 2 |
| `src/Widgets/Bars/QuickUuidRun.h` | 2 | 0 | 8 |
| `src/Widgets/Controls/HoverButtonFace.cpp` | 2 | 0 | 0 |
| `src/Widgets/Controls/HoverButtonFace.h` | 2 | 0 | 0 |
| `src/Widgets/Controls/HtmlListFace.cpp` | 2 | 0 | 1 |
| `src/Widgets/Controls/SearchEditMatch.cpp` | 2 | 0 | 1 |
| `src/Widgets/Dialogs/EnvironmentDialogFace.cpp` | 2 | 0 | 4 |
| `src/Widgets/Dialogs/EnvironmentDialogFace.h` | 2 | 0 | 5 |
| `src/Widgets/Dialogs/FilterPaneConnect.h` | 2 | 0 | 5 |
| `src/Widgets/Dialogs/LogDialogFace.cpp` | 1 | 1 | 3 |
| `src/Widgets/Dialogs/LogDialogFace.h` | 1 | 1 | 0 |
| `src/Widgets/Dialogs/MasterPasswordDialogFace.cpp` | 1 | 1 | 3 |
| `src/Widgets/Dialogs/MasterPasswordDialogFace.h` | 1 | 1 | 0 |
| `src/Widgets/Dialogs/OneKeyConfirm.h` | 2 | 0 | 6 |
| `src/Widgets/Dialogs/OneKeyDialogPages.h` | 2 | 0 | 4 |
| `src/Widgets/Dialogs/OneKeyDialogTabChanged.h` | 2 | 0 | 6 |
| `src/Widgets/Dialogs/OneKeyDuplicateCmd.cpp` | 2 | 0 | 4 |
| `src/Widgets/Dialogs/OneKeyDuplicateCmd.h` | 2 | 0 | 4 |
| `src/Widgets/Dialogs/OneKeyMoveLeg.cpp` | 2 | 0 | 3 |
| `src/Widgets/Dialogs/OneKeySessionTree.h` | 2 | 0 | 8 |
| `src/Widgets/Dialogs/PasswordDialogFace.cpp` | 1 | 1 | 2 |
| `src/Widgets/Dialogs/PasswordDialogFace.h` | 1 | 1 | 0 |
| `src/Widgets/Dialogs/PasteDialogBuild.h` | 2 | 0 | 1 |
| `src/Widgets/Dialogs/PasteDialogFace.cpp` | 1 | 1 | 4 |
| `src/Widgets/Dialogs/PasteDialogFace.h` | 1 | 1 | 0 |
| `src/Widgets/Dialogs/PlaySoundLoad.h` | 2 | 0 | 2 |
| `src/Widgets/Dialogs/QuickDialogFace.cpp` | 1 | 1 | 3 |
| `src/Widgets/Dialogs/QuickDialogFace.h` | 1 | 1 | 0 |
| `src/Widgets/Dialogs/RunToolDialogFace.cpp` | 2 | 0 | 5 |
| `src/Widgets/Dialogs/RunToolDialogFace.h` | 2 | 0 | 5 |
| `src/Widgets/Dialogs/TextMarkDialogFace.h` | 2 | 0 | 2 |
| `src/Widgets/Dialogs/TitleLabelBuild.cpp` | 2 | 0 | 0 |
| `src/Widgets/Dialogs/TunnelDialogFace.cpp` | 2 | 0 | 0 |
| `src/Widgets/Dialogs/WindowOpacityDialogFace.cpp` | 2 | 0 | 0 |
| `src/Widgets/Dialogs/WindowOpacityDialogFace.h` | 2 | 0 | 0 |
| `src/Widgets/Dialogs/WindowsTableSync.h` | 2 | 0 | 0 |
| `src/Widgets/Panes/SessionPane.h` | 2 | 0 | 19 |
| `src/Widgets/Views/DragMimeMetatypes.cpp` | 2 | 0 | 0 |
| `src/Widgets/Views/SshAuthPage.h` | 2 | 0 | 0 |
| `src/Widgets/Views/TextView.h` | 2 | 0 | 16 |
| `src/Widgets/Views/TextViewBufSub.cpp` | 2 | 0 | 0 |
| `src/Widgets/Views/TextViewRegister.cpp` | 2 | 0 | 0 |
| `src/Windows/Kit/MainWindowFace.cpp` | 2 | 0 | 7 |
| `src/Windows/Mux/MuxPane.cpp` | 2 | 0 | 0 |
| `src/Windows/Mux/MuxPaneJs.h` | 2 | 0 | 0 |
| `src/Actions/SlipButtonBusy.cpp` | 1 | 0 | 0 |
| `src/Actions/SlipButtonBusyText.cpp` | 1 | 0 | 0 |
| `src/Actions/SlipButtonPaint.h` | 1 | 0 | 0 |
| `src/App/IconFactory.h` | 1 | 0 | 1 |
| `src/Editor/Config/CKitConfigFace.cpp` | 1 | 0 | 2 |
| `src/Editor/Config/CKitConfigFace.h` | 1 | 0 | 2 |
| `src/Editor/Config/RecentListAccessors.h` | 1 | 0 | 5 |
| `src/Editor/Engine/OnigSearch.cpp` | 1 | 0 | 6 |
| `src/Editor/Engine/OnigSearch.h` | 1 | 0 | 3 |
| `src/Sessions/Bridges/SshBridge.cpp` | 1 | 0 | 9 |
| `src/Sessions/Core/FileOps.h` | 1 | 0 | 23 |
| `src/Sessions/Core/SessionLoggerOp.h` | 1 | 0 | 14 |
| `src/Sessions/Core/SuperSession.cpp` | 1 | 0 | 11 |
| `src/Sessions/Transports/SshSocketFace.cpp` | 1 | 0 | 1 |
| `src/Sessions/Transports/SshSocketFace.h` | 1 | 0 | 2 |
| `src/Stubs/gen_stubs.cpp` | 1 | 0 | 0 |
| `src/Terminal/MarkerTooltipGate.cpp` | 1 | 0 | 1 |
| `src/Terminal/TermViewFace.h` | 1 | 0 | 0 |
| `src/Utility/FileWatcherFace.h` | 1 | 0 | 0 |
| `src/Widgets/Bars/AppletBarFace.cpp` | 1 | 0 | 0 |
| `src/Widgets/Bars/AppletBarFace.h` | 1 | 0 | 1 |
| `src/Widgets/Bars/MenuItemWidget.cpp` | 1 | 0 | 0 |
| `src/Widgets/Bars/MonoLogoButtons.h` | 1 | 0 | 0 |
| `src/Widgets/Bars/PatternTableFill.h` | 1 | 0 | 0 |
| `src/Widgets/Bars/QuickCommands.h` | 1 | 0 | 2 |
| `src/Widgets/Bars/QuickGroupAction.cpp` | 1 | 0 | 0 |
| `src/Widgets/Bars/TabPropHash.h` | 1 | 0 | 0 |
| `src/Widgets/Controls/BrowseEditParts.cpp` | 1 | 0 | 3 |
| `src/Widgets/Controls/BrowseEditParts.h` | 1 | 0 | 0 |
| `src/Widgets/Controls/CollapseAnimation.cpp` | 1 | 0 | 0 |
| `src/Widgets/Controls/CompleteModelFace.h` | 1 | 0 | 1 |
| `src/Widgets/Controls/CrumbEditFace.cpp` | 1 | 0 | 0 |
| `src/Widgets/Controls/CrumbEditFace.h` | 1 | 0 | 1 |
| `src/Widgets/Controls/HtmlListFace.h` | 1 | 0 | 1 |
| `src/Widgets/Controls/ListViewFace.cpp` | 1 | 0 | 5 |
| `src/Widgets/Controls/ListViewFace.h` | 1 | 0 | 3 |
| `src/Widgets/Controls/SideButtonFace.cpp` | 1 | 0 | 1 |
| `src/Widgets/Controls/SideButtonFace.h` | 1 | 0 | 1 |
| `src/Widgets/Controls/SwitchButtonFace.cpp` | 1 | 0 | 2 |
| `src/Widgets/Controls/SwitchButtonFace.h` | 1 | 0 | 1 |
| `src/Widgets/Dialogs/DefaultEditorDialogFace.cpp` | 1 | 0 | 0 |
| `src/Widgets/Dialogs/DefaultEditorDialogFace.h` | 1 | 0 | 4 |
| `src/Widgets/Dialogs/ExpectFormSave.cpp` | 1 | 0 | 6 |
| `src/Widgets/Dialogs/ExpectFormSave.h` | 1 | 0 | 6 |
| `src/Widgets/Dialogs/FilterPaneConnect.cpp` | 1 | 0 | 5 |
| `src/Widgets/Dialogs/HelpDialogFace.cpp` | 1 | 0 | 0 |
| `src/Widgets/Dialogs/HelpDialogFace.h` | 1 | 0 | 0 |
| `src/Widgets/Dialogs/MsgBoxFace.cpp` | 1 | 0 | 1 |
| `src/Widgets/Dialogs/MsgBoxFace.h` | 1 | 0 | 0 |
| `src/Widgets/Dialogs/OneKeyConfirm.cpp` | 1 | 0 | 6 |
| `src/Widgets/Dialogs/OneKeyDialogBuild.h` | 1 | 0 | 2 |
| `src/Widgets/Dialogs/OneKeyOpenNameDialog.cpp` | 1 | 0 | 6 |
| `src/Widgets/Dialogs/OneKeyOpenNameDialog.h` | 1 | 0 | 6 |
| `src/Widgets/Dialogs/OneKeyPageEnable.cpp` | 1 | 0 | 1 |
| `src/Widgets/Dialogs/OneKeyPageEnable.h` | 1 | 0 | 0 |
| `src/Widgets/Dialogs/OneKeySessionTree.cpp` | 1 | 0 | 9 |
| `src/Widgets/Dialogs/PlaySoundLoad.cpp` | 1 | 0 | 2 |
| `src/Widgets/Dialogs/PlaySoundWidget.cpp` | 1 | 0 | 3 |
| `src/Widgets/Dialogs/SshAuthTabBuild.cpp` | 1 | 0 | 4 |
| `src/Widgets/Dialogs/SshAuthTabBuild.h` | 1 | 0 | 4 |
| `src/Widgets/Dialogs/TableItemDialogFace.cpp` | 1 | 0 | 0 |
| `src/Widgets/Dialogs/TableItemDialogFace.h` | 1 | 0 | 0 |
| `src/Widgets/Panes/OutputPane.h` | 1 | 0 | 9 |
| `src/Widgets/Settings/EditPanelBehavior.cpp` | 1 | 0 | 13 |
| `src/Widgets/Settings/EditPanelBehavior.h` | 0 | 1 | 0 |
| `src/Widgets/Settings/PasteSettingsPageFace.cpp` | 1 | 0 | 1 |
| `src/Widgets/Settings/PasteSettingsPageFace.h` | 1 | 0 | 1 |
| `src/Widgets/Settings/TriggerCommandConfig.h` | 1 | 0 | 1 |
| `src/Widgets/Splitter.cpp` | 1 | 0 | 0 |
| `src/Widgets/Splitter.h` | 1 | 0 | 0 |
| `src/Widgets/Views/FileLoadProgressBar.cpp` | 1 | 0 | 2 |
| `src/Widgets/Views/ItemDecoratorScript.h` | 1 | 0 | 1 |
| `src/Widgets/Views/TerminalPixmapGet.cpp` | 1 | 0 | 1 |
| `src/Widgets/Views/TerminalView.cpp` | 1 | 0 | 1 |
| `src/Widgets/Views/TextViewAboutToCopy.cpp` | 1 | 0 | 1 |
| `src/Widgets/Views/TextViewHighlightSel.cpp` | 1 | 0 | 2 |
| `src/Widgets/Views/TextViewUiRefresh.cpp` | 1 | 0 | 25 |
| `src/Windows/Kit/BarPaneTitleRegistry.cpp` | 1 | 0 | 1 |
| `src/Windows/Mux/MuxPaneJs.cpp` | 1 | 0 | 0 |

## 4. 未触及池（按体积降序前 50，下一批候选）

| 地址 | 语料名 | 字节 |
|---|---|---:|
| `00a418c4` | `s_line_caret_remote_a418c4` | 37951 |
| `00b6f940` | `FUN_00b6f940` | 19043 |
| `00a96e50` | `FUN_00a96e50` | 18517 |
| `00b64410` | `FUN_00b64410` | 16807 |
| `00b75a50` | `FUN_00b75a50` | 15761 |
| `00b6a690` | `FUN_00b6a690` | 13667 |
| `0057196a` | `s_transfer_localFileSystem_57196a` | 12007 |
| `00535d00` | `s_terminal_ansiBrightMagenta_535d00` | 11834 |
| `00adaac0` | `FUN_00adaac0` | 11459 |
| `00bd6630` | `FUN_00bd6630` | 10955 |
| `008f3a74` | `FUN_008f3a74` | 10735 |
| `00ac1ef0` | `FUN_00ac1ef0` | 10516 |
| `007907ec` | `FUN_007907ec` | 10061 |
| `00bddb40` | `FUN_00bddb40` | 9775 |
| `00bd9170` | `FUN_00bd9170` | 9760 |
| `0058722a` | `s_transfer_currentItemName_58722a` | 9233 |
| `005ffd00` | `FUN_005ffd00` | 9218 |
| `00bbbbd0` | `FUN_00bbbbd0` | 9093 |
| `00bbe010` | `FUN_00bbe010` | 9053 |
| `00636f96` | `qmap_insert_string_string` | 8808 |
| `00598cc8` | `FUN_00598cc8` | 8808 |
| `00bdb7d0` | `FUN_00bdb7d0` | 8732 |
| `00ac4960` | `FUN_00ac4960` | 8724 |
| `005d28b6` | `FUN_005d28b6` | 8699 |
| `00aca5f0` | `FUN_00aca5f0` | 8564 |
| `00963d50` | `FUN_00963d50` | 8532 |
| `00ace3a0` | `FUN_00ace3a0` | 8417 |
| `00bc2bf0` | `FUN_00bc2bf0` | 8342 |
| `006ac4e2` | `FUN_006ac4e2` | 8311 |
| `009312ce` | `FUN_009312ce` | 8224 |
| `006bb240` | `FUN_006bb240` | 7992 |
| `00b31550` | `FUN_00b31550` | 7924 |
| `00a18220` | `ExpectTask_dtor_deleting` | 7831 |
| `00a1a0c0` | `ExpectTask_dtor` | 7815 |
| `008b0530` | `FUN_008b0530` | 7767 |
| `005d0a4e` | `FUN_005d0a4e` | 7738 |
| `00b687b0` | `FUN_00b687b0` | 7731 |
| `00b509a0` | `FUN_00b509a0` | 7703 |
| `00568022` | `pattern_table_fill_rows` | 7640 |
| `00ac6c70` | `kitty_input_state_advance` | 7539 |
| `0091b3d6` | `FUN_0091b3d6` | 7500 |
| `00ac0120` | `kitty_csi_dispatch` | 7395 |
| `00549240` | `s_session_protocol_549240` | 7347 |
| `008b5f04` | `FUN_008b5f04` | 7331 |
| `0053b7ce` | `qmap_freetree_2strings` | 7250 |
| `0066eab8` | `FUN_0066eab8` | 7245 |
| `00670706` | `FUN_00670706` | 7176 |
| `00900ed0` | `MediaCenter_dtor` | 7140 |
| `008ff2f0` | `MediaCenter_dtor_deleting` | 7135 |
| `0064e72a` | `FUN_0064e72a` | 7107 |

## 5. RTTI 类清单（380 个：已建 252 / 未建 128）

> 类名来自 `tools/re/data/rtti_classes.txt`（typeinfo 扫出，**含上游类**）
> 上游类（Scintilla 的 `RunStyles*`/`GapBuffer*`/`UPartitioning`、
> universalchardet 的 `ns*Prober`、标准库类型）**不是逆向目标**，
> 它们出现在此表只表示「二进制里有多态类」，不代表欠债。
> 已建 = 我方有同名（或去 `Face` 后缀同名）的声明文件。
> 后两列是**文件级**计数：一个文件装多个类时(如 `TriggerPageFace.h` 装 13 个)，
> 这几个类会显示同一组数字 —— 二进制里无法把地址反推到具体类，故不伪造类级数字。

| 类 | 文件 | 该文件真实现 | 该文件半成品 |
|---|---|---:|---:|
| `AddressBar` | `src/Widgets/Bars/AddressBarFace.h` | 2 | 0 |
| `AddressListModel` | `src/Widgets/Views/AddressListModelFace.h` | 0 | 0 |
| `AppletBar` | `src/Widgets/Bars/AppletBarFace.h` | 1 | 0 |
| `ApplicationTheme` | `src/App/ApplicationTheme.h` | 5 | 0 |
| `BreadButton` | `src/Widgets/Controls/BreadButtonFace.h` | 0 | 0 |
| `BreadCrumb` | `src/Widgets/Bars/BreadCrumbFace.h` | 4 | 0 |
| `BreadMenu` | `src/Widgets/Dialogs/ZeroFieldDialogs.h` | 0 | 0 |
| `ButtonBar` | `src/Widgets/Bars/ButtonBarFace.h` | 0 | 0 |
| `ButtonBarPanel` | `src/Widgets/Bars/ButtonBarPanelFace.h` | 0 | 0 |
| `CEditorConfig` | `src/Editor/Config/CEditorConfigFace.h` | 0 | 0 |
| `CGlobalConfig` | `src/Editor/Config/CGlobalConfigFace.h` | 18 | 0 |
| `CKitConfig` | `src/Editor/Config/CKitConfigFace.h` | 1 | 0 |
| `CTerminalConfig` | `src/Editor/Config/CTerminalConfig.h` | 4 | 0 |
| `CaptureGroupsButton` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `CategoryPage` | `src/Widgets/Settings/CategoryPageFace.h` | 0 | 0 |
| `CategoryTree` | `src/Widgets/Views/CategoryTreeFace.h` | 0 | 0 |
| `CheckDelegate` | `src/Widgets/Controls/ThinControls.h` | 0 | 0 |
| `CheckEditor` | `src/Widgets/Controls/DelegateControls.h` | 0 | 0 |
| `CheckList` | `src/Widgets/Controls/CheckListFace.h` | 0 | 0 |
| `CheckListPanel` | `src/Widgets/Controls/PanelSubclasses.h` | 0 | 0 |
| `CloseButtonAction` | `src/Actions/CloseButtonActionFace.h` | 0 | 0 |
| `ColorButton` | `src/Widgets/Controls/ColorButtonFace.h` | 0 | 0 |
| `ComboBox` | `src/Widgets/Controls/ComboBoxFace.h` | 0 | 0 |
| `CommandPalette` | `src/Widgets/Controls/CommandPaletteFace.h` | 0 | 0 |
| `CommanderRobot` | `src/Sessions/Commanders/CommanderRobotFace.h` | 0 | 0 |
| `CompleteList` | `src/Widgets/Controls/CompleteListFace.h` | 0 | 0 |
| `CompleteModel` | `src/Widgets/Controls/CompleteModelFace.h` | 1 | 0 |
| `Completer` | `src/Widgets/Controls/CompleterFace.h` | 5 | 2 |
| `ConnectionTriggerPage` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `CountWidgetAction` | `src/Actions/ToolbarWidgetActions.h` | 0 | 0 |
| `CustomLinkTriggerPage` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `CustomMenuTriggerPage` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `CyclicMemoryPool` | `src/Utility/CyclicMemoryPoolFace.h` | 0 | 0 |
| `DefaultEditorDialog` | `src/Widgets/Dialogs/DefaultEditorDialogFace.h` | 1 | 0 |
| `DirScaner` | `src/Utility/DirScanerFace.h` | 2 | 0 |
| `DoubleSpinBox` | `src/Widgets/Controls/SpinBoxFaces.h` | 0 | 0 |
| `DynamicLibrary` | `src/Utility/DynamicLibraryFaces.h` | 0 | 0 |
| `DynamicLibraryImpl` | `src/Utility/DynamicLibraryFaces.h` | 0 | 0 |
| `EditDelegate` | `src/Widgets/Controls/DelegateControls.h` | 0 | 0 |
| `EditWidgetAction` | `src/Actions/ToolbarWidgetActions.h` | 0 | 0 |
| `EditorWindow` | `src/Windows/Kit/KitWindowFactory.h` | 12 | 0 |
| `EnvironmentDialog` | `src/Widgets/Dialogs/EnvironmentDialogFace.h` | 2 | 0 |
| `ExplorerDelegate` | `src/Widgets/Views/ExplorerDelegateFace.h` | 0 | 0 |
| `ExplorerEditor` | `src/Widgets/Views/ExplorerEditorFace.h` | 0 | 0 |
| `ExplorerList` | `src/Widgets/Controls/ExplorerListFace.h` | 0 | 0 |
| `ExplorerPane` | `src/Widgets/Panes/ExplorerPaneFace.h` | 0 | 0 |
| `FileDialog` | `src/Widgets/Dialogs/FileDialogFaces.h` | 0 | 0 |
| `FileReader` | `src/Editor/Config/FileReaderFace.h` | 0 | 0 |
| `FileScaner` | `src/Utility/FileScanerFace.h` | 0 | 0 |
| `FileSystemItem` | `src/Widgets/Views/FileSystemItemFace.h` | 0 | 0 |
| `FileTree` | `src/Widgets/Views/FileTreeFace.h` | 0 | 0 |
| `FileView` | `src/Widgets/Views/FileViewFace.h` | 0 | 0 |
| `FileWatcher` | `src/Utility/FileWatcherFace.h` | 1 | 0 |
| `FilerPane` | `src/Widgets/Panes/FilerPane.h` | 0 | 0 |
| `FilterEdit` | `src/Widgets/Controls/SearchEditFace.h` | 10 | 1 |
| `FilterEditAction` | `src/Actions/FilterEditActionFace.h` | 0 | 0 |
| `FocusModeController` | `src/Widgets/Dialogs/FocusModeControllerFace.h` | 0 | 0 |
| `FocusModeDialog` | `src/Widgets/Dialogs/FocusModeDialogFace.h` | 2 | 1 |
| `FontComboBox` | `src/Widgets/Controls/FontComboBoxFace.h` | 0 | 0 |
| `FontPreviewWidget` | `src/Widgets/Dialogs/ZeroFieldDialogs.h` | 0 | 0 |
| `ForwardingCenter` | `src/Sessions/Tunnels/ForwardingCenterFace.h` | 0 | 0 |
| `ForwardingHandler` | `src/Sessions/Tunnels/ForwardingHandlerFace.h` | 0 | 0 |
| `GroupWidgetAction` | `src/Actions/ToolbarWidgetActions.h` | 0 | 0 |
| `HighlightTextBar` | `src/Widgets/Bars/HighlightTextBarFace.h` | 0 | 0 |
| `HighlightTextBarAction` | `src/Widgets/Bars/HighlightTextBarActionFace.h` | 0 | 0 |
| `HighlightTextDialog` | `src/Widgets/Dialogs/HighlightTextDialogFace.h` | 2 | 1 |
| `HighlightTextTriggerPage` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `HoverButton` | `src/Widgets/Controls/HoverButtonFace.h` | 2 | 0 |
| `HtmlLabel` | `src/Widgets/Controls/HtmlLabelFace.h` | 0 | 0 |
| `HtmlList` | `src/Widgets/Controls/HtmlListFace.h` | 1 | 0 |
| `HtmlListModel` | `src/Widgets/Views/ModelFaces.h` | 0 | 0 |
| `IconSelector` | `src/Widgets/Controls/IconSelectorFace.h` | 0 | 0 |
| `InsertFileDialog` | `src/Widgets/Dialogs/InsertFileDialogFace.h` | 3 | 1 |
| `InsertFilePage` | `src/Widgets/Dialogs/SimpleDialogs.h` | 0 | 0 |
| `IntValidator` | `src/Widgets/Controls/IntValidatorFace.h` | 0 | 0 |
| `IntervalWidgetAction` | `src/Actions/ToolbarWidgetActions.h` | 0 | 0 |
| `JsEngine` | `src/App/JsEngine.h` | 10 | 0 |
| `JumpServer` | `src/Sessions/Core/JumpServerFace.h` | 0 | 0 |
| `KitBar` | `src/Windows/Kit/KitBar.h` | 9 | 0 |
| `KitDock` | `src/Windows/Kit/KitDockFace.h` | 13 | 0 |
| `KitGroup` | `src/Windows/Kit/KitGroupFace.h` | 0 | 0 |
| `KitPane` | `src/Widgets/Panes/KitPaneFace.h` | 0 | 0 |
| `KitWindow` | `src/Windows/Kit/KitWindowFace.h` | 33 | 0 |
| `LabelAction` | `src/Actions/LabelActionFace.h` | 0 | 0 |
| `LineEdit` | `src/Widgets/Controls/LineEditFace.h` | 0 | 0 |
| `ListModel` | `src/Widgets/Views/ModelFaces.h` | 0 | 0 |
| `ListPanel` | `src/Widgets/Controls/PanelSubclasses.h` | 0 | 0 |
| `ListView` | `src/Widgets/Controls/ListViewFace.h` | 1 | 0 |
| `ListWidget` | `src/Widgets/Controls/ListWidgetFace.h` | 0 | 0 |
| `LocalFile` | `src/Sessions/Transfers/LocalFileFace.h` | 0 | 0 |
| `LocalFileSystemItem` | `src/Widgets/Views/LocalFileSystemItemFace.h` | 0 | 0 |
| `LocalFolder` | `src/Sessions/Transfers/LocalFolderFace.h` | 0 | 0 |
| `LocalTransfer` | `src/Sessions/Transfers/FileAbstractions.h` | 0 | 0 |
| `LockScreen` | `src/Widgets/Views/LockScreenFace.h` | 11 | 2 |
| `LogDialog` | `src/Widgets/Dialogs/LogDialogFace.h` | 1 | 1 |
| `LoginWizard` | `src/Widgets/Dialogs/LoginWizardFace.h` | 0 | 0 |
| `MainWindow` | `src/Windows/Kit/MainWindowFace.h` | 4 | 0 |
| `MarkStyleWidget` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `MaskDialog` | `src/Widgets/Dialogs/SimpleDialogs.h` | 0 | 0 |
| `MasterPasswordDialog` | `src/Widgets/Dialogs/MasterPasswordDialogFace.h` | 1 | 1 |
| `Menu` | `src/Widgets/Controls/MenuFace.h` | 0 | 0 |
| `MessageBar` | `src/Widgets/Bars/MessageBarFace.h` | 0 | 0 |
| `Modem` | `src/Sessions/Transfers/Modem.h` | 17 | 1 |
| `ModemFileDialog` | `src/Widgets/Dialogs/FileDialogFaces.h` | 0 | 0 |
| `ModemProcess` | `src/Sessions/Transfers/ModemProcess.h` | 10 | 1 |
| `MuxPane` | `src/Windows/Mux/MuxPane.h` | 7 | 0 |
| `MuxPaneGroup` | `src/Windows/Mux/MuxPaneGroup.h` | 32 | 0 |
| `MuxWindow` | `src/Windows/Mux/MuxWindow.h` | 26 | 0 |
| `NameDialog` | `src/Widgets/Dialogs/NameDialogFace.h` | 5 | 0 |
| `OneKeyDialog` | `src/Widgets/Dialogs/OneKeyDialogFace.h` | 0 | 0 |
| `OutlinePane` | `src/Widgets/Panes/OutlinePaneFace.h` | 0 | 0 |
| `OutputPane` | `src/Widgets/Panes/OutputPane.h` | 1 | 0 |
| `PasswordDialog` | `src/Widgets/Dialogs/PasswordDialogFace.h` | 1 | 1 |
| `PasswordMeter` | `src/Widgets/Controls/PasswordMeterFace.h` | 0 | 0 |
| `PasteDialog` | `src/Widgets/Dialogs/PasteDialogFace.h` | 1 | 1 |
| `PathEdit` | `src/Widgets/Controls/PathEditFace.h` | 0 | 0 |
| `PeriodTimer` | `src/Utility/PeriodTimerFace.h` | 0 | 0 |
| `PlainTextEdit` | `src/Widgets/Controls/EditorParts.h` | 0 | 0 |
| `PlainTextEditPanel` | `src/Widgets/Controls/PlainTextEditPanelFace.h` | 0 | 0 |
| `PlaySoundDialog` | `src/Widgets/Dialogs/PlaySoundDialogFace.h` | 2 | 1 |
| `PlaySoundTriggerPage` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `PlaySoundWidget` | `src/Widgets/Controls/PlaySoundWidgetFace.h` | 0 | 0 |
| `PopupWidget` | `src/Widgets/PopupWidget.h` | 0 | 0 |
| `Process` | `src/Utility/ProcessFace.h` | 0 | 0 |
| `ProfileDialog` | `src/Widgets/Dialogs/ProfileDialogFace.h` | 2 | 2 |
| `ProxyCommandSocket` | `src/Sessions/Bridges/ProxyCommandSocket.h` | 12 | 0 |
| `ProxyServer` | `src/Sessions/Transports/ProxyServerFace.h` | 0 | 0 |
| `ProxyStyle` | `src/Widgets/Controls/LayoutParts.h` | 0 | 0 |
| `QuickBar` | `src/Widgets/Controls/ThinControls.h` | 0 | 0 |
| `QuickDialog` | `src/Widgets/Dialogs/QuickDialogFace.h` | 1 | 1 |
| `RGBAImage` | `src/Utility/RGBAImageFace.h` | 0 | 0 |
| `RemoteFileDialog` | `src/Widgets/Dialogs/RemoteFileDialogFace.h` | 3 | 0 |
| `RemoteFileSystemModel` | `src/Widgets/Views/RemoteFileSystemModelFace.h` | 0 | 0 |
| `RunCommandTriggerPage` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `RunToolDialog` | `src/Widgets/Dialogs/RunToolDialogFace.h` | 2 | 0 |
| `SafeEdit` | `src/Widgets/Controls/SafeEditFace.h` | 0 | 0 |
| `ScanTask` | `src/Utility/ScanTaskFace.h` | 0 | 0 |
| `ScrollBar` | `src/Widgets/ScrollBar.h` | 0 | 0 |
| `SearchEdit` | `src/Widgets/Controls/SearchEditFace.h` | 10 | 1 |
| `SearchEngineDialog` | `src/Widgets/Dialogs/SearchEngineDialogFace.h` | 0 | 0 |
| `SearchPane` | `src/Widgets/Panes/SearchPaneFace.h` | 0 | 0 |
| `SendTextTriggerPage` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `SenderPane` | `src/Widgets/Panes/SenderPaneFace.h` | 0 | 0 |
| `SerialBridge` | `src/Sessions/Bridges/SerialBridge.h` | 0 | 0 |
| `SerialCommander` | `src/Sessions/Commanders/ConcreteCommanders.h` | 0 | 0 |
| `SerialSession` | `src/Sessions/Core/ConcreteSessions.h` | 0 | 0 |
| `SessionConnector` | `src/Sessions/Core/SessionConnectorFace.h` | 0 | 0 |
| `SessionDialog` | `src/Widgets/Dialogs/SessionDialogFace.h` | 4 | 0 |
| `SessionGroupDialog` | `src/Widgets/Dialogs/SessionGroupDialogFace.h` | 2 | 1 |
| `SessionLogger` | `src/Sessions/Core/SuperSessionPrivate.h` | 7 | 0 |
| `SessionPane` | `src/Widgets/Panes/SessionPaneFace.h` | 0 | 0 |
| `SessionThread` | `src/Sessions/Core/SessionThreadFace.h` | 0 | 0 |
| `SessionTriggerDialog` | `src/Widgets/Dialogs/SessionTriggerDialogFace.h` | 2 | 1 |
| `SettingDialog` | `src/Widgets/Dialogs/SettingDialogFace.h` | 2 | 1 |
| `SftpFile` | `src/Sessions/Transfers/FileAbstractions.h` | 0 | 0 |
| `SftpFileSystemItem` | `src/Widgets/Views/SftpFileSystemItemFace.h` | 0 | 0 |
| `SftpFolder` | `src/Sessions/Transfers/SftpFolderFace.h` | 0 | 0 |
| `SftpTransfer` | `src/Sessions/Transfers/SftpTransferFace.h` | 0 | 0 |
| `SharedConfigHandler` | `src/Editor/Config/CGlobalConfigFace.h` | 18 | 0 |
| `ShellBridge` | `src/Sessions/Bridges/ShellBridge.h` | 0 | 0 |
| `ShellCommander` | `src/Sessions/Commanders/ShellCommander.h` | 0 | 0 |
| `ShellExecutor` | `src/Sessions/Core/ShellExecutorFace.h` | 0 | 0 |
| `ShellPane` | `src/Widgets/Panes/ShellPaneFace.h` | 0 | 0 |
| `ShellProcess` | `src/Pty/ShellProcess.h` | 0 | 0 |
| `ShellSession` | `src/Sessions/Transports/ShellSession.h` | 0 | 0 |
| `ShowTooltipTriggerPage` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `SideButton` | `src/Widgets/Controls/SideButtonFace.h` | 1 | 0 |
| `SideSeparator` | `src/Widgets/Controls/SideSeparatorFace.h` | 0 | 0 |
| `SlipButton` | `src/Actions/SlipButtonFace.h` | 7 | 0 |
| `SlipButtonAction` | `src/Actions/SlipButtonActionFace.h` | 0 | 0 |
| `SortFilterProxyModel` | `src/Widgets/Views/ModelFaces.h` | 0 | 0 |
| `SpinBox` | `src/Widgets/Controls/SpinBoxFaces.h` | 0 | 0 |
| `Splitter` | `src/Widgets/Splitter.h` | 1 | 0 |
| `SplitterGroup` | `src/Widgets/Controls/SplitterGroup.h` | 9 | 0 |
| `SshAuthOperator` | `src/Sessions/Transports/SshAuthOperatorFace.h` | 0 | 0 |
| `SshBridge` | `src/Sessions/Bridges/SshBridge.h` | 0 | 0 |
| `SshCommander` | `src/Sessions/Commanders/ConcreteCommanders.h` | 0 | 0 |
| `SshExecutor` | `src/Sessions/Transports/SshExecutorFace.h` | 0 | 0 |
| `SshOperator` | `src/Sessions/Transports/SshOperatorFace.h` | 0 | 0 |
| `SshSession` | `src/Sessions/Core/ConcreteSessions.h` | 0 | 0 |
| `SshSocket` | `src/Sessions/Transports/SshSocketFace.h` | 1 | 0 |
| `StatusBar` | `src/Widgets/Bars/StatusBarFace.h` | 4 | 0 |
| `SuperAction` | `src/Widgets/Controls/EditorParts.h` | 0 | 0 |
| `SuperApplication` | `src/App/SuperApplicationFace.h` | 9 | 0 |
| `SuperBridge` | `src/Sessions/Bridges/SuperBridge.h` | 0 | 0 |
| `SuperCommander` | `src/Sessions/Commanders/SuperCommander.h` | 3 | 0 |
| `SuperFile` | `src/Sessions/Transfers/FileAbstractions.h` | 0 | 0 |
| `SuperFolder` | `src/Sessions/Transfers/SuperFolderFace.h` | 0 | 0 |
| `SuperKeymap` | `src/Editor/Engine/SuperKeymap.h` | 14 | 0 |
| `SuperProtocol` | `src/Sessions/Core/SuperProtocolFace.h` | 0 | 0 |
| `SuperPty` | `src/Sessions/Core/SuperPtyFace.h` | 0 | 0 |
| `SuperSession` | `src/Sessions/Core/SuperSession.h` | 3 | 0 |
| `SuperTerm` | `src/Terminal/SuperTermFace.h` | 0 | 0 |
| `SuperTransfer` | `src/Sessions/Transfers/FileAbstractions.h` | 0 | 0 |
| `SuperTranslator` | `src/Widgets/Controls/EditorParts.h` | 0 | 0 |
| `SwitchButton` | `src/Widgets/Controls/SwitchButtonFace.h` | 1 | 0 |
| `SyncInputCenter` | `src/Widgets/Controls/SyncInputCenterFace.h` | 0 | 0 |
| `SyncInputDialog` | `src/Widgets/Dialogs/SyncInputDialogFace.h` | 3 | 1 |
| `TabBar` | `src/Widgets/Controls/TabGroup.h` | 44 | 1 |
| `TabGroup` | `src/Widgets/Controls/TabGroup.h` | 44 | 1 |
| `TableItemDialog` | `src/Widgets/Dialogs/TableItemDialogFace.h` | 1 | 0 |
| `TablePanel` | `src/Widgets/Bars/TablePanels.h` | 0 | 0 |
| `TableWidget` | `src/Widgets/Controls/DelegateControls.h` | 0 | 0 |
| `TargetsWidgetAction` | `src/Actions/ToolbarWidgetActions.h` | 0 | 0 |
| `TcpBridge` | `src/Sessions/Bridges/TcpBridge.h` | 9 | 0 |
| `TcpCommander` | `src/Sessions/Commanders/ConcreteCommanders.h` | 0 | 0 |
| `TcpSession` | `src/Sessions/Core/ConcreteSessions.h` | 0 | 0 |
| `TelnetCommander` | `src/Sessions/Commanders/TelnetCommander.h` | 5 | 0 |
| `TelnetProtocol` | `src/Protocols/TelnetProtocol.h` | 0 | 0 |
| `TelnetSession` | `src/Sessions/Transports/TelnetSession.h` | 8 | 0 |
| `TerminalKeyboard` | `src/Widgets/Controls/ThinControls.h` | 0 | 0 |
| `TerminalView` | `src/Widgets/Views/TerminalView.h` | 0 | 0 |
| `TerminalWidget` | `src/Widgets/Views/TerminalWidget.h` | 0 | 0 |
| `TerminalWindow` | `src/Windows/Kit/KitWindowFactory.h` | 12 | 0 |
| `TextEdit` | `src/Widgets/Views/TextEdit.h` | 0 | 0 |
| `TextMarkDialog` | `src/Widgets/Dialogs/TextMarkDialogFace.h` | 2 | 0 |
| `TextMarkTablePanel` | `src/Widgets/Bars/TablePanels.h` | 0 | 0 |
| `TextView` | `src/Widgets/Views/TextView.h` | 2 | 0 |
| `ToolButton` | `src/Widgets/Controls/ToolButtonFace.h` | 0 | 0 |
| `ToolRunner` | `src/Widgets/Controls/ToolRunnerFace.h` | 0 | 0 |
| `Tools` | `src/Widgets/Controls/ToolsFace.h` | 0 | 0 |
| `TransferBar` | `src/Widgets/Bars/BarFaces.h` | 4 | 0 |
| `TransferDelegate` | `src/Widgets/Controls/DelegateControls.h` | 0 | 0 |
| `TransferLabel` | `src/Widgets/Bars/TransferLabelFace.h` | 0 | 0 |
| `TransferPane` | `src/Widgets/Panes/TransferPane.h` | 0 | 0 |
| `TransferTask` | `src/Sessions/Transfers/TransferTaskFace.h` | 0 | 0 |
| `TreeListModel` | `src/Widgets/Views/TreeListModelFace.h` | 0 | 0 |
| `TreeModel` | `src/Widgets/Views/TreeModelFace.h` | 0 | 0 |
| `TreeView` | `src/Widgets/Views/TreeViewFace.h` | 0 | 0 |
| `TriggerActionDialog` | `src/Widgets/Dialogs/TriggerActionDialogFace.h` | 2 | 1 |
| `TriggerActionEditPanel` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `TriggerActionWidget` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `TriggerCenter` | `src/Widgets/Settings/TriggerCenterFace.h` | 0 | 0 |
| `TriggerData` | `src/Widgets/Settings/TriggerDataFace.h` | 0 | 0 |
| `TriggerDialog` | `src/Widgets/Dialogs/TriggerDialogFace.h` | 35 | 0 |
| `TriggerPage` | `src/Widgets/Settings/TriggerPageFace.h` | 42 | 1 |
| `TunnelCenter` | `src/Sessions/Tunnels/TunnelCenterFace.h` | 0 | 0 |
| `TunnelDialog` | `src/Widgets/Dialogs/TunnelDialogFace.h` | 0 | 0 |
| `TunnelSession` | `src/Sessions/Tunnels/TunnelSessionFace.h` | 0 | 0 |
| `UndoListAction` | `src/Actions/UndoListActionFace.h` | 0 | 0 |
| `UnitWidgetAction` | `src/Actions/ToolbarWidgetActions.h` | 0 | 0 |
| `UnixPty` | `src/Pty/UnixPty.h` | 0 | 0 |
| `UuidCenter` | `src/Utility/UuidCenterFace.h` | 0 | 0 |
| `VBoxLayout` | `src/Widgets/Controls/LayoutParts.h` | 0 | 0 |
| `WidgetContainer` | `src/Widgets/Controls/LayoutParts.h` | 0 | 0 |
| `WidgetDelegate` | `src/Widgets/Views/ModelFaces.h` | 0 | 0 |
| `WidgetList` | `src/Widgets/Controls/WidgetListFace.h` | 0 | 0 |
| `WindowOpacityDialog` | `src/Widgets/Dialogs/WindowOpacityDialogFace.h` | 2 | 0 |
| `XModem` | `src/Sessions/Transfers/XModem.h` | 0 | 0 |
| `XYModem` | `src/Sessions/Transfers/XYModem.h` | 17 | 1 |
| `YModem` | `src/Sessions/Transfers/YModem.h` | 0 | 0 |
| `ZModem` | `src/Sessions/Transfers/ZModem.h` | 8 | 0 |

**未建 128 个**：

`ActionHandler`, `ApplicationPalette`, `Big5DistributionAnalysis`, `BreadEdit`, `ByteArrayBimap`, `CSuperBuffer32`, `CSuperBuffer64`, `CSuperBufferBase`, `CharDistributionAnalysis`, `CheckListSortFilterProxyModel`, `ComboBoxDelegate`, `CommandListModel`, `DocWatcher`, `DocumentTaskRunner`, `EUCJPContextAnalysis`, `EUCJPDistributionAnalysis`, `EUCKRDistributionAnalysis`, `EUCTWDistributionAnalysis`, `Editor`, `EditorView`, `EditorViewConfig`, `ExpectTask`, `FileGrep`, `FileSystemModel`, `FileSystemSortFilterProxyModel`, `FontPreviewDelegate`, `GB2312DistributionAnalysis`, `Grep`, `GrepView`, `GrepViewConfig`, `HtmlAbstractModel`, `HtmlDelegate`, `JapaneseContextAnalysis`, `KitView`, `LinePartition`, `ListItemDelegate`, `MediaCenter`, `MuxDesktop`, `OneKeyCenter`, `OutlineTree`, `OutlineTreeModel`, `Partitioning`, `QJSValue`, `QSharedData`, `RunStylesInterface`, `SJISContextAnalysis`, `SJISDistributionAnalysis`, `SciCalltipClickEvent`, `SciCharAddedEvent`, `SciCompleterEvent`, `SciContainerChangeEvent`, `SciDecorationChangeEvent`, `SciExpectEvent`, `SciFocusEvent`, `SciHighlightEvent`, `SciHoverEvent`, `SciMacroRecordEvent`, `SciMarginChangeEvent`, `SciMarginClickEvent`, `SciMouseEvent`, `SciNavigateEvent`, `SciPaintEvent`, `SciPasteEvent`, `SciPreview`, `SciSaveStateChangeEvent`, `SciSchemeChangeEvent`, `SciScrollBarMarkEvent`, `SciScrollbar`, `SciShownLinesChange`, `SciTextChangeEvent`, `SciTextClientResizeEvent`, `SciTextMultiChangeEvent`, `SciTryModifyReadOnlyEvent`, `SciZoomEvent`, `ScintillaBase`, `ScintillaEditBase`, `ScintillaEditWatcher`, `ScintillaQt`, `SessionWatcher`, `SharedConfig`, `SkipPartition`, `Snapshot`, `Snapshot32`, `Snapshot64`, `SparsePartition`, `Surface`, `SurfaceImpl`, `SvgIconEngine`, `TerminalSender`, `TerminalViewConfig`, `TerminalWatcher`, `TextArrayData`, `ThemeChangeEvent`, `Tmux`, `TransferCenter`, `TreeItemDelegate`, `Uint16RunStyles`, `Uint16SkipRunStyles`, `Uint32Bimap`, `Uint32PieceTable`, `Uint32RunStyles`, `Uint32SkipRunStyles`, `Uint64RunStyles`, `Uint64SkipRunStyles`, `Uint8PieceTable`, `Uint8RunStyles`, `Uint8SkipRunStyles`, `UndoList`, `UndoModel`, `UniversalChardet`, `WidgetAction`, `Window`, `XServerCenter`, `nsBig5Prober`, `nsCharSetProber`, `nsEUCJPProber`, `nsEUCKRProber`, `nsEUCTWProber`, `nsEscCharSetProber`, `nsGB18030Prober`, `nsHebrewProber`, `nsLatin1Prober`, `nsMBCSGroupProber`, `nsSBCSGroupProber`, `nsSJISProber`, `nsSingleByteCharSetProber`, `nsUTF8Prober`, `nsUniversalDetector`
