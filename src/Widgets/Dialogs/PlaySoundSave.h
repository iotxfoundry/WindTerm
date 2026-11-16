#pragma once

#include <QVariantMap>

class QString;

// PlaySoundSave — PlaySoundDialog 的配置写回腿(0x006cce1a,687B)。
//
// 出处:0x006cce1a(687B,0021.c:59798)真身。
//
// 逐句:
//   result = 空表;
//   sound = +0x38 currentText();**非空才写**:
//     map["sound"] = sound(qmap createNode/replace 面在语料内联);
//   (其余键的写回在 0x006cd0fc(3612B,语料名 s_text_matchWholeWord_6cd0fc
//   同样**名不副实**):text.pattern / text.matchRegex(true 时写)/
//   text.matchWholeWord 等 —— 池内,cited。)
// ⚠ 行为面:声音名为空 → **不写 sound 键**(无默认回填)。
QString playSoundSoundKey(const QVariantMap &prev, void *page); // 0x006cce1a(687B)
