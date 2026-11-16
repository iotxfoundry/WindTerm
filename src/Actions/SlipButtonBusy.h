#pragma once

class SlipButtonFace;

// SlipButtonBusy — SlipButton busy 旋转腿(自由函数;+0x98 QTimeLine*)。
//
// 出处(真身,0017.c):
//   0x005662a0 FUN_005662a0(386B)— busy 动画建:+0x98 已有直返;
//     new QTimeLine(1000,this)→+0x98;setFrameRange(0,0x3c);
//     setDirection(0);setLoopCount(0);setUpdateInterval(0x10);
//     frameChanged→闭包 0x005658e2(+0x50 = frame*6 + update);finished→
//     闭包 0x00565919(deleteLater;+0x98=0);start;
//   0x0056642a FUN_0056642a(84B)— busy 置位:flag30 bit1 == 入参直返;
//     位改写(bit1 = 入参);入参 0 → 强停(vt+0x20 = stop)+ +0x98=0 + update;
//     入参 1 → FUN_005662a0。

// 0x005662a0(386B)真身。
void slipButtonBusyStart(SlipButtonFace *slip);
// 0x0056642a(84B)真身。
void slipButtonSetBusy(SlipButtonFace *slip, bool busy);
