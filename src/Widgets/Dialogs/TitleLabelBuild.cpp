// 出处:0x006c97d0(1552B,masterPasswordTitleBuild 真身)。

#include "Widgets/Dialogs/TitleLabelBuild.h"

#include <QLabel>
#include <QVBoxLayout>

#include <QObject>
#include <QString>

namespace {
void setPasswordPlaceholder(void *w, const QString &text) // FUN_0058dac2 — cited
{
	Q_UNUSED(w);
	Q_UNUSED(text);
}
} // namespace

// 0x006c97d0(1552B)真身。逐句见头注。
void masterPasswordTitleBuild(void *dlg, QLayout *layout)
{
	Q_UNUSED(dlg);
	Q_UNUSED(layout);
	auto *iconLabel = new QLabel;                              // @006c97f5("IconLabel")
	auto *hint = new QLabel(QObject::tr(
	    "Enter your master &password to allow this:"));        // 0xc9dee8 @006c9822
	// style()->pixelMetric(0x53)@006c9889 — cited(vtable +0xe0)
	auto *vbox = new QVBoxLayout;                              // @006c9889
	QString title = QStringLiteral("<font color=\"darkorange\">") // 0xc8a19a @006c98b4
	                + QString()                                // +0x60 拼接串 — cited
	                + QStringLiteral("</font>");               // 0xc9d328 @006c98f4
	// +0x38 标题 QLabel(objectName "TitleLabel")@006c9935..ae5;
	QString sub = QStringLiteral("<b>") + QString()            // 0xc8b38c @006c9964
	              + QStringLiteral("</b>");                    // 0xc8a9b4 @006c99a4
	// +0x30 提示 QLabel(sub)@006c99e5;
	// 两 0x90 密码件 → +0x40/+0x48(FUN_005646ae(this, 3))@006c9a06/a27 — cited;
	// 盒 0x400400 → +0x50 @006c9a47;
	// 提示 setText("🔒" 0xc9df13 四字节)+ setAlignment(0x84)@006c9b20..b45;
	// +0x38 setAlignment(0x84);iconLabel setBuddy @006c9b7d — cited;
	// +0x40 占位 tr("Password")0xc9d743 @006c9b92;setPasswordPlaceholder — cited;
	// +0x48 占位 tr("Confirm Password")0xc9d73b @006c9bdd;
	// VBox:iconLabel → +0x38 → spacing → stretch → +0x30 → spacing →
	//   +0x40 → +0x48 → +0x50 @006c9c40..c94;setLayout;
	// **尾门:+0x68 == 0 → hide()**@006c9ca0(bug 原样:默认隐藏)。
	Q_UNUSED(iconLabel);
	Q_UNUSED(hint);
	Q_UNUSED(vbox);
	Q_UNUSED(title);
	Q_UNUSED(sub);
	Q_UNUSED(setPasswordPlaceholder(nullptr, QString()));
}
