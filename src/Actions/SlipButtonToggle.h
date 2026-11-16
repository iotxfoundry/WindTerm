#pragma once

class SlipButtonFace;

// SlipButtonToggle — SlipButton 状态翻转腿(自由函数)。
//
// 出处(真身,0017.c):
//   0x0056672a FUN_0056672a(179B)— setChecked(on, busyFlag, emit):
//     busy(bit1)同步(0x0056642a);位 bit0 != on:
//       +0x90 空 → 位写 + +0x40 QVariant 清 + 启动动画(0x005660dc)+
//       emit 需要时发 toggled(0x008faeac);
//       +0x90 忙 → 挂起 QVariant 到 +0x40(与 +0x48 交换)+0x48 位 |= 计数
//       (0x3fffffff 域,由 0x0056595a/0x00566818 收尾);
//     同值 → +0x40 清;
//   0x005667de FUN_005667de(58B)— toggle:取反 bit0 → setChecked(…,1)+ 发
//     clicked(0x008fae78);
//   0x00566818 FUN_00566818(81B)— singleShot 闭包:+0x48 低 30 位 == 0 直返;
//     toBool(+0x40)→ setChecked(v,0,0)。

// 0x0056672a(179B)真身。
void slipButtonSetChecked(SlipButtonFace *slip, bool on, bool busyFlag, bool emitToggled);
// 0x005667de(58B)真身。
void slipButtonToggle(SlipButtonFace *slip);
// 0x00566818(81B)真身(singleShot 收尾闭包)。
void slipButtonDeferredApply(SlipButtonFace *slip);
