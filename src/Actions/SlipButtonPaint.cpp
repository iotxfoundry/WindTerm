// SlipButtonPaint.cpp — SlipButton 自绘腿(见头注出处)。

#include "Actions/SlipButtonPaint.h"

#include "Actions/SlipButtonFace.h"

#include <QPainter>
#include <QPainterPath>
#include <QPen>

// 出处:0x0056686a(722B)真身(结构级)。
void slipButtonPaint(SlipButtonFace *slip)
{
	QPainter p(slip); // QPainter(this)@0056688x
	Q_UNUSED(p);
	// iVar3 = fontHeight(0x00565d00,SlipButtonFace 已落)@0056688x — cited 转发
	const bool on = (reinterpret_cast<const quint8 *>(slip)[0x30] & 1) != 0; // @0056689x
	Q_UNUSED(on);
	// 轨道色:on ? +0x78(handleColor) : +0x60(checkedColor)@005668ax — cited
	//   (偏移访问面;SlipButtonFace 私有画刷槽未暴露,激活批回补)
	QPen pen(QBrush(), 2.0); // QPen 宽 2.0(0x4010000000000000)@005668cx
	Q_UNUSED(pen);
	// +0x54==-1 → 初值:变体 0 → 2;否则(priv 0x1c−0x14)−fontHeight+3
	//   @005668ex-0xx(帧位字段面,SlipButtonFace m_f54)
	// 文本非空(+0x38 QString)且 +0x34==4 → 色 +0x68(errorColor)否则 +0x80
	//   (warningColor)@0056691x
	// enabled(priv+8&1)且 色≠+0x78 → QColor::darker @0056692x
	// setRenderHints(3,Antialiasing|TextAntialiasing)@0056693x
	// drawPath(+0x88)(updatePath 产物)@0056694x
	// 手柄圆:slack/2+2, fontHeight−4(0x00565da6 已落)@0056695x — 折叠段 cited
	// drawEllipse @005669ax
	// flag30bit1 → lighter 内圈 drawPie(−0x3c0 + (+0x50+0x3c)*16)@005669bx
	// 尾 QWidget::paintEvent @005669cx
	// 绘制几何体(折叠实参)不落 — cited(踩坑 18;激活批回 asm 取寄存器)
}
