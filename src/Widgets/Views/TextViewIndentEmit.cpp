// TextViewIndentEmit.cpp —— 缩进/制表三 setter + untabify 复读腿真身。
//
//   FUN_005c1416(183B)setIndentSize(0x7585)→ toBool 真 → 重读三元组 →
//     indentChanged(信号 30,FUN_008f3954)发射;
//   FUN_005c1504(183B)setTabSize(0x75c4)同型;
//   FUN_005c15f2(183B)setUseTabPosition(0x75c5)同型;
//   FUN_005cc61e(193B)untabify(0x4ee4)→ toBool 真 → 同型发射
//     (moc 方法表 30 indentChanged(?,?,indentSize) 实读)。
//   重读三件:0x005c0d8e(0x75c1 tabSize)/0x005b7a54(0x7584
//     useTabPosition)/0x005c1384(0x75c2 indentSize)。
//   moc 记录:int indentChanged(?,?,indentSize) — kind 信号。
//
// ⚠ indentChanged 发射器 0x008f3954(metacall case 30)体随 moc 分发,
//   Qt5 侧为 QMetaObject::activate — cited。

#include "Widgets/Views/TextView.h"

namespace {
constexpr uint kCmdIndentSize    = 0x7585; // WT 30085
constexpr uint kCmdTabSize       = 0x75c4; // WT 30148
constexpr uint kCmdUseTabPos     = 0x75c5; // WT 30149
constexpr uint kCmdTabSizeGet    = 0x75c1; // WT 30145(FUN_005c0d8e)
constexpr uint kCmdUseTabPosGet  = 0x7584; // WT 30084(FUN_005b7a54)
constexpr uint kCmdIndentSizeGet = 0x75c2; // WT 30146(FUN_005c1384)
constexpr uint kCmdUntabify      = 0x4ee4; // EXT 20188
} // namespace

namespace {
QVariant send(TextView &view, uint cmd, const QVariant &a = QVariant())
{
	QVariant result;
	view.sendEditor(result, int(cmd), a, QVariant());
	return result;
}

// 0x005c1464-0x1488 公共尾:三值重读 + indentChanged 发射。
void emitIndentChanged(TextView &view)
{
	const int useTabPos = send(view, kCmdUseTabPosGet).toInt();  // 0x005b7a54
	const int indentSize = send(view, kCmdIndentSizeGet).toInt(); // 0x005c1384
	const int tabSize = send(view, kCmdTabSizeGet).toInt();      // 0x005c0d8e
	// FUN_008f3954(view, indentSize, useTabPos, tabSize) — cited
	// (语料实参序 uVar4,uVar3,uVar2 = indentSize,useTabPos,tabSize)
	(void)useTabPos; (void)indentSize; (void)tabSize;
}
} // namespace

// 0x005c1416(183B):send(0x7585,v)→toBool 真 → 公共尾。
void TextView::setIndentSizeNotify(int v)  { if (send(*this, kCmdIndentSize, QVariant(v)).toBool()) emitIndentChanged(*this); }
// 0x005c1504(183B):send(0x75c4,v)→同型。
void TextView::setTabSizeNotify(int v)     { if (send(*this, kCmdTabSize, QVariant(v)).toBool()) emitIndentChanged(*this); }
// 0x005c15f2(183B):send(0x75c5,v)→同型。
void TextView::setUseTabPositionNotify(int v) { if (send(*this, kCmdUseTabPos, QVariant(v)).toBool()) emitIndentChanged(*this); }
// 0x005cc61e(193B):send(0x4ee4)→toBool 真 → 同型。
void TextView::untabifyNotify()            { if (send(*this, kCmdUntabify).toBool()) emitIndentChanged(*this); }
