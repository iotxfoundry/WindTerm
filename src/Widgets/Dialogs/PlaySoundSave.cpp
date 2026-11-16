// 出处:0x006cce1a(687B,playSoundSoundKey 真身)。

#include "Widgets/Dialogs/PlaySoundSave.h"

#include <QComboBox>
#include <QString>

namespace {
QComboBox *soundCombo(void *page) { Q_UNUSED(page); return nullptr; } // +0x38 — cited
} // namespace

// 0x006cce1a(687B)真身。逐句见头注。
QString playSoundSoundKey(const QVariantMap &prev, void *page)
{
	QVariantMap map = prev;                                // 空表起步 @006cce41
	const QString sound = soundCombo(page)->currentText(); // @006cce61
	if (!sound.isEmpty()) {                                // @006cce61 非空才写
		map.insert(QStringLiteral("sound"), sound);        // qmap 写腿 @006cd00b
	}
	// 其余键写回在 0x006cd0fc(3612B)— cited(池内)。
	return map.value(QStringLiteral("sound")).toString();
}
