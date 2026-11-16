#pragma once

#include <QVariantMap>

class QString;

// PlaySoundLoad — PlaySoundDialog 的配置装载腿(0x006cc89c,1264B)。
//
// 出处:0x006cc89c(1264B,0021.c:59534,语料名 s_text_matchWholeWord_6cc89c
// —— **名不副实**,实为触发器"播放声音"页的 map→控件回填)真身。
//
// 宿主字段(实读):
//   +0x40 QPlainTextEdit(pattern);+0x48 QLineEdit(description);
//   +0x38 复选按钮组宿主(FUN_005339f4 设 0x2000/0x4000/0x8000 三位);
//   +0x50 声音下拉。
// 逐键(缺省默认,**四键全 fromAscii 实读**):
//   "description"(n=11)→ +0x48 setText;
//   "text.pattern"(n=12)→ +0x40 setPlainText;
//   "text.matchCase"(n=14)→ 位 0x2000(默认 false);
//   "text.matchRegex"(n=15)→ 位 0x4000(默认 false);
//   "text.matchWholeWord"(n=19)→ 位 0x8000(默认 false);
//   收尾 FUN_006cc6fe(369B):"sound" 键 → +0x38 findData(role 0x10),
//     未命中 → FUN_006cbaae(默认 "Dige" — cited)→ setCurrentIndex。
void playSoundLoad(const QVariantMap &map, void *page); // 0x006cc89c(1264B)
void playSoundLoadSound(const QVariantMap &map, void *page); // 0x006cc6fe(369B)
