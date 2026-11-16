#pragma once

#include <QString>

class SlipButtonFace;

// SlipButtonBusyText — SlipButton busy 文案腿(自由函数)。
//
// 出处(真身,0017.c):
//   0x0056647e FUN_0056647e(543B)— setBusyText(text, mode):
//     +0x38 = text;+0x34 = mode;空 → setToolTip("");
//     非空 → tooltip "<pre>%1 <font color=\"red\">%2</font>"(0x23)
//     .arg(text,[yyyy-MM-dd HH:mm:ss](0x15)时间戳);尾 busy(0)
//     (FUN_0056642a)+ update;
//   0x005666c6 FUN_005666c6(92B)— clearBusyText:空串 + mode 4 转发。

// 0x0056647e(543B)真身。
void slipButtonSetBusyText(SlipButtonFace *slip, const QString &text, int mode);
// 0x005666c6(92B)真身。
void slipButtonClearBusyText(SlipButtonFace *slip);
