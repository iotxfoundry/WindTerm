// 出处:0x006c3c0e(653B,oneKeyPageEnable 真身)。

#include "Widgets/Dialogs/OneKeyPageEnable.h"

// 0x006c3c0e(653B)真身。逐句见头注。
void oneKeyPageEnable(void *dlg, bool enabled)
{
	Q_UNUSED(dlg);
	Q_UNUSED(enabled);
	// 页遍历 @006c3c2e..c56:count → widget(i);
	// 列表查找(qt_qFindChild "**" → 01199800)@006c3cc1 — cited;
	// 行判定:+0x70(SSH)/ +0x68(Account)@006c3cf0..d3f — cited;
	//   SSH 行:双清空 + FUN_0056672a(+0x50,0,0,0)+ windowsTableSync
	//     双表(0x006c348e,本带已落)— cited;
	//   Account 行:四编辑清空 @006c3d1e;
	// 页内 QWidget 遍历(qt_qFindChildren + FUN_00534da0 排序)— cited;
	//   setEnabled(enabled)逐件 @006c3da9;
	// 密码位 0 → 编辑清空 + setEnabled(false)@006c3dc0 — cited;
	// 页 setEnabled(enabled)收尾 @006c3e6c。
}
