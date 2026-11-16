// 出处:0x006cfd2c(157B)/ 0x006cfdd9(98B)/ 0x006cfe3b(85B)真身。

#include "Widgets/Bars/QuickCommands.h"

// 0x006cfd2c(157B)真身。
int quickCommandsCurrentIndex(void *bar)
{
	Q_UNUSED(bar);
	// item = +0x78 列表 item(currentRow)@006cfd3c;空 → -1(0xffffffff);
	// item->data(0x100).toString() → s_quick_uuid_6cfc46(214B,批 482 已落
	//   BarFaces::hasQuickUuid 同表)查配置下标 @006cfd66..7d — cited。
	return -1;
}

// 0x006cfdd9(98B)真身。
void quickCommandsSwap(void *bar, int rowA, int rowB)
{
	const int a = quickCommandsCurrentIndex(bar);              // @006cfdfc
	const int b = quickCommandsCurrentIndex(bar);              // @006cfe08(实参各自)
	if (a == -1 || b == -1)                                    // @006cfe12 双 -1 门
		return;
	// json_valueAt(表 +0x38, a) / json_valueAt(…, b) → FUN_00aee960(交换)
	// @006cfe28 — cited。
}

// 0x006cfe3b(85B)真身。
void quickCommandsRemove(void *bar, int row)
{
	const int idx = quickCommandsCurrentIndex(bar);            // @006cfe4e
	if (idx == -1)
		return;
	// json_value_init_by_type(空, 0)+ json_value_remove_take(表 +0x38, idx)
	// @006cfe7a — cited。
}
