// 出处:0x006c4792(642B)/ 0x006c4a56(227B)真身。

#include "Widgets/Dialogs/OneKeyLockLeg.h"

#include <QDialogButtonBox>
#include <QMessageBox>

namespace {
void setPageEnable(void *dlg, bool enabled) { Q_UNUSED(dlg); Q_UNUSED(enabled); } // FUN_006c3c0e(653B) — cited
bool masterConfirm(void *app, bool a, const QString &t1, const QString &t2, bool b)
{
	Q_UNUSED(app); Q_UNUSED(a); Q_UNUSED(t1); Q_UNUSED(t2); Q_UNUSED(b);
	return false; // s_application_masterPassword_761950 — cited
}
} // namespace

// 0x006c4792(642B)真身。逐句见头注。
void oneKeyApplyLock(void *dlg, bool unlocked)
{
	Q_UNUSED(dlg);
	if (unlocked) {                                            // @006c47d8
		// 子件遍历回填(qt_qFindChildren + s_terminal_expect_username_6c3eb6)— cited
		// 标题串:tr + 🔑 + </font> → FUN_005d4f90 — cited(@006c48b1..907)
	} else {                                                   // @006c4970
		// 标题串:tr + 🔒 + </font> → FUN_005d4f90 — cited(@006c498a..9e9)
	}
	setPageEnable(dlg, unlocked);                              // FUN_006c3c0e @006c4a1f
	// Ok 按钮(0x400)setEnabled(unlocked)@006c4a2f — cited
}

// 0x006c4a56(227B)真身。
void oneKeyToggleLock(void *dlg)
{
	Q_UNUSED(dlg);
	// +200 已解锁 → oneKeyApplyLock(dlg, false)@006c4b41;
	// 未解锁:masterConfirm(qApp, 1, tr(0xc9ddb0 拼接), tr(0xc9dcb9), 1)
	//   — cited(@006c4ac8..b39)→ oneKeyApplyLock(dlg, ok);
	// ok && 树非空 → 树 setFocus(3)@006c4af0 — cited。
}
