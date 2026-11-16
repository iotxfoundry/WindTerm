// 出处:0x006ca13a(161B,passwordAccept 真身)。

#include "Widgets/Dialogs/PasswordAcceptLeg.h"

#include <QString>

namespace {
QString passwordText(void *dlg) { Q_UNUSED(dlg); return QString(); } // FUN_006ca128 — cited
bool checkMasterPassword(const QString &t) { Q_UNUSED(t); return false; } // 80542c — cited
void showRetry(void *dlg) { Q_UNUSED(dlg); }                          // FUN_006c9f66 — cited
} // namespace

// 0x006ca13a(161B)真身。逐句见头注。
void passwordAccept(void *dlg)
{
	const QString text = passwordText(dlg);                    // @006ca165
	if (checkMasterPassword(text))                             // @006ca16f
		return;                                                // accept() @006ca177 — cited
	showRetry(dlg);                                            // FUN_006c9f66 @006ca189
	// +0x40 selectAll + setFocus(3)@006ca193 — cited
}
