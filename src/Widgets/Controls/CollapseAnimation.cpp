// CollapseAnimation.cpp — 折叠展开动画族(见头注出处)。

#include "Widgets/Controls/CollapseAnimation.h"

#include <QPropertyAnimation>
#include <QVariantAnimation>
#include <QWidget>

// 出处:0x0056e104(257B)真身。
void animateMaximumHeight(QObject *target, int from, int to)
{
	auto *anim = new QPropertyAnimation(target, QByteArrayLiteral("maximumHeight")); // @0056e134-14c
	QEasingCurve curve(QEasingCurve::OutCubic); // 2 = OutCubic @0056e17d
	anim->setEasingCurve(curve);                // @0056e17d
	anim->setDuration(0);                       // 语料 asm:xor esi,esi @0056e18x
	anim->setStartValue(QVariant(from));        // @0056e1a5
	anim->setEndValue(QVariant(to));            // @0056e1ax
	anim->start(QAbstractAnimation::DeleteWhenStopped); // start(1) @0056e1bx
}

// 出处:0x0056e22d(64B)真身(闭包)。
void expandToSizeHint(QWidget *widget)
{
	if (widget == nullptr)
		return;
	const int high = widget->sizeHint().height(); // vt+0x70 虚调 @0056e24a
	animateMaximumHeight(widget, 0, high);        // FUN_0056e104(w,0,high>>32)@0056e252
}
