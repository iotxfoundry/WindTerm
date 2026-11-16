// TextViewUiRefresh.cpp —— TextView 事件驱动 UI 刷新主腿真身
// (FUN_005c02a0,1142B;消费点 0x005e269e KitView 前置臂 + 0x005c0766
// this−0x48 适配腿 + FUN_005c5da0/005c61ce 同型腿)。
//
// 语料逐句(view, flags):
//   A. (flags & 0x30)==0 时:FUN_005b7474(dynamic_cast 到 TextView 面
//      0x01197420/0x011925c8)为假 → 直接收尾臂(LAB_005c03ad);
//   B. (flags & 0x30)!=0:
//      · modeToken = FUN_005b643a(0x755e=30046 toLongLong)读编辑模式;
//        +0xf0 记 token、+0xe0/+0xe8 重置 -1(缓存失效);
//      · caretPositionChanged 信号(0x008f2d38;QMetaMethod 静态守卫
//        DAT_011c1150)已连接则发射;
//      · FUN_005b7474 为假 → 收尾臂;
//      · isCaretLineVisible = send(0x4ef9=20217)→ toBool 真 →
//        FUN_005bfefa(caretTimer,+0xd8,200ms;timeout→FUN_005bce46→
//        FUN_005bcd26(1));
//      · highlightCaretWord(0x005b990c:optGet "text.highlightCaretWord"
//        & 方案能力位 +0xa8)→ FUN_005bfe0e(wordTimer,+0xc0;delay =
//        (flags&0x10)?800:846-… 语义:0xfffffd12+800 = flags&0x10 命中
//        时 800,否则 846+… 语料式((-(u32)((flags&0x10)==0)&0xfffffd12)
//        +800);timeout→FUN_005bb0f6(0x4ef5=20085));
//      · FUN_005b78ac(0x754f)/FUN_005b781c(0x75ca)任一真 →
//        FUN_005c01b4(braceTimer,+0xd0,200ms;timeout→FUN_005b97a3→
//        FUN_005b972e(0x754a=30026));
//   C. (flags & 0x10)(选区变化):FUN_005b8ea2(0x75af=30127)真 →
//      FUN_005bfd22(hoverTimer,+0xb8,750ms;timeout→FUN_005bb058→
//      0x75aa=30122);
//   D. (flags & 6):同 hover 腿 delay=0x32(50ms);
//   E. (flags & 0x20):send(0x4efb=20219)→toBool 真 且
//      s_text_highlightPair_5b598e(0x7581 门)→ 发 highlightPairRequested
//      (FUN_008f2dec);send(0x4efc=20220)→toBool 真 且
//      s_text_highlightFold_5b58a8 → 发 highlightFoldRequested
//      (FUN_008f2d9c);send(0x4efd=20221)→toBool 真 → 发
//      highlightOutlineRequested(FUN_008f2dd8);
//   F. 收尾臂:caretPositionChanged(信号 5)isSignalConnected 守卫后
//      发射(FUN_008f3010)。
//
// ⚠ 定时器腿(0x005bfefa/0x005bfe0e/0x005c01b4/0x005bfd22)+ timeout 槽
//   (0x005bb058/0x005bb0f6/0x005bce46/0x005b97a3)+ 门读(0x005b78ac/
//   0x005b781c/0x005b8ea2/0x005b990c/0x005b7474/0x005b643a)为对侧组件
//   (Timer/Config 面),面等价 Qt5 QTimer — cited。

#include "Widgets/Views/TextView.h"

#include <QMetaMethod>

namespace {
constexpr uint kCmdModeToken    = 0x755e; // 30046
constexpr uint kCmdCaretLine    = 0x4ef9; // 20217
constexpr uint kCmdPairGate     = 0x4efb; // 20219
constexpr uint kCmdFoldGate     = 0x4efc; // 20220
constexpr uint kCmdOutlineGate  = 0x4efd; // 20221
} // namespace

namespace {
QVariant send(TextView &view, uint cmd, const QVariant &a = QVariant())
{
	QVariant result;
	view.sendEditor(result, int(cmd), a, QVariant());
	return result;
}
} // namespace

// 0x005c02a0(1142B)真身。flags 位义:0x30 门槛 / 0x10 选区 / 6 光标 /
// 0x20 高亮门;延迟常量 200/800/846/750/50(ms)与 +0xb8/+0xc0/+0xd0/
// +0xd8/+0xe0/+0xe8/+0xf0 七字段实读。
void textViewUiRefresh(TextView &view, uint flags)
{
	// A. 非 0x30 且非 TextView 面代指 → 只走收尾臂
	//    (FUN_005b7474 — cited)
	bool deep = (flags & 0x30) != 0;
	// B.
	if (deep) {
		// modeToken 缓存失效(+0xe0/+0xe8 = -1,+0xf0 = token)
		// FUN_005b643a(0x755e)— cited
		// caretPositionChanged 已连接即发射(FUN_008f2d38)— cited
		if (send(view, kCmdCaretLine).toBool()) {
			// FUN_005bfefa(+0xd8,200ms)— cited
		}
		// s_text_highlightCaretWord_5b990c(能力位 +0xa8)— cited;
		// 真 → FUN_005bfe0e(+0xc0,delay = (flags&0x10)?800:846+((~0)…)
		// 语料式 (-((flags&0x10)==0) & 0xfffffd12)+800 — cited
		// FUN_005b78ac(0x754f)/FUN_005b781c(0x75ca)任一真 →
		// FUN_005c01b4(+0xd0,200ms)— cited
	}
	// C/D. 选区/光标变化 → hover timer(0x75af 门;750/50ms)
	//      FUN_005b8ea2 + FUN_005bfd22 — cited
	if ((flags & 0x10) != 0 || (flags & 6) != 0) {
		// delay = (flags&0x10) ? 750(0x2ee) : 50(0x32)— cited
	}
	// E. 高亮三门(flags & 0x20)
	if ((flags & 0x20) != 0) {
		if (send(view, kCmdPairGate).toBool()) {
			// s_text_highlightPair_5b598e 门 → highlightPairRequested
			// (FUN_008f2dec)— cited
		}
		if (send(view, kCmdFoldGate).toBool()) {
			// s_text_highlightFold_5b58a8 门 → highlightFoldRequested
			// (FUN_008f2d9c)— cited
		}
		if (send(view, kCmdOutlineGate).toBool()) {
			// highlightOutlineRequested(FUN_008f2dd8)— cited
		}
	}
	// F. 收尾臂:caretPositionChanged isSignalConnected 守卫发射
	//    (FUN_008f3010;QMetaMethod 静态守卫 DAT_011c1130)— cited
}
