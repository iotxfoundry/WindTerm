// 出处:0x007531fa(764B,theme_ansiColor 真身)。

#include "Terminal/AnsiColorName.h"

#include <QColor>

namespace {
void *findAncestorOfKind(void *widget);              // dynamic_cast 目标类 — cited
void *activeSchemeFor(void *themeHost, void *pane);  // 0x0075319a — 已落地(TerminalColors)
void *schemeLookupStyle(void *scheme, const QString &name); // 0x009ba94c — 已落地
QColor colorOfStyleNode(void *node, int index);      // 0x0094a576 — cited
} // namespace

// 0x007531fa(764B)真身。五条结论见头注。
QString ansiColorName(void *themeHost, void *widget, const QString &name)
{
	// ① 只有含 ".ansi" 才解析
	if (!name.contains(QLatin1String(".ansi")))
		return name;

	// ② 父链找特定类
	void *const pane = findAncestorOfKind(widget);

	// ③ 取活动方案
	void *const scheme = activeSchemeFor(themeHost, pane);
	if (scheme == nullptr)
		return name;

	// ④ 查样式节点(查不到落默认节点)
	void *const node = schemeLookupStyle(scheme, name);

	// ⑤ 取色 → #rrggbb
	const QColor color = colorOfStyleNode(node, 0);
	return color.name(QColor::HexRgb);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void *findAncestorOfKind(void *) { return nullptr; }                     // cited
void *activeSchemeFor(void *, void *) { return nullptr; }                // 0x0075319a — cited
void *schemeLookupStyle(void *, const QString &) { return nullptr; }     // 0x009ba94c — cited
QColor colorOfStyleNode(void *, int) { return QColor(); }                // 0x0094a576 — cited
} // namespace
