// 出处:0x006c441a(372B)/ 0x006c458e(53B)真身。

#include "Widgets/Dialogs/OneKeyMoveLeg.h"

#include "Widgets/Dialogs/OneKeySessionTree.h"

// 0x006c458e(53B)真身。
void oneKeyDeferredInit(void *dlg)
{
	oneKeyInitialFill(dlg);                                    // 0x006c441a @006c45a4
	oneKeyLoadSessionTree(dlg);                                // 0x006c2dc6 @006c45b2(顺序固定)
}

// 0x006c441a(372B)真身。逐句见头注。
void oneKeyInitialFill(void *dlg)
{
	Q_UNUSED(dlg);
	// FUN_00652c4a(单例)@006c441e — cited;
	// +0xd0 缓存换表 @006c4430..4460(FUN_006593d6 / FUN_00659460 — cited);
	// 条目遍历 @006c4470..44cc:FUN_006be720 造项 — cited;
	//   kind==1 → +0x70 insertItem(count)@006c4494;
	//   kind==2 → +0x68 insertItem(count)@006c44a4;
	//   其他 kind → 跳过(@006c44cc LAB 门);
	// 收尾双列表 @006c4500..4560:count==0 → FUN_006c3c0e(dlg, 0);
	//   非空 → FUN_006c3c0e(dlg, 1)+ setFocus + setCurrentItem(0x13)— cited。
}
