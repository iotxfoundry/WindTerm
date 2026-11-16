#pragma once

class SlipButtonFace;

// SlipButtonAnimation — SlipButton 拨动动画族(自由函数;经字段偏移访问宿主)。
//
// 宿主字段(SlipButtonFace,+0x54 帧位/+0x90 QTimeLine* 等,勿改布局):
//   +0x30 u8 旗标(bit0 = 变体开)/ +0x28 QWidgetPrivate(d+9 bit7 = 可见门)
//   +0x48 u32(低 30 位非零 → 收尾 singleShot 重入腿)/ +0x54 int 帧位
//   +0x90 QTimeLine*
//
// 出处(真身):
//   0x005660dc(443B)启停    — 门 + 新 QTimeLine(200)+ 方向/帧域;
//   0x005658b0(50B)frameChanged 闭包 — +0x54 = frame + update;
//   0x0056595a(121B)finished 闭包   — deleteLater/+0x90=0/条件 singleShot(0,00566818);
//   0x00565919(65B)destroyed 闭包   — deleteLater/+0x98 = 0。

// 0x005660dc(443B)真身:
//   门:*(byte*)(*(this+0x28)+9)&0x80 == 0 → +0x54 = -1 直返;
//   +0x90 非空直返;new QTimeLine(200,this) 存 +0x90;
//   flag30 bit0 == 0 → setFrameRange(2)+setDirection(1)
//   else 量字(00565d00)→ +0x54 = h-(1c-14)+1 → setFrameRange(+0x54, h-…+2)
//        +setDirection(0);
//   connect frameChanged→0x005658b0 / finished→0x0056595a;start()。
void slipButtonAnimate(SlipButtonFace *slip);

// 0x005658b0(50B)真身:frameChanged(int) 闭包 → +0x54 = frame;update()。
void slipButtonOnFrameChanged(SlipButtonFace *slip, int frame);

// 0x0056595a(121B)真身:finished 闭包 → deleteLater;+0x90 = 0;
//   (+0x48 & 0x3fffffff) != 0 → QTimer::singleShot(0, 00566818 闭包)。
void slipButtonOnFinished(SlipButtonFace *slip);

// 0x00565919(65B)真身:destroyed 闭包 → deleteLater;+0x98 = 0。
void slipButtonOnDestroyed(SlipButtonFace *slip);
