#pragma once

class SlipButtonFace;

// SlipButtonPaint — SlipButton 自绘腿(自由函数;vt3 = paintEvent 0x0056686a)。
//
// 出处:0x0056686a FUN_0056686a(722B,0017.c)真身:
//   QPainter(this);fontHeight(0x00565d00);轨道色 = flag30bit0 ? +0x78 :
//   +0x60;QPen(宽 2.0);+0x54==-1 → 初值:变体 0 → 2,否则
//   (priv 0x1c−0x14)−fontHeight+3;文本非空(+0x38)且 +0x34==4 → 色 +0x68
//   否则 +0x80;enabled && 色≠+0x78 → darker;setRenderHints(3);
//   drawPath(+0x88 路径);手柄圆:slack/2+2, fontHeight−4;
//   flag30bit1 → lighter 色内圈 drawPie(起始 −0x3c0 + (+0x50+0x3c)*16);
//   尾 QWidget::paintEvent。
//
// ⚠ drawPie/drawEllipse 的 QRectF 实参 Ghidra 折叠(踩坑 18)——结构级落法。

// 0x0056686a(722B)真身(结构级;几何实参折叠段 cited)。
void slipButtonPaint(SlipButtonFace *slip);
