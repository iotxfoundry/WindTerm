// MarkerTooltipGate.cpp —— 悬浮事件分诊腿真身(FUN_005c5a96,709B)。
// 与 MarkerTooltip(0x005c5daa,951B)同族:本腿 = hoverEnter 事件
// (ScintillaEditBase 信号 28,0x008f377c)前置分诊;marker_showTooltip
// = hoverLeave 同型腿(信号 28,0x008f357a)。
//
// 语料逐句(widget, a2, a3, flags):
//   (flags & 0x4000000) != 0 时:
//     ① info = vtable+0x1d8(取标记信息 QVariantMap)
//     ② text = info["text"].toString();type = info["type"].toString()
//     ③ type == "url"(0xd0d04e 实读)且 text 非空 →
//        FUN_0075d506(qApp, text)(401B:QDesktopServices::openUrl +
//        失败 QMessageBox 腿)— 命中即返回(不发信号);
//   未命中/flags 无位:
//   ④ hoverEnter 信号(0x008f377c)isSignalConnected 守卫后发射
//      (QMetaMethod 静态守卫 DAT_011c0fb0)。
//
// ⚠ ①/② 信息表读取腿与 0x005c5daa 同型 — cited(MarkerTooltip.cpp)。

#include "Terminal/MarkerTooltip.h"

#include <QMetaMethod>
#include <QVariantMap>
#include <QWidget>

namespace {
constexpr uint kFlagCtrlClick = 0x4000000; // Ctrl+Click 位(0x005c5a9e test)
} // namespace

// cited 面(0x005c5daa 同型信息表腿 + 0x008f377c 信号发射)
namespace {
QVariantMap markerInfoOf(void *widget);                       // vtable+0x1d8 — cited
bool hoverEnterConnected(QWidget &, QMetaMethod &);           // isSignalConnected — cited
void emitHoverEnter(void *w, quintptr a2, quintptr a3, uint f); // 0x008f377c — cited
bool openUrlForType(const QVariantMap &info);                 // FUN_0075d506 — cited
} // namespace

// 0x005c5a96(709B)真身:Ctrl+Click 直开 URL 分诊 + hoverEnter 信号守卫。
void textViewHoverDispatch(QWidget &widget, quintptr a2, quintptr a3,
                           uint flags)
{
	if ((flags & kFlagCtrlClick) != 0) {
		const QVariantMap info = markerInfoOf(&widget);   // ① — cited
		const QString text = info.value(QStringLiteral("text")).toString();
		const QString type = info.value(QStringLiteral("type")).toString();
		if (!text.isEmpty() && type == QLatin1String("url")) {
			if (openUrlForType(info))                     // ③ FUN_0075d506 — cited
				return;                                    // 命中即返回
		}
	}
	// ④ hoverEnter(idx28)守卫发射(DAT_011c0fb0 静态守卫)— cited
	QMetaMethod sig;
	if (hoverEnterConnected(widget, sig))
		emitHoverEnter(&widget, a2, a3, flags);
}

// ── cited 空实现 ─────────────────────────────────────────────────
namespace {
QVariantMap markerInfoOf(void *) { return QVariantMap(); }
bool hoverEnterConnected(QWidget &, QMetaMethod &) { return false; }
void emitHoverEnter(void *, quintptr, quintptr, uint) {}
bool openUrlForType(const QVariantMap &) { return false; }
} // namespace
