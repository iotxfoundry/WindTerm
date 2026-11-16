// TextViewMarginFace.cpp —— margin face 下发腿真身(FUN_005bedca,196B)。
// 消费点:s_text_alternatingHexColumnColors_5c2196 固定步(text.tabSize
// 之后、useTabPosition 之前)。
//
// 语料逐句(view):
//   ① 沿父链(+8/+0x10)dynamic_cast 到 MainWindow(0x011a69d0
//      "10MainWindow" 实读);
//   ② 命中:state = FUN_0075319a(DAT_011c1ce0, mainWindow)——全局仓取值
//      (0x11c1ce0 主窗状态仓;SuperApplication 域)— cited;
//   ③ send(0x4e75=20085, QVariant(state))— margin face 下发;
//   ④ 未命中主窗 → 直接返回(不下发)。
//
// FUN_005beea3(8B)= 同型薄壳(FUN_005bedca(*param_2) — moc 转发)。

#include "Widgets/Views/TextView.h"

#include <QVariant>

namespace {
constexpr uint kCmdMarginFace = 0x4e75; // EXT 20085
} // namespace

// cited 面
namespace {
quint64 windowStateOf(void *mainWindow);   // FUN_0075319a(DAT_011c1ce0) — cited
void *parentMainWindow(TextView &view);    // 父链 dynamic_cast(0x011a69d0)— cited
} // namespace

// 0x005bedca(196B)真身。
void textViewMarginFaceApply(TextView &view)
{
	void *win = parentMainWindow(view);            // ① — cited
	if (win == nullptr)
		return;                                     // ④ 未命中即返
	const quint64 state = windowStateOf(win);       // ② — cited
	QVariant result;
	view.sendEditor(result, int(kCmdMarginFace),
	                QVariant::fromValue<quint64>(state),
	                QVariant());                    // ③ @005bee66-0x4a
}

// 0x005beea3(8B)真身:薄转发(FUN_005bedca(*param_2))。
void textViewMarginFaceApplyOf(TextView &view) { textViewMarginFaceApply(view); }

// ── cited 空实现 ─────────────────────────────────────────────────
namespace {
quint64 windowStateOf(void *) { return 0; }
void *parentMainWindow(TextView &) { return nullptr; }
} // namespace
