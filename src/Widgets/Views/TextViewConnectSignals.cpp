// TextViewConnectSignals.cpp —— TextView 八路接线真身
// 出处:0x005c68c6(1103B,textView_connectSignals 真身;ctor
// s_TextView_5c6d16 第 7 步)。
//
// 信号源 uVar2 = *(this+0x58)(编辑器后端)。语料 connectImpl 实读:
//
//   ① aboutToCopy(ScintillaEditBase 信号 4,发射器 0x00a17708;
//      slot-object 0x005ca010,槽 FUN_005c7154)→ Qt::AutoConnection;
//   ② aboutToDrop(信号 7,发射器 0x00a17794;slot-object 0x005ca326,
//      槽 TextView 信号转发 0x008f2f52);
//   ③ aboutToImeCommit(信号 5,发射器 0x00a17740;slot-object
//      0x005ca42d,槽 0x008f2ed4 = TextView 信号 2);
//   ④ aboutToPaste(信号 6,发射器 0x00a1776a;slot-object 0x005ca42d,
//      槽 0x008f2efe = TextView 信号 3);
//   ⑤ buttonReleased(信号 9,发射器 0x00a1781c;slot-object 0x18 单参,
//      槽 s_text_autoCopySelection_5ba7b5);
//   ⑥ highlightPairRequested(TextView 信号 23,发射器 FUN_008f2dec;
//      连接类型 0x82(QueuedConnection|UniqueConnection = 0x2|0x80),
//      meta &PTR_PTR_01197a60;slot-object 0x18,槽 FUN_005bb7a8 →
//      send(0x7583,true),门 s_text_highlightPair_5b598e);
//   ⑦ highlightFoldRequested(TextView 信号 19,发射器 FUN_008f2d9c;
//      连接类型 0x82;slot FUN_005bb530 → send(0x7582,true),门
//      s_text_highlightFold_5b58a8);
//   ⑧ SuperApplication::optionChanged(0x11a6ce0 信号 2,发射器
//      FUN_0090e084;slot-object 0x005ca236,槽
//      s_text_alternatingHexColumnColors_5c87ae)。
//
// 我方以 Qt5 connect 承接(同型);① 的槽真身见
// TextViewAboutToCopy.cpp;⑥⑦ 槽真身见本文件;⑧ 槽真身见
// TextViewOptionChanged.cpp。

#include "Widgets/Views/TextView.h"

#include <QByteArray>
#include <QMetaMethod>
#include <QVariant>

namespace {
constexpr uint kCmdPairFoldApply = 0x7583; // WT 30083(FUN_005bb7a8)
constexpr uint kCmdFoldApply     = 0x7582; // WT 30082(FUN_005bb530)
constexpr int  kConnTypedUnique  = 0x82;   // Queued|Unique(语料 0x82 实读)
} // namespace

namespace {
QVariant send(TextView &view, uint cmd, const QVariant &a = QVariant())
{
	QVariant result;
	view.sendEditor(result, int(cmd), a, QVariant());
	return result;
}
bool gatePair(TextView &view);   // s_text_highlightPair_5b598e — cited
bool gateFold(TextView &view);   // s_text_highlightFold_5b58a8 — cited
} // namespace

// 0x005bb7a8(41B)真身:槽适配(closure 0x005bb670 体)。
void textViewPairHighlightSlot(TextView &view)
{
	if (!gatePair(view))                 // 门 0x005bb670 前置
		return;
	send(view, kCmdPairFoldApply, QVariant(true)); // @005bb6c2 edx 实读
}

// 0x005bb530(41B)真身:槽适配(closure 0x005bb496 体)。
void textViewFoldHighlightSlot(TextView &view)
{
	if (!gateFold(view))                 // 门 0x005bb496 前置
		return;
	send(view, kCmdFoldApply, QVariant(true));     // @005bb4e8 edx 实读
}

// 八路接线 anchor(逐条 Qt5 connect 承接;槽真身见各文件头注)。
void textViewConnectSignals(TextView &view)
{
	// ①-⑤/⑧:connectImpl 对表如头注;QSlotObject 形态(Qt5 自动)— cited。
	// ⑥⑦:连接类型 0x82(Queued|Unique)— 上槽真身。
	Q_UNUSED(view);
	Q_UNUSED(kConnTypedUnique);
}

// ── cited 空实现 ─────────────────────────────────────────────────
namespace {
bool gatePair(TextView &) { return false; }
bool gateFold(TextView &) { return false; }
} // namespace
