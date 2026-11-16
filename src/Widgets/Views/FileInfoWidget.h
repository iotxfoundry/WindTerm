#pragma once

class QWidget;

// FileInfoWidget — 文件/缓冲区信息面板的构建。
//
// 出处:0x005e5146(1852B,自由函数,语料名 `fsitem_infoWidget`)。
//
// 结构:
//   新建 `QWidget(0,0)` + `QGridLayout` → 逐行 `addInfoRow({host,grid,&row}, 标签, 值, flag)`
//   （该 helper 是 0x005e4cf2(1015B)：每行 = 两个 QLabel + 一个 QToolButton(复制钮)）
//
// 行序与取值(标签字面全部 .rodata 实读):
//   ① "Disk Path:"        → 路径的绝对形式 `QDir::toNativeSeparators`
//                            （`QFileInfo::exists()` 为假 → 值用 **"None"**(0xca0371)）
//   ② "Disk Size:"        → `QLocale::toString(qint64)` + **" Bytes"**(0xc8c64b,带前导空格)
//   ③ "Created Time:"     → `QLocale::toString(birthTime())` / 假 → "None"
//   ④ "Modified Time:"    → `lastModified()` / 假 → "None"
//   ⑤ "Accessed Time:"    → `lastRead()`     / 假 → "None"
//   ⑥ "Owner:"            → `QFileInfo::owner()`，空 → **"Unknown"**
//   ⑦ "Permissions:"      → 自拼权限串（见下）
//   ── 一条 `QFrame` 横线（Shape=**4**=HLine，Shadow=**0x30**=Sunken），
//      跨度 3 列，行号先加 1 ──
//   ⑧ "Buffer Lines:"     → 缓冲区行数(0x005b844a)
//   ⑨ "Buffer Characters:"→ 字符数(0x005b83b8) + **" Bytes"**
//
// ⇒ 三条结论:
//   1. **权限串是原版自拼的**，不是 `QFile::permissions()` 直接转：
//      三组 `rwx`、**组间用一个空格分隔**、高位组在前。逐位规则是
//      `bit0→'x' bit1→'w' bit2→'r'`（即 QFileDevice 的 r=4/w=2/x=1 布局），
//      每轮 `insert(0, …)` 后 `>>= 4`，共 3 轮。
//      例：`rwx r-x r--`。**不是** `-rwxr-xr--`（没有类型位、也没有 'd'）。
//   2. 缺失值有**两套占位串**：路径/时间用 **"None"**，属主用 **"Unknown"**
//      —— 同一面板内不一致，原样保留。
//   3. ⚠ **"Buffer Characters:" 的单位是 " Bytes"** —— 标签说"字符"、
//      单位说"字节"。要么值本身是字节数（则标签错），要么单位串复用错。
//      无法只凭本函数定案，按原样落地并登记 `docs/quirks.md`。
//
// ⚠ 两处未复原:
//   · 行助手的第 4 个实参（1/0 两值）：路径与时间传 **1**，
//     大小/属主/权限/缓冲区传 **0**；语义（是否显示复制钮？）未定;
//   · 路径取自 `host+0x100`（与 `sessionPageTitle` 同源），但取值的
//     虚调用 0x008c55bc 未转写。
QWidget *fsItemInfoWidget(void *host);
