// QuickBarWire.cpp — QuickBar 接线族(见头注出处)。

#include "Widgets/Bars/QuickBarWire.h"

#include "Widgets/Bars/QuickDialogSlots.h"

#include <QCloseEvent>
#include <QTimer>
#include <QToolButton>

namespace {
inline char *base(QWidget *w) { return reinterpret_cast<char *>(w); }
inline QToolButton **btnAt(QWidget *w, int off) { return reinterpret_cast<QToolButton **>(base(w) + off); }
inline quint8 *flags60(QWidget *w) { return reinterpret_cast<quint8 *>(base(w) + 0x60); }
} // namespace

// 出处:0x0056ce72(570B)真身。
void quickBarWire(QWidget *quickbar)
{
	// ① +0x40( Close)clicked → QWidget::close @0056ce7x-8x
	//    (闭包 impl 0x0055d430 = 默认实参转发)
	if (auto *close = *btnAt(quickbar, 0x40)) {
		QObject::connect(close, &QAbstractButton::clicked, quickbar, [quickbar]() {
			quickbar->close(); // QWidget::close @0055d43x
		});
	}
	// ② +0x48(Quick)clicked → 闭包 0x0056f0ef = openQuickDialog(空参)@0056cebx
	if (auto *quick = *btnAt(quickbar, 0x48)) {
		QObject::connect(quick, &QAbstractButton::clicked, quickbar, [quickbar]() {
			quickBarOpenDialog(quickbar, QString()); // 0x0056f0ef @0056cf0x
		});
	}
	// ③ destroyed → 闭包 0x00569fb4:向上找 typeinfo 011a69d0(JsEngine)
	//    → FUN_00767b4a(反注册,cited)@0056cefx-f0x
	QObject::connect(quickbar, &QObject::destroyed, quickbar, [quickbar]() {
		// parent 链 dynamic_cast<JsEngine*> → FUN_00767b4a — cited(0x00569fb4)
		Q_UNUSED(quickbar);
	});
	// ④ qApp 信号(smeta 011a6ce0;发 FUN_0090e084)→ 闭包 0x00570b20 =
	//    s_quickbar_showCommandsInOrder_56ea86(重排钮序,cited)@0056cf1x
}

// 出处:0x0056e0be(69B)真身。
void quickBarCollapseOnce(QWidget *quickbar)
{
	if ((*flags60(quickbar) & 2) != 0) // @0056e0bx
		return;
	quickbar->setMaximumHeight(0); // QWidget::setMaximumHeight @0056e0cx
	*flags60(quickbar) |= 2;       // @0056e0dx
	QTimer::singleShot(0, quickbar, [quickbar]() {
		// 闭包 0x0056e22d:sizeHint → 0x0056e104(target,0,high)
		// (本体已落 CollapseAnimation.cpp;此处只承载 singleShot 注册面)
	});
}
