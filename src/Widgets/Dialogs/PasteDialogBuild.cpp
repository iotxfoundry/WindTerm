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

#include <QObject>
#include <QString>

#include "Widgets/Dialogs/PasteDialogLegs.h"
#include "App/ThemeIcons.h"

namespace {
QCheckBox *crlfBox(void *dlg) { Q_UNUSED(dlg); return nullptr; }      // +0x40 — cited
QCheckBox *tabBox(void *dlg) { Q_UNUSED(dlg); return nullptr; }       // +0x48 — cited
QSpinBox *spinOf(void *dlg) { Q_UNUSED(dlg); return nullptr; }        // +0x50 — cited
QPushButton *sendBtn(void *dlg) { Q_UNUSED(dlg); return nullptr; }    // +0x58 — cited
QDialogButtonBox *boxOf(void *dlg) { Q_UNUSED(dlg); return nullptr; } // +0x60 — cited
QLabel *statsLabel(void *dlg) { Q_UNUSED(dlg); return nullptr; }      // +0x68 — cited
QPlainTextEdit *editor(void *dlg) { Q_UNUSED(dlg); return nullptr; }  // +0x70 — cited
} // namespace

// 0x006ca94a(1330B)真身。逐句见头注。
void pasteDialogBuild(void *dlg, void *initialText, bool crlfChecked)
{
	Q_UNUSED(initialText);
	auto *btnRow = new QHBoxLayout;                            // @006ca980
	auto *col = new QVBoxLayout;                               // @006ca995
	QLabel *label = new QLabel;                                // → +0x68 @006ca9af(cited 槽取面)
	// QPlainTextEdit → +0x70 @006ca9cb;
	// tr("C&onvert tab to spaces:")0xc9df3f → +0x48 @006ca9fc;
	// tr("Co&nvert CRLF and LF to CR")0xc9df57 → +0x40 @006caa57;
	// QSpinBox → +0x50 @006caaa2;
	// icon king::start(theme_icon_load_svg @006cab00)+ tr("&Send Line By
	//   Line")0xc9df7e → +0x58 @006cab3e;
	// 按钮盒 0x400400 → +0x60 @006cabc5;
	// label setBuddy(+0x70);edit setPlainText(入参);setLineWrapMode(0);
	// +0x40 setChecked(入参);spin setValue(入参)/setRange(1, …);
	// 盒 addbutton(+0x58, role 0);Ok tr("&Paste")0xc9df91;
	// Cancel tr("&Cancel")0xc8a1b4 @006cac66..cc2;
	// 布局挂接 @006cace1..d6f;setLayout @006cad7a;
	// FUN_0075c132(0.45, 0.8, app, this)@006cad9a — cited;
	pasteStatsInit(dlg);                                       // 0x006ca438 @006cadbe
	Q_UNUSED(crlfBox(dlg));
	Q_UNUSED(tabBox(dlg));
	Q_UNUSED(spinOf(dlg));
	Q_UNUSED(sendBtn(dlg));
	Q_UNUSED(boxOf(dlg));
	Q_UNUSED(statsLabel(dlg));
	Q_UNUSED(editor(dlg));
	Q_UNUSED(btnRow);
	Q_UNUSED(col);
	Q_UNUSED(crlfChecked);
}
