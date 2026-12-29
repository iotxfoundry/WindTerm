// PasteDialogFace.cpp — PasteDialog(批 433)
#include "Widgets/Dialogs/PasteDialogFace.h"

#include "Widgets/Dialogs/PasteDialogBuild.h"

// FUN_006caf18(221B,0021:58520)ctor 真身
PasteDialogFace::PasteDialogFace(QWidget *parent)
	: QDialog(parent, Qt::WindowFlags(0)) // @006caf18
{
	setWindowTitle(QStringLiteral("Paste")); // tr(0xc9df92)
	setAttribute(Qt::WA_DeleteOnClose /*0x37*/, true);
	pasteDialogBuild(this); // 语料 ctor 尾段:s_king__start_6ca94a(param_1)
	wire();                 // @FUN_006ca710(570B)
}

// FUN_006ca710(570B)接线真身(结构段)
void PasteDialogFace::wire()
{
	// +0x50 / +0x60 / +0x70 三路 connect;闭包 FUN_006ca260 / FUN_006ca2de /
	//   FUN_006cb230 / FUN_006b2420 — cited
}

// ───────── 收口(2026-11-16):析构 + sizeof ─────────
// dtor 0x00905b1c(86B)真身:唯一字段 **+0x38 QString** → QDialog 析构。
// deleting 0x00905a08(92B)真身:operator_delete(_, **0x80**)。
// metaObject 0x009059a8 / metacast 0x009059c0 / metacall 0x00905a02(5B,纯转发)。
