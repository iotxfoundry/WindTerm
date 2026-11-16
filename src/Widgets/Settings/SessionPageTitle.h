#pragma once

#include <QByteArray>
#include <QString>

// SessionPageTitle — 会话设置页的**标题取值**（含记忆缓存）。
//
// 出处:0x00725d66(1777B,自由函数,语料名 `sessionpage_title`)。
//
// 逐句:
//   ① `key = QString("%1%2").arg(section).arg(kind).toUtf8()`
//      ⇒ 缓存键 = **节名 + 页面类型号**（十进制拼接，无分隔符）
//   ② 在 `session+0x108` 的 **QHash<QByteArray,QByteArray>** 里查 key：
//      命中 → 直接返回 value（节点 16 字节 = 键 8 + 值 8，正是 QHash 布局）
//   ③ 未命中 → 按下表取标题（**通用节优先，再按连接类型分派**）
//   ④ 算出后**回填缓存**：尾调 `iconCache_lookupEntry3`（实为 QHash insert2）
//      再返回 —— 所以同一 (节名, 类型号) 只算一次。
//
// ── 通用节（不分连接类型，先查）──────────────────────────────────────
//   "Connection"     → 0x00712ca8 session_connectionTimeout
//   "Proxy"          → 0x0071b672 session_proxyWorkingDirectory
//   "Terminal"       → 0x007174b8 terminal_eraseWithBackground
//   "Bell"           → 0x00716582 terminal_bellFilePath
//   "Keyboard"       → 0x007237ce terminal_metaModifierKey
//   "Logging"        → 0x00716a7e session_logFilePath
//   "Mode"           → 0x00720e70 terminal_reverseScreenMode
//   "Security"       → 0x00720926 session_allowRemoteWriteClipboard
//   "Window"         → 0x00717766a window_autoAdjustRowsAndColumns
//   "Selection"      → 0x0071831a window_altScreen_wordSeparators
//   "X/Y/Z Modem"    → 0x00714626 modem_alwaysUseDownloadFolder
//
// ── 类型相关节（`switch (kind)`；kind 值域 0..4）─────────────────────
//   kind 0 **SSH**:
//     "Session"        → 0x0072532a session_description(p1, **0x16**)
//     "SSH"            → 0x0070ca70（thunk）
//     "Authentication" → 0x00715d0e ssh_authKeyboardInteractive
//     "Agent"          → 0x0071908e ssh_agentForwarding
//     "Ciphers"        → 0x007108c6 ssh_ciphers
//     "Key Exchange"   → 0x00710a42 ssh_rekeyDataLimit
//     "MAC Hashes"     → 0x00710d2e ssh_macHashes
//     "Public Keys"    → 0x00710eaa ssh_publicKeys
//     "X11"            → 0x00719336 ssh_x11Display
//     "SFTP"           → 0x00715312 sftp_preserveOriginalFolderModifyTimestamps
//   kind 1 **Telnet**:
//     "Session" → 0x0072532a session_description(p1, **0x17**)
//     "Telnet"  → 0x0070ca70
//   kind 2 **Tcp**:
//     "Session" → 0x0072532a session_description(p1, **0x2a**)
//     "Tcp"     → 0x0070ca70
//   kind 3 **Serial**:
//     "Session"  → 0x007245b2 session_description
//     "Serial"   → 0x0070ca70
//     "Protocol" → 0x007232e8
//   kind 4 **Shell**:
//     "Session" → 0x00724c76 session_description
//     "Shell"   → 0x0070ca70
//     "Process" → 0x0071c460 session_autoExecutionDelay
//   其余 kind / 其余节名 → **nullptr**（缓存里存空值）
//
// ── 一个特殊门 ────────────────────────────────────────────────────────
//   `if (session+0x30 == 0 || section != "Session") { switch (kind) … }`
//   `else { → 0x007242de session_description }`
//   ⇒ **+0x30 是标志位**：置位且节名恰为 "Session" 时，走**另一个**描述器
//     (0x007242de)，与 kind 无关。倾向是"本地/无连接会话"一类，语义未复原。
//
// ⇒ 三条可复用结论:
//   1. **页标题是"按节名 + 连接类型"查表**，不是由页面自己提供 ——
//      装配设置页时，标题来自这里，页面只需给出 (kind, section)。
//   2. 三个 `session_description(…)` 的第二个实参 **0x16 / 0x17 / 0x2a**
//      是**字符串 ID**（同一描述器的不同条目），与 kind 一一对应。
//   3. 结果按 (节名, kind) **缓存且永不失效**（无清除调用），
//      改动配置后必须换 session 对象才看得到新标题 —— 这是原版行为。
//
// ⚠ `session+0x108` 的容器按 **QHash<QByteArray,QByteArray>** 落：
//   节点步进 0x10、键/值各 8 字节、尾取 `(i+1)*0x10+8` = 值字段，三条互证。
//   但 `+0x108` 的**真实字段名**未复原，故用偏移访问。

QByteArray sessionPageTitle(void *session, int kind, const QString &section);
