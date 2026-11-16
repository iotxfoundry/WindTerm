// MonoLogoButtons.cpp — 标题行三钮装配(见头注出处)。

#include "Widgets/Bars/MonoLogoButtons.h"

#include "Widgets/Bars/BarFaces.h"

#include <QHBoxLayout>
#include <QMenu>
#include <QToolButton>

#include "App/ThemeIcons.h"

namespace {
inline char *base(QWidget *w) { return reinterpret_cast<char *>(w); }
inline QHBoxLayout **lay38(QWidget *w) { return reinterpret_cast<QHBoxLayout **>(base(w) + 0x38); }
inline QToolButton **btnAt(QWidget *w, int off) { return reinterpret_cast<QToolButton **>(base(w) + off); }
inline QMenu **menu58(QWidget *w) { return reinterpret_cast<QMenu **>(base(w) + 0x58); }
} // namespace

// 出处:0x0056d0ac(1831B)真身(结构级)。
void monoLogoBuild(QWidget *quickbar)
{
	*lay38(quickbar) = new QHBoxLayout; // +0x38 @0056d0cd

	auto mk = [&](const char *objectName, const char *tip, const char *icon) {
		auto *b = new QToolButton(quickbar); // 0x30,父=宿主 @0056d116
		b->setObjectName(QString::fromLatin1(objectName)); // @0056d131
		b->setToolTip(tr(tip));                            // @0056d16f
		b->setIcon(ThemeIcons::loadSvg(QString::fromLatin1(icon), QString())); // @0056d1bb
		b->setAutoRaise(true); // @0056d217(实参折叠→true,cited)
		b->setFocusPolicy(Qt::NoFocus); // setFocusPolicy(0)@0056d4d2
		return b;
	};
	*btnAt(quickbar, 0x40) = mk("CloseButton", "Close", "king::close");   // +0x40 @0056d21x
	*btnAt(quickbar, 0x48) = mk("ConfigButton", "Config", "king::config"); // +0x48 @0056d37x
	auto *quick = mk("QuickButton", "Quick", "king::monoLogo");            // @0056d3dx
	*btnAt(quickbar, 0x50) = quick;                                        // +0x50 @0056d4dc

	*menu58(quickbar) = new QMenu(quick); // +0x58 = QMenu(+0x50)@0056d512
	quick->setMenu(*menu58(quickbar));    // @0056d52b
	quick->setPopupMode(QToolButton::MenuButtonPopup); // setPopupMode(2)@0056d52x
	quick->setText(tr("Quick"));          // tr(0xc8a3d9)@0056d573
	(*menu58(quickbar))->setToolTipsVisible(true); // @0056d59f

	(*lay38(quickbar))->setContentsMargins(0, 0, 0, 0); // 外布局 margins 全零 @0056d5a4
	(*lay38(quickbar))->addStretch(1);                  // @0056d5cb

	auto *inner = new QHBoxLayout;                       // 内布局 @0056d52b 后段
	inner->setContentsMargins(0, 0, 0, 0);               // @0056d5d0
	inner->setSpacing(0);                                // setSpacing(0)@0056d5ed
	inner->addWidget(quick);                            // +0x50 @0056d5f7
	inner->addLayout(*lay38(quickbar));                 // 外布局 @0056d607
	inner->addWidget(*btnAt(quickbar, 0x48));           // Config @0056d618
	inner->addWidget(*btnAt(quickbar, 0x40));           // Close @0056d628
	quickbar->setLayout(inner);                          // setLayout @0056d63x
}
