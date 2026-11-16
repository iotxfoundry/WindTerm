// 出处:0x006c6880(1728B,sshAuthTabBuild 真身)。

#include "Widgets/Dialogs/SshAuthTabBuild.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QVBoxLayout>

#include <QObject>
#include <QString>

namespace {
QString methodName(void *dlg) { Q_UNUSED(dlg); return QString(); } // +0x30 取面 — cited

enum Method { MPassword, MKeyboardInteractive, MPublicKey, MOther };
Method methodOf(const QString &name) // 串比较序:@006c6901 → 006c6d80 → 006c6f28
{
	if (name == QStringLiteral("Password"))
		return MPassword;
	if (name == QStringLiteral("Keyboard Interactive"))
		return MKeyboardInteractive;
	if (name == QStringLiteral("Public Key"))
		return MPublicKey;
	return MOther;
}
void *makeFirstWidget(void *dlg, Method m) // 第二分支 @006c6a43..006c6d4d
{
	Q_UNUSED(dlg);
	Q_UNUSED(m);
	return nullptr; // FUN_005657f6 / FUN_005628c0 / searchEdit_init — cited
}
} // namespace

// 0x006c6880(1728B)真身。逐句见头注。
void sshAuthTabBuild(void *dlg, QLayout *layout)
{
	auto *vbox = new QVBoxLayout;                            // @006c68a4
	auto *form = new QFormLayout;                            // @006c68bd
	QString l1, l2, hint;                                    // 三标签(local_a8/a0/98)
	switch (methodOf(methodName(dlg))) {                     // +0x30 取面 — cited
	case MPassword:
		l1 = QObject::tr("&Expect:");                        // 0xc9daf4
		l2 = QObject::tr("&Send:");                          // 0xc9dafd
		hint = QObject::tr("Enter a string to wait for and a text to be sent."); // 0xc9db20
		break;
	case MKeyboardInteractive:
		l1 = QObject::tr("&Challenge:");                     // 0xc9db04
		l2 = QObject::tr("&Response:");                      // 0xc9db10
		hint = QObject::tr("Enter a challenge and response."); // 0xc9db58
		break;
	case MPublicKey:
		l1 = QObject::tr("&Identity file:");                 // 0xc8adb4
		l2 = QObject::tr("&Passphrase:");                    // 0xc8adc4
		hint = QObject::tr("Select an identity file for the %1 system.") // 0xc9db78
		           .arg(QStringLiteral("<font color=\"darkorange\">") // 0xc8a19a
		                + methodName(dlg)                     // +0x38 说明 @006c6e75
		                + QStringLiteral("</font>"));         // 0xc9d328
		break;
	case MOther:
		break;                                               // 三标签保持空
	}
	void *first = makeFirstWidget(dlg, methodOf(methodName(dlg))); // → +0x50
	// 次件恒 = FUN_005646ae(0x90)→ +0x58;按钮盒 0x400400 → +0x40 — cited
	form->setLabelAlignment(Qt::AlignRight /*2*/);           // @006c6aec
	form->addRow(l1, static_cast<QWidget *>(nullptr));       // 行件 = +0x50 — cited
	form->addRow(l2, static_cast<QWidget *>(nullptr));       // 行件 = +0x58 — cited
	auto *hintLabel = new QLabel(hint);                      // → +0x48 @006c6a77
	vbox->addWidget(hintLabel);
	vbox->addLayout(form);
	vbox->addWidget(static_cast<QDialogButtonBox *>(nullptr)); // +0x40 盒 — cited
	layout->addWidget(static_cast<QWidget *>(dlg));          // setLayout — cited
	// setTabOrder(+0x50 → +0x58 → +0x40)@006c6b70 — cited;
	// singleShot(0, FUN_006c5f8b)@006c6b8c;setFocus(+0x50,3)+校验 0x006c5e40;
	// FUN_0075c132(0.4, 0, app, this)@006c6bb4 — cited。
}
