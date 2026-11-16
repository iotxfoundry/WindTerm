// 出处:0x005c5daa(951B,marker_showTooltip 真身)。

#include "Terminal/MarkerTooltip.h"

#include <QMetaMethod>
#include <QPoint>
#include <QToolTip>
#include <QVariant>
#include <QVariantMap>
#include <QWidget>

namespace {
QVariantMap markerInfo(void *widget);   // vtable +0x1d8 — cited
void emitCustomSignal(void *widget, quintptr a2, quintptr a3, void *info); // 0x008f357a — cited
} // namespace

// 0x005c5daa(951B)真身。四条结论与三个字面串见头注。
void showMarkerTooltip(QWidget *widget, quintptr a2, quintptr a3, void *info)
{
	if (info == nullptr) {
		const QVariantMap map = markerInfo(widget);
		const QString text = map.value(QStringLiteral("text")).toString();
		const QString type = map.value(QStringLiteral("type")).toString();

		if (!text.isEmpty() && type == QLatin1String("url")) {
			const QPoint pos = widget->mapToGlobal(QPoint(0, 0));
			const QString html =
			    QStringLiteral("<p style='white-space:pre'>") + text + QStringLiteral("<br/><b>")
			    + QStringLiteral("Ctrl+Click to follow link") + QStringLiteral("</b>");
			QToolTip::showText(pos, html, nullptr);
			return;
		}
	}

	// 非 url(或外部给了 info):走信号腿;未连接则什么都不做
	// 语料:QMetaMethod::fromSignalImpl 存于函数内静态(__cxa_guard 守卫)
	static const QMetaMethod kSignal = customSignalMethod(); // 0x008f357a 的对应信号 — cited
	if (!widget->isSignalConnected(kSignal))
		return;
	emitCustomSignal(widget, a2, a3, info);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QMetaMethod customSignalMethod() { return QMetaMethod(); } // 0x008f357a 的对应信号 — cited
QVariantMap markerInfo(void *) { return QVariantMap(); } // vtable +0x1d8 — cited
void emitCustomSignal(void *, quintptr, quintptr, void *) { } // 0x008f357a — cited
} // namespace
