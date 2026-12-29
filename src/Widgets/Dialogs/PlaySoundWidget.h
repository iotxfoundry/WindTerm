#pragma once

// PlaySoundWidget — 播放声音预览件(PlaySoundDialog 内嵌)。
//
// 出处:
//   0x006cc226(71B)ctor:QWidget(parent,0)+ vtable PlaySoundWidget_vtable
//     + 副 011a1d00;**+0x48 = 0**(播放器槽清 0)→ 装配 0x006cbeee +
//     接线 0x006cb956;
//   0x006cbeee(735B)装配(QHBoxLayout + QFormLayout,均挂 +0x40/+0x30/+0x38
//     宿主字段):+0x40 提示 QLabel;+0x30 "&Test" 按钮 0xc9dfa8(图标
//     king::start);+0x38 = FUN_006cbe40(157B 声音名下拉 — cited);
//     form->setContentsMargins(全零);两行:&Sound Name: 0xc9dfae(=
//     +0x38 combo)/ Sound Duration: 0xc9dfbb(= hbox{hint,test});setLayout;
//     tabOrder combo→Test;焦点代理 = combo @006cc13c;
//   0x006cb956(343B)接线:+0x38 currentTextChanged → FUN_006cb6a8(633B
//     QMediaPlayer 播放腿 — cited,闭包 impl FUN_006cdfe0);+0x30 clicked →
//     FUN_006cb2a0 — cited(闭包 impl FUN_006ce050);
//   0x006cb4e5(392B)播放状态腿(stateChanged 槽):state==1 → 图标
//     king::stop,否则 king::start(设回 +0x30 按钮)。
void playSoundWidgetInit(void *w);  // 0x006cc226(71B)
void playSoundWidgetBuild(void *w); // 0x006cbeee(735B)
void playSoundWidgetWire(void *w);  // 0x006cb956(343B)
void playSoundStateIcon(void *w, int state); // 0x006cb4e5(392B)
