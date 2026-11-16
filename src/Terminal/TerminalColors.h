#pragma once

#include <QColor>

#include <vector>

// TerminalColors — 终端配色/样式面的**取色链与默认值**。
//
// 出处(六个自由函数,本批真身):
//   0x0075319a( 95B) `activeScheme()`      —— 取（或新建）当前活动窗格的配色方案
//   0x0095021a( 12B) `schemeLookup()`      —— 在方案里按名查样式节点
//   0x0094a5ee(  8B) `styleFlagOf()`       —— 取样式节点的 +0x40 标志字节
//   0x0094fd2c( 90B) `paletteAt()`         —— 第 i 个 ANSI 色（越界给无效色）
//   0x009508c8(611B) `terminalStyleFlagsInit()` —— 三个样式标志 → 4 字节标志向量
//   0x00950b52(1099B)`terminalColorsInit()`     —— 全部默认值 + 16 色 ANSI 表
//
// ⚠ **承载这些字段的类未定性**。该对象体积 ≥ 0xe40，语料里无直接调用点、
//   vtable 槽与 .data.rel.ro 指针里也都搜不到 0x00950b52（已在整份二进制里
//   按 qword 搜索确认）⇒ 只能按**偏移表**落结构，等装配期认领。
//   已知的两处外部锚点：
//     · `+0xe00` = 配色方案对象（由 0x0075319a 取得，与 SchemeTheme 同族）；
//     · 对象内含 **37 个 0x58 字节子对象**（+0x08 起、步进 0x58，清理腿
//       0x00950310 逐个递减遍历），每个子对象的 `+0x48` 持有 0x1030 字节对象。
//
// ── 0x0075319a（95B）activeScheme ──
//   pane == 0 时先取 `qApp` 再 `window_activeMainPane(qApp)`；
//   `theme = FUN_0076840e(pane)`（窗格的主题对象），为 0 → 返回 0；
//   `s = FUN_007528e6(id, theme)`（按 id 在主题里查方案）；
//   s == 0 → `s_scheme_theme_752c8e(id, theme, pane)` **现场新建**；
//   ⇒ 配色方案是**按窗格 + 主题懒建**的，不是全局单份。
//
// ── 0x009ba94c（25B，本批一并落）schemeLookup ──
//   `node = strlist_bsearch(list, key)`；命中即返回，
//   未命中 → 返回 `FUN_009b94f6(scheme)`（**默认样式节点**）。
//   ⇒ 方案内部是**有序字符串表 + 二分查找**，未知键一律落到默认样式，
//     所以查不到名字**不会**是 nullptr（调用方不必判空 —— 但也因此
//     拼错键名不会有任何报错）。
//
// ── 0x009508c8（611B）三个样式标志 ──
//   按名查三个键，各取 `+0x40` 标志字节，拼成 4 字节：
//     byte0 = "grep.match"     的 +0x40
//     byte1 = "text.removed"   的 +0x40
//     byte2 = "text.inserted"  的 +0x40
//     byte3 = 0（未使用）
//   存入 `+0xde8` 的 `std::vector<uint8_t>`（语料按 4 字节容量判据）。
//   ⚠ 标志字节的**语义**未复原（只知道是 `节点指针所指 +0x40` 的 byte）。
//
// ── 0x00950b52（1099B）默认值 + ANSI 十六色 ──
//   把整个终端的初始值写一遍（偏移见下方结构体），然后装 16 色。
//   **16 色是经典 VGA 调色板，且用的是 `"0xRRGGBB"` 前缀写法**：
//     0x000000 0xcd0000 0x00cd00 0xcdcd00 0x0000ee 0xcd00cd 0x00cdcd 0xe5e5e5
//     0x7f7f7f 0xff0000 0x00ff00 0xffff00 0x5c5cff 0xff00ff 0x00ffff 0xffffff
//   ⇒ 前 8 个是"正常"色、后 8 个是"高亮"色；注意 **正常蓝不是 0x0000cd 而是
//     0x0000ee**、正常白不是 0xcdcdcd 而是 **0xe5e5e5**，高亮蓝是 **0x5c5cff**
//     —— 这三处偏离教科书 VGA 值，是 WindTerm 的实际默认，**不要"修正"成
//     标准 VGA**。
//
// `QColor` 的尺寸（本会话定案）：Qt 5.15 的 `QColor = { Spec cspec(4B);
// union{...ushort[5]}(10B) }` = **14 字节数据**，按 4 字节对齐补到 **16 字节**。
// 语料里那几处"步进 0x10、只写 4+8+2=14 字节"的拷贝正是这个 14/16 关系，
// 不是自定义结构体（此前 PaletteColorList 的存疑由此结案）。

