// 出处:0x006ca94a(1330B,pasteDialogBuild 真身)。

#include "Widgets/Dialogs/PasteDialogBuild.h"

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

#include <QAbstractButton>
#include <QObject>
#include <QString>
#include <QTimer>

#include "App/ThemeIcons.h"
#include "Widgets/Dialogs/PasteDialogLegs.h"

// 0x006ca94a(1330B)真身(asm 实读 0x6cabbd..0x6cadb9)。
// 宿主入参:初始文案 = 宿主 +0x38 QString(ctor FUN_006caf18 param_2 拷入)。
void pasteDialogBuild(void *dlg)
{
	auto *base = static_cast<char *>(dlg);
	auto *btnRow = new QHBoxLayout;                            // @006ca980(0x20)
	auto *sendRow = new QHBoxLayout;                           // @006ca995(0x20)
	auto *col = new QVBoxLayout;                               // @006ca9aa(0x20)
	auto *label = new QLabel(reinterpret_cast<QWidget *>(dlg)); // @006ca9af → +0x68
	*reinterpret_cast<QLabel **>(base + 0x68) = label;
	auto *edit = new QPlainTextEdit(reinterpret_cast<QWidget *>(dlg)); // @006ca9cb → +0x70
	*reinterpret_cast<QPlainTextEdit **>(base + 0x70) = edit;
	auto *tabBox = new QCheckBox(QObject::tr("C&onvert tab to spaces:"), // 0xc9df3f @006ca9fc
	    reinterpret_cast<QWidget *>(dlg));
	*reinterpret_cast<QCheckBox **>(base + 0x48) = tabBox;     // → +0x48
	auto *crlfBox = new QCheckBox(QObject::tr("Co&nvert CRLF and LF to CR"), // 0xc9df57 @006caa57
	    reinterpret_cast<QWidget *>(dlg));
	*reinterpret_cast<QCheckBox **>(base + 0x40) = crlfBox;    // → +0x40
	auto *spin = new QSpinBox(reinterpret_cast<QWidget *>(dlg)); // @006caaa2
	*reinterpret_cast<QSpinBox **>(base + 0x50) = spin;        // → +0x50
	const QIcon icon = ThemeIcons::loadSvg(QStringLiteral("king::start"), QString()); // @006cab00
	auto *sendBtn = new QPushButton(icon, QObject::tr("&Send Line By Line"), // 0xc9df7e @006cab3e
	    reinterpret_cast<QWidget *>(dlg));
	*reinterpret_cast<QPushButton **>(base + 0x58) = sendBtn;  // → +0x58
	auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel); // 0x400400 @006cabbd
	*reinterpret_cast<QDialogButtonBox **>(base + 0x60) = box; // → +0x60
	label->setBuddy(edit);                                     // @006cabd6
	edit->setPlainText(*reinterpret_cast<const QString *>(base + 0x38)); // @006cabe3(宿主 +0x38)
	edit->setLineWrapMode(QPlainTextEdit::NoWrap /*0*/);       // @006cabee
	crlfBox->setChecked(true);                                 // asm:@006cabf7 esi=1(常量,非入参)
	spin->setValue(4);                                         // asm:@006cac05 esi=4(常量)
	spin->setRange(1, 16);                                     // asm:@006cac13 edx=0x10
	box->addButton(sendBtn, QDialogButtonBox::ActionRole /*0*/); // @006cac2c
	box->button(QDialogButtonBox::Ok)->setText(QObject::tr("&Paste"));   // 0xc9df91 @006cac5b
	box->button(QDialogButtonBox::Cancel)->setText(QObject::tr("&Cancel")); // 0x400000 件 @006cac8d,tr 0xc8a1b4 @006cacb3
	// 布局挂接 @006cace1..d6f:btnRow(0x48、0x50、stretch)/ sendRow(0x60)/
	//   col(0x68、0x70、btnRow、0x40、sendRow)。
	btnRow->addWidget(tabBox, 0, Qt::Alignment());             // @006cace1
	btnRow->addWidget(spin, 0, Qt::Alignment());               // @006caceb
	btnRow->addStretch();                                      // @006cacf5
	sendRow->addWidget(box, 0, Qt::Alignment());               // @006cad06
	col->addWidget(label, 0, Qt::Alignment());                 // @006cad18
	col->addWidget(edit, 0, Qt::Alignment());                  // @006cad22
	col->addLayout(btnRow);                                    // @006cad2c
	col->addWidget(crlfBox, 0, Qt::Alignment());               // @006cad34
	col->addLayout(sendRow);                                   // @006cad3c
	reinterpret_cast<QWidget *>(dlg)->setLayout(col);          // @006cad7a(asm:rsi=r12=col)
	// FUN_0075c132(0.45 /*0x3fd999999999999a*/, 0.8, app, this)@006cad9a — cited
	//   (尺寸收尾)。
	QTimer::singleShot(0, static_cast<QObject *>(dlg), [dlg]() { // @006cadb9(单Shot 0x18 闭包)
		pasteStatsInit(dlg);                                   // 槽 = FUN_006ca438 @006cada0
	});
}
