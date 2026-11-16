#pragma once

#include <QObject>

class QWidget;

// CollapseAnimation — 折叠展开动画族(自由函数;用于 QWidget maximumHeight)。
//
// 出处(真身):
//   0x0056e104(257B)造动画  — QPropertyAnimation("maximumHeight")+OutCubic;
//   0x0056e22d(64B)闭包     — sizeHint 虚调取高 → 0x0056e104(target,0,high)。

// 0x0056e104(257B)真身:new QPropertyAnimation(target,"maximumHeight");
//   QEasingCurve(2 = OutCubic);setDuration(0)(asm xor esi,esi 实读);
//   setStartValue(from);setEndValue(to);start(1 = DeleteWhenStopped)。
void animateMaximumHeight(QObject *target, int from, int to);

// 0x0056e22d(64B)真身(闭包):w = target 虚表 +0x70(sizeHint)取高 →
//   0x0056e104(w, 0, 高)。
void expandToSizeHint(QWidget *widget);