namespace TerminalColors {

// `+0xce8 / +0xcf0 / +0xd00` 三处默认指向同一个 `const double = -1.0`
// （语料里是 `&DAT_bff0000000000000`）。语义未复原，按"可选 double，
// 未设为 -1.0"理解。
constexpr double kUnsetSentinel = -1.0;

// 承载配色面的对象。**只落 0x00950b52 真正写到的字段**，其余留填充；
// 字段名一律用 f+偏移，避免在不了解语义时硬起名字。
struct Face {
	// +0x000 起：37 个 0x58 字节子对象（未复原，仅占位）
	quint8 subObjects[0xb00];
	qint32 fB00;                  // +0xb00 = 0
	quint8 gap1[0xcc0 - 0xb04];
	qint32 fCC0;                  // +0xcc0 = 0
	qint32 fCC4;                  // +0xcc4 = 1
	qint32 fCC8;                  // +0xcc8 = 0
	quint8 gap2[0xcd8 - 0xccc];
	qint32 fCD8;                  // +0xcd8 = 1
	qint32 fCDC;                  // +0xcdc = 1
	double fCE0;                  // +0xce0 = 8.0
	const double *fCE8;           // +0xce8 → &kUnsetSentinel
	const double *fCF0;           // +0xcf0 → &kUnsetSentinel
	double fCF8;                  // +0xcf8 = 8.0
	const double *fD00;           // +0xd00 → &kUnsetSentinel
	quint8 fD08;                  // +0xd08 = 1
	qint32 fD0C;                  // +0xd0c = 1
	qint32 fD10;                  // +0xd10 = 1
	qint32 fD14;                  // +0xd14 = 0
	quint8 gap3[0xd30 - 0xd18];
	quint8 fD30;                  // +0xd30 = 0
	qint32 fD34;                  // +0xd34 = 1
	quint8 fD38;                  // +0xd38 = 1
	qint32 fD3C;                  // +0xd3c = 1
	qint32 fD40;                  // +0xd40 = 0
	quint8 fD44;                  // +0xd44 = 0
	quint8 gap4[0xd48 - 0xd45];
	quint64 fD48;                 // +0xd48 = 0
	quint16 fD50;                 // +0xd50 = 0
	quint8 fD52;                  // +0xd52 = 0
	quint8 gap5[0xd54 - 0xd53];
	qint32 fD54;                  // +0xd54 = 4
	quint8 fD58;                  // +0xd58 = 0
	quint8 gap6[0xd5c - 0xd59];
	qint32 fD5C;                  // +0xd5c = 0
	quint8 gap7[0xd90 - 0xd60];
	qint32 fD90;                  // +0xd90 = 0
	double fD98;                  // +0xd98 = 1.5
	quint8 fDA0;                  // +0xda0 = 0
	quint8 gap8[0xdb0 - 0xda1];
	quint64 fDB0;                 // +0xdb0（清理腿用作索引）
	quint8 gap9[0xdd0 - 0xdb8];
	void *fDD0;                   // +0xdd0（清理腿按 fDB0 索引取链）
	qint32 fDD8;                  // +0xdd8 = 0
	quint8 gap10[0xde0 - 0xddc];
	void *fDE0;                   // +0xde0 = FUN_009b94f6(scheme) —— 默认样式节点
	std::vector<quint8> fDE8;     // +0xde8：4 字节样式标志
	void *fE00;                   // +0xe00：配色方案对象
	quint64 fE08;                 // +0xe08 = 0
	quint8 fE10;                  // +0xe10 = 0
	quint8 gap11[0xe18 - 0xe11];
	std::vector<QColor> fE18;     // +0xe18：16 个 ANSI 色
	void *fE30;                   // +0xe30（清理腿释放）
};

// 0x0075319a(95B)
void *activeScheme(quint64 schemeId = 0, qintptr pane = 0);

// 0x009ba94c(25B)：有序表二分查；未命中 → 默认样式节点
void *schemeLookup(void *scheme, const char *key);

// 0x0095021a(12B)：self.fE00 上按名查
void *lookupStyle(const Face &self, const char *key);

// 0x0094a5ee(8B)：样式节点 +0x40 的标志字节
quint8 styleFlagOf(void *node);

// 0x0094fd2c(90B)：第 index 个 ANSI 色；越界返回**无效色**
// （语料写的是 `0xffff00000000` + 后续清零 = QColor(Invalid) 的位形）
QColor paletteAt(const Face &self, int index);

// 0x009508c8(611B)
void terminalStyleFlagsInit(Face &self);

// 0x00950b52(1099B)
void terminalColorsInit(Face &self);

} // namespace TerminalColors
