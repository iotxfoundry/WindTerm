#pragma once

#include <QString>

// JsBufferCommands — 脚本层"缓冲区操作"命令的分发。
//
// 出处:0x005ebede(998B,自由函数,语料名 `scriptcmd_dispatchBuffer`)。
//
// 实参:`(host, name, args)` —— `name` 是被调命令名(QString),
// `args` 是参数(QVariant)。
//
// **四条命令,逐条实读**(字符串比较全字面):
//   `"newBuffer"`         → 打开一个新文档,再连一个信号(见下"新缓冲腿")
//   `"insertText"`        → `pos = 当前位置(host,-1)`;
//                            `insert(host, pos, args)`
//   `"replaceSelection"`  → `end = 当前位置(host,-1)`;
//                            `start = 选区起点(host,-1)`;
//                            `replace(host, start, end, args)`
//   `"replaceBuffer"`     → `len = 字符数(host)`;
//                            `replace(host, 0, len, args)`
//   其余名字 → **什么都不做**,但仍走公共尾巴。
//
// ⇒ 三条结论:
//   1. **`replaceSelection` 的两个端点来自不同取值器**:
//      末端用"当前位置"、起点用"选区起点" —— 不是 (min,max) 也不排序,
//      依赖编辑器保证 start <= current。
//   2. **`replaceBuffer` 的跨度是 `[0, 字符数)`** —— 全量替换,
//      与 `FileInfoWidget` 里"Buffer Characters"用的是**同一个**取值器
//      (0x005b83b8),可互相印证。
//   3. 三条编辑命令**都不判空**:`ed` 取不到就整段跳过(外层 if),
//      但命令名不认识时**不会报错** —— 脚本打错字是静默无操作。
//
// ── 新缓冲腿 ──
//   `openDocument(&doc, host, &空串, true, &"Last", nullptr)`(0x008d43ba)
//   —— 与 `file_openInEditor` 用的是**同一个**"打开文档"调用,
//   第 5 实参是字面 **"Last"**(插入位置策略)。
//   然后把 doc 里的编辑器取出、连一个槽(0x005e95e6)。
//
// ⚠ cited:`openDocument`(0x008d43ba)、三对取值/编辑腿
//   (0x005ba06c 当前位置 / 0x005b9f38 选区起点 / 0x005cb7d4 插入 /
//    0x005cc7f6 区间替换 / 0x005b83b8 字符数)、公共尾巴 0x008d1208。

void scriptCmdDispatchBuffer(void *host, const QString &name, void *args);
