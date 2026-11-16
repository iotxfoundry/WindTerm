#pragma once

#include <QString>

class QProgressBar;
class QWidget;

// PasswordQuality — 密码质量评分族(自由函数;宿主 LockScreen +0x78 QProgressBar)。
//
// 出处(真身):
//   0x00561af0(430B)评分   — UTF-16 逐字符四类计数 + runLength 扣分;
//   0x00561c9e(129B)落分  — setValue + property "state" + refreshWidgetStyle。

// 0x00561af0(430B)真身:
//   空串 → 1;逐字符分类:A-Z/QChar::category==0xe→upper、a-z/0xf→lower、
//   0-9/isNumber→digit、其余→other;相邻同 category 且 i<0xb → runLength++、
//   异类 → runLength--;长度 <5→基分 0、<8→5、else 20;四类各 ==1→+10、
//   >1→+20;总分 = 基分 − runLength,clamp [1,100]。
int passwordQualityScore(const QString &text);

// 0x00561c9e(129B)真身:meter->setValue(score);score<0x3c → property
//   "state"="Error" 否则空;King::refreshWidgetStyle(meter,false)。
void passwordQualityApply(QProgressBar *meter, const QString &text);
