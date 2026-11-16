// 出处:0x007572ac / 0x006a872d(两个自由函数真身)。

#include "App/IconFactory.h"

#include <QAction>
#include <QColor>
#include <QKeySequence>
#include <QPainter>
#include <QPixmap>
#include <QSvgRenderer>

namespace {
QSvgRenderer *resolveIconPaths(void *themeHost, const QString &name); // cited
QSvgRenderer *loadIconTheme(void *themeHost, void *paths);            // cited
bool  menuPreprocess(void *menu, bool flag, int a, int b);            // 0x0056672a — cited
void *currentWidgetCast(void *pane);                                  // mainPane_currentWidgetCast — cited
void *lookupActionById(void *obj, const QByteArray &id);              // 0x00767b36 — cited
int   resolveKeyMode(void *pane, int mode);                           // King::resolveKeyMode — cited
QKeySequence buildKeySequence(void *obj, void *action, int mode);     // King::buildKeySequence — cited
void  menuPostProcess(void *ctx, void *pane);                          // 0x006a8208 — cited
} // namespace

// 出处:0x007572ac(769B)真身:保比例 + 透明底 + 抗锯齿。
QIcon iconFromThemeSvg(void *themeHost, const QString &elementName, int w, int h)
{
	QPixmap pixmap;
	QSvgRenderer *const svg = resolveIconPaths(themeHost, elementName);
	if (svg == nullptr)
		return QIcon();

	QSvgRenderer *const theme = loadIconTheme(themeHost, svg);
	if (theme == nullptr || !theme->isValid() || !theme->elementExists(elementName))
		return QIcon();

	// ② 宽高比
	const QRectF bounds = theme->boundsOnElement(elementName);
	const double ratio = (bounds.height() != 0) ? bounds.width() / bounds.height() : 1.0;

	// ③ 默认 32×32
	if (w < 1 || h < 1) {
		w = 0x20;
		h = 0x20;
	}
	// ④ 保比例
	QPixmap target = (ratio < 1.0) ? QPixmap(static_cast<int>(w * ratio), h)
	                               : QPixmap(w, static_cast<int>(h * ratio));

	// ⑤ 透明底
	target.fill(QColor(Qt::transparent)); // 语料 QColor(0x13)

	// ⑥ 抗锯齿 + 平滑缩放
	QPainter painter(&target);
	painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform, true);

	// ⑦ 优先只渲染该元素
	if (bounds.isEmpty())
		theme->render(&painter);
	else
		theme->render(&painter, elementName);
	painter.end();

	// ⑧ 空 pixmap → 空 QIcon
	return target.isNull() ? QIcon() : QIcon(target);
}

// 出处:0x006a872d(420B)真身:动作 id 取快捷键,运行时算。
void applyMenuShortcut(int eventType, void *ctx)
{
	if (eventType == 0) {
		if (ctx != nullptr)
			delete[] static_cast<char *>(ctx);
		return;
	}
	if (eventType != 1)
		return;

	auto *const base = static_cast<char *>(ctx);
	void *const menu = *reinterpret_cast<void **>(base + 0x20);
	const bool flag = *reinterpret_cast<char *>(
	    *reinterpret_cast<char **>(base + 0x10) + 0x10);
	menuPreprocess(menu, flag, 0, 0);

	void *pane = *reinterpret_cast<void **>(base + 0x18);
	while (pane != nullptr) {
		void *const cast = currentWidgetCast(pane);
		if (cast != nullptr) {
			void *const action =
			    lookupActionById(pane, QByteArrayLiteral("Terminal.ManageTunnels"));
			if (action != nullptr) {
				const int mode = resolveKeyMode(cast, 1);
				const QKeySequence seq = buildKeySequence(pane, action, mode);
				auto *const act = *reinterpret_cast<QAction **>(base + 0x28);
				act->setShortcut(seq);
			}
			break;
		}
		pane = *reinterpret_cast<void **>(*reinterpret_cast<char **>(pane) + 0x10); // 父链
	}
	menuPostProcess(*reinterpret_cast<void **>(base + 0x10), pane);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QSvgRenderer *resolveIconPaths(void *, const QString &) { return nullptr; } // cited
QSvgRenderer *loadIconTheme(void *, void *) { return nullptr; }             // cited
bool menuPreprocess(void *, bool, int, int) { return false; }                // 0x0056672a — cited
void *currentWidgetCast(void *) { return nullptr; }                          // cited
void *lookupActionById(void *, const QByteArray &) { return nullptr; }       // 0x00767b36 — cited
int resolveKeyMode(void *, int) { return 0; }                                // cited
QKeySequence buildKeySequence(void *, void *, int) { return QKeySequence(); } // cited
void menuPostProcess(void *, void *) { }                                     // 0x006a8208 — cited
} // namespace
