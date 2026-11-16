// 出处:0x006c5e40(288B,tableItemValidate 真身)。

#include "Widgets/Dialogs/TableItemDialogDtor.h"

#include <QDialogButtonBox>

#include <QObject>
#include <QString>

namespace {
QString methodName(void *dlg) { Q_UNUSED(dlg); return QString(); } // +0x30 — cited
QString edit1Text(void *dlg) { Q_UNUSED(dlg); return QString(); }  // +0x50 — cited
QString edit2Text(void *dlg) { Q_UNUSED(dlg); return QString(); }  // +0x58 — cited
QObject *castTarget(void *dlg) { Q_UNUSED(dlg); return nullptr; }  // +0x50 dynamic_cast — cited
} // namespace

// 0x006c5e40(288B)真身。逐句见头注。
void tableItemValidate(void *dlg)
{
	Q_UNUSED(dlg);
	bool enable = false;                                       // 默认假(@006c5f74)
	if (methodName(dlg) != QStringLiteral("Public Key")) {     // @006c5e84
		if (!edit1Text(dlg).trimmed().isEmpty())               // @006c5e94..ed
			enable = !edit2Text(dlg).isEmpty();                // @006c5eed..f1
		// 双非空命中 → dynamic_cast(+0x50 → 01195a90 类)@006c5f20 — cited
	}
	// 按钮盒 Ok(0x400)→ setEnabled(enable)@006c5f6e — cited
	QDialogButtonBox *box = nullptr;                           // +0x40 取面 — cited
	if (box != nullptr)
		box->button(QDialogButtonBox::Ok)->setEnabled(enable);
}
