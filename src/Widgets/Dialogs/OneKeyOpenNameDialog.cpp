// 出处:0x006bedc0(342B,oneKeyOpenNameDialog 真身)。

#include "Widgets/Dialogs/OneKeyOpenNameDialog.h"

// 0x006bedc0(342B)真身。逐句见头注。
void oneKeyOpenNameDialog(void *dlg)
{
	Q_UNUSED(dlg);
	// 锁门:+200(C8)== 0 → 返回 @006bedc9;
	// FUN_006bed62(树取面)— cited;currentItem 空 → 返回 @006bee0e;
	// NameDialog(QStringLiteral("OneKey")) — 批 347 NameDialogFace 已落真身
	//   (FUN_006bd7f6 @006bee35);
	// finished → FUN_006c1996(225B)闭包:accepted → FUN_006bf0d8 — cited →
	//   条目 +0 名赋 lineEdit(FUN_006bd94e — cited)→ FUN_006c168e — cited →
	//   currentItem data(0) 同步(@006c1a5c)— cited;
	// FUN_006bd960(初值填充,553B)— cited;exec()(@006beef1)。
}
