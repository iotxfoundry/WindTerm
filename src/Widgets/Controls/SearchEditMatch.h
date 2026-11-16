#pragma once

#include <QString>

class QWidget;

// SearchEditMatch — SearchEdit 匹配开关族(自由函数;宿主 SearchEditFace 字段:
//   +0x70/+0x78/+0x80 = SwitchButton(matchRegex/matchCase/matchWholeWord))。
//
// 出处(真身):
//   0x00564e6e s_king__matchWholeWord_564e6e(390B)— 三枚 SwitchButton 造钮
//     (action_createShortcut 0x00564a86:tr + king::* 图标 + Alt 快捷键 +
//     QShortcut(activated→click))+ insertRtlAware 三连;
//   0x0056500e(14B)读钮 — isChecked(+0x70 + idx*8);
//   0x0056501c(19B)写钮 — setChecked(+0x70 + idx*8);
//   0x00565030 s_text_matchWholeWord_565030(890B)— JSON 反序列化到钮:
//     text.pattern(toString)/text.matchCase(1)/text.matchRegex(0)/
//     text.matchWholeWord(2)→ filterline_setText;
//   0x0056540a s_text_matchWholeWord_56540a(905B)— JSON 序列化:matchCase(1)/
//     matchRegex(0)/matchWholeWord(2)isChecked + text()→ text.pattern;
//     toJson → QString 返回。

// 0x00564e6e(390B)真身(钮造面;QShortcut 面 cited — action_createShortcut
//   927B 依赖 QShortcut/QKeySequence 全链,独立批次)。
void searchEditBuildMatchButtons(QWidget *edit);
// 0x0056500e(14B)真身。
bool searchEditMatchChecked(QWidget *edit, int idx);
// 0x0056501c(19B)真身。
void searchEditSetMatchChecked(QWidget *edit, int idx, bool on);
// 0x00565030(890B)真身(结构级;QJson 面照序)。
void searchEditApplyMatchJson(QWidget *edit, const QString &json);
// 0x0056540a(905B)真身。
QString searchEditMatchJson(QWidget *edit);
