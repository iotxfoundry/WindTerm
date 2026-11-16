#pragma once

// PlaySoundWidget — 播放声音预览件(PlaySoundDialog 内嵌)。
//
// 出处:
//   0x006cc226(71B)ctor:QWidget(parent,0)+ vtable PlaySoundWidget_vtable
//     + 副 011a1d00;**+0x48 = 0**(播放器槽清 0)→ 装配 0x006cbeee +
//     接线 0x006cb956;
//   0x006cbeee(735B)装配:QHBoxLayout + QFormLayout;
//     +0x40 提示 QLabel;+0x30 "&Test" 按钮 0xc9dfa8(图标 king::start);
//     +0x38 = FUN_006cbe40(157B:combo_makeSearchCombo 0x48 — cited +
//       声音名列表插入 + singleShot(0, FUN_006cbb71)默认选 "Dige");
//     form 两行:&Sound Name: 0xc9dfae(= +0x38 combo)/
//       Sound Duration: 0xc9dfbb;tabOrder combo→Test;焦点代理 = combo;
//   0x006cb956(343B)接线:+0x38 currentTextChanged → FUN_006cb6a8(633B
//     QMediaPlayer 播放腿 — cited);+0x30 clicked → FUN_006cb2a0 — cited;
//   0x006cb4e5(392B)播放状态腿(stateChanged 槽):state==1 → 图标
//     king::stop,否则 king::start(设回 +0x30 按钮)。
void playSoundWidgetInit(void *w);   // 0x006cc226(71B)
void playSoundWidgetBuild(void *w, QLayout *layout); // 0x006cbeee(735B)
void playSoundStateIcon(void *w, int state);         // 0x006cb4e5(392B)
