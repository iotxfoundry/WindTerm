// 出处:0x006c3eb6(1223B,expectUsernameFill 真身)。

#include "Widgets/Dialogs/ExpectUsernameFill.h"

// 0x006c3eb6(1223B)真身。逐句见头注。
void expectUsernameFill(void *dlg, void *index, void *rowBlock)
{
	Q_UNUSED(dlg);
	Q_UNUSED(index);
	Q_UNUSED(rowBlock);
	// 行块有效 → FUN_006c0994(dlg, -1)写回前置 @006c3ecb — cited;
	// param_2 无效 → enabled=0 @006c3ef6;
	// idx.data(0x100).toString() @006c3f37;FUN_006beff0 — cited @006c3f4a;
	// kind==1:s_PasswordEnabled_650fea / FUN_00651224("Public Key")/
	//   FUN_006510a4("Keyboard Interactive")@006c400a..44 — cited;
	//   +0x40 setText;密码位 0 → +0x48 clear() / filterline_setText
	//   @006c434d..51;setEnabled;FUN_0056672a 三态钮 @006c4086 — cited;
	//   expectDialog_saveRows 双表 @006c409c..c7(批 357 已落);
	// kind==2:FUN_00650b86/FUN_00650a84 缺省串(实读,转义原样)
	//   @006c410e..27 — cited;global_setting_get("terminal.expect.username"/
	//   "terminal.expect.password")@006c4181/4281 — cited;
	//   仍空 → "username:|login:" / "password:|password for \\S+:"
	//   @006c41f0/42ed — cited;filterline_setText(+0x78)+ FUN_0056501c
	//   @006c4230 — cited;
	// FUN_006c3c0e(dlg, enabled)收尾 @006c43f9 — cited。
}
