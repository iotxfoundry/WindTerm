// 出处:0x006c0994(593B,expectFormSave 真身)。

#include "Widgets/Dialogs/ExpectFormSave.h"

// 0x006c0994(593B)真身。逐句见头注。
void expectFormSave(void *dlg, int row)
{
	Q_UNUSED(dlg);
	Q_UNUSED(row);
	// FUN_006bf0d8(view, row==-1 ? currentRow : row)— cited @006c09d1;
	// idx==-1 门 @006c09e0;entry = +0xd0[idx] @006c09f5;
	// kind==1:双 text() @006c0aea → s_session_user_6516ea — cited;
	//   密码位 = +0x50 byte&1 @006c0b12;
	//   collectRows(+0xb0)/(+0xa0)→ toMap → FUN_006513ee(双路)
	//     @006c0b22..b64 — cited(ExpectDialogFace::collectRows 批 357 已落);
	//   s_PasswordEnabled_65157a(entry, 位)@006c0b93 — cited;
	//   FUN_00651a4a / FUN_00651876 双 map 清 @006c0ba3..ad — cited;
	// kind==2:双 text() @006c0a34 → s_text_matchWholeWord_56540a ×2
	//   (+0x78/+0x88 载荷)— cited;entry +0 名写 @006c0a64;
	//   +0x20/+0x18 QString::operator= 双写 @006c0a73 — cited。
}
