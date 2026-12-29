// 出处:0x006c4792(642B)/ 0x006c4a56(227B)真身。

#include "Widgets/Dialogs/OneKeyLockLeg.h"

#include "Widgets/Controls/ListWidgetFace.h"
#include "Widgets/Dialogs/ExpectUsernameFill.h"

#include <QAbstractButton>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QModelIndex>

namespace {
void setPageEnable(void *dlg, bool enabled) { Q_UNUSED(dlg); Q_UNUSED(enabled); } // FUN_006c3c0e(653B) — cited
bool masterConfirm(void *app, bool a, const QString &t1, const QString &t2, bool b)
{
	Q_UNUSED(app); Q_UNUSED(a); Q_UNUSED(t1); Q_UNUSED(t2); Q_UNUSED(b);
	return false; // s_application_masterPassword_761950 — cited
}
// 锁钮文案面(FUN_005d4f90):文本落到 +0x58 QToolButton — cited。
void setLockButtonText(void *dlg, const QString &text)
{
	Q_UNUSED(dlg); Q_UNUSED(text); // FUN_005d4f90 — cited
}
} // namespace

// 0x006c4792(642B)真身(asm 实读 0x6c4831..0x6c4938)。
void oneKeyApplyLock(void *dlg, bool unlocked)
{
	auto *host = static_cast<QWidget *>(dlg);
	*reinterpret_cast<char *>(static_cast<char *>(dlg) + 0xc8) = unlocked ? 1 : 0; // *(char*)(dlg+200)@006c4792
	if (unlocked) {                                            // else 分支 @006c47d8
		// qt_qFindChildren_helper(dlg,"",staticMetaObject_01199bc0(
		//   = ListWidgetFace),list,递归 1)@006c47e8:
		const QList<ListWidgetFace *> lists =
		    host->findChildren<ListWidgetFace *>(QString(), Qt::FindChildrenRecursively);
		for (ListWidgetFace *list : lists) {
			QModelIndex idx = list->currentIndex();             // @006c485a(sret=local_78)
			QModelIndex invalid;                                // local_58 = {-1,0,0}
			expectUsernameFill(dlg, &idx, &invalid);            // @006c4868(s_terminal_expect_username_6c3eb6)
		}
		setLockButtonText(dlg,                                  // FUN_005d4f90 @006c4907
		    QObject::tr("Click the &key to prevent further changes.") // 0xc9dd18 @006c48b1
		        + QStringLiteral("\xF0\x9F\x94\x91 <font color=\"darkorange\">") // 0xc9dd48 🔑
		        + QStringLiteral("</font>"));                   // 0xc9d328 @006c48ef
	} else {                                                   // @006c4970
		setLockButtonText(dlg,                                  // FUN_005d4f90 @006c49e5
		    QObject::tr("Click the &lock to make changes.")     // 0xc9dd68 @006c498a
		        + QStringLiteral("\xF0\x9F\x94\x92 <font color=\"darkorange\">") // 0xc9dd90 🔒
		        + QStringLiteral("</font>"));                   // 0xc9d328 @006c49cf
	}
	setPageEnable(dlg, unlocked);                              // FUN_006c3c0e @006c491e(读 +0xc8)
	auto *box = *reinterpret_cast<QDialogButtonBox **>(static_cast<char *>(dlg) + 0x60);
	if (box != nullptr)
		if (QAbstractButton *ok = box->button(QDialogButtonBox::Ok))
			ok->setEnabled(unlocked);                           // asm:@006c4931 movzbl 0xc8(%rbp) → esi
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
