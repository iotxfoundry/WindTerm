#pragma once

#include <QString>

class QKeyEvent;
class QWidget;

class SafeEditFace;

// SafeEditBehavior — SafeEdit 行为族(自由函数;宿主 SafeEditFace 字段:
//   +0x70 QToolButton* +0x78 int kind +0x7c byte +0x80 int dotsLen +0x84
//   u16 dotsWidth +0x88 QString dots)。
//
// 出处(真身):
//   0x005646ae(148B)ctor     — 字段清零 + echoMode(kind 1→0/2→3/else→2);
//   0x005642ea(431B)造可见钮 — kind 0/3 门 + QToolButton(king::invisible);
//   0x005641d2(280B)接线     — clicked→0x00563f9f;kind==3 加 textChanged→dots;
//   0x00563f9f(524B)toggle 槽 — 图标/tooltip/echoMode 切换 + setFocus(7);
//   0x00563e90(271B)dots 游走 — rand()&0x80000003(负修正)+1 累计;
//   0x00564616(88B)updateDotsWidth — SE_LineEditContents(0x23)像素宽;
//   0x00564676(56B)changeEvent — type 100 先 0x00564616 再基类;
//   0x005644ce(34B)focusEvent — +0x7c 非 0 → focusIn+setFocus(3)/否则 focusOut;
//   0x005644f0(277B)paintEvent — kind3+dots 非空+未勾 → drawControl(0x12)+文本;
//   0x00564750(461B)质量槽    — 正则校验 → tooltip/property/信号(regexValidated);
//   0x00564936(336B)wireQuality — toggled/textChanged→闭包 0x00565840→0x00564750。

// ctor 0x005646ae(148B)真身(基面由 SafeEditFace ctor 承;此处为字段腿)。
void safeEditInit(SafeEditFace *edit, int kind);
// 0x005642ea(431B)真身。
void safeEditBuildToggle(SafeEditFace *edit);
// 0x005641d2(280B)真身。
void safeEditWireToggle(SafeEditFace *edit);
// 0x00563f9f(524B)真身:toggled(bool checked)。
void safeEditToggleChecked(SafeEditFace *edit, bool checked);
// 0x00563e90(271B)真身:textChanged → dots 长度随机游走。
void safeEditDotsResize(SafeEditFace *edit, int newLen);
// 0x00564616(88B)真身。
void safeEditUpdateDotsWidth(SafeEditFace *edit);
// 0x00564676(56B)真身(changeEvent;type 100 = 语料字面)。
void safeEditChangeEvent(SafeEditFace *edit, int eventType);
// 0x005644ce(34B)真身(focusIn/out 门)。
void safeEditFocusGate(SafeEditFace *edit, bool focusIn);
// 0x00564750(461B)真身。
void safeEditValidateRegex(SafeEditFace *edit);
// 0x00564936(336B)真身。
void safeEditWireQuality(SafeEditFace *edit);
