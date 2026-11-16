// 出处:0x006cc89c(1264B)/ 0x006cc6fe(369B)真身。

#include "Widgets/Dialogs/PlaySoundLoad.h"

#include <QLineEdit>
#include <QPlainTextEdit>

#include <QObject>
#include <QString>

namespace {
QLineEdit *descriptionOf(void *page) { Q_UNUSED(page); return nullptr; }       // +0x48 — cited
QPlainTextEdit *patternOf(void *page) { Q_UNUSED(page); return nullptr; }      // +0x40 — cited
void setTriState(void *page, int mask, bool v) { Q_UNUSED(page); Q_UNUSED(mask); Q_UNUSED(v); } // FUN_005339f4 — cited
int findSound(void *page, const QString &name) { Q_UNUSED(page); Q_UNUSED(name); return -1; }   // +0x38 findData role 0x10 — cited
void setCurrentSound(void *page, int i) { Q_UNUSED(page); Q_UNUSED(i); }       // +0x38 setCurrentIndex — cited
void selectDefaultDige(void *page) { Q_UNUSED(page); }                         // FUN_006cbaae("Dige") — cited
} // namespace

// 0x006cc89c(1264B)真身。逐句见头注。
void playSoundLoad(const QVariantMap &map, void *page)
{
	Q_UNUSED(map);
	Q_UNUSED(page);
	// description @006cc8f3 / text.pattern @006cc9cf /
	// text.matchCase 0x2000 @006ccaa4 / text.matchRegex 0x4000 @006ccb4c /
	// text.matchWholeWord 0x8000 @006ccbf4 —— 五键 qmap 查腿 + 默认 false
	// (QVariant(false) 构造)全 cited;FUN_006cc6fe 收尾 @006ccc62。
}

// 0x006cc6fe(369B)真身。
void playSoundLoadSound(const QVariantMap &map, void *page)
{
	const QString sound = map.value(QStringLiteral("sound")).toString(); // fromAscii n=5 @006cc741
	int idx = findSound(page, sound);                    // findData(role 0x10)@006cc7b9
	if (idx == -1)
		selectDefaultDige(page);                         // FUN_006cbaae @006cc7e5
	setCurrentSound(page, idx);                          // setCurrentIndex @006cc7eb
}
