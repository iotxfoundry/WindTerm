// 出处:0x006c45c4(429B,oneKeyRemoveSelected 真身)。

#include "Widgets/Dialogs/OneKeyDeleteRow.h"

#include <QMessageBox>

#include <QObject>

// 0x006c45c4(429B)真身。逐句见头注。
void oneKeyRemoveSelected(void *dlg)
{
	Q_UNUSED(dlg);
	// FUN_006bed62(85B)树取面 — cited;hasSelection — cited。
	const int ret = QMessageBox::warning(
	    nullptr,
	    QObject::tr("Remove onekeys"),                          // 0xc9dcaa @006c465b
	    QObject::tr("Do you want to remove the selected onekeys?"), // 0xc9dce8 @006c4645
	    QMessageBox::Yes | QMessageBox::No /*0x14000*/, QMessageBox::No);
	if (ret != QMessageBox::Yes /*0x4000*/)                    // @006c4681
		return;
	// blockSignals(true)@006c46a5 → FUN_006c0994(dlg,-1) — cited →
	// FUN_0055efe8(选中出表)— cited → FUN_006c168e(704B 刷新)— cited →
	// count==0 ? FUN_006c3c0e(dlg,0) : (无效索引块 + currentIndex() →
	// s_terminal_expect_username_6c3eb6 — cited)→ blockSignals(false) 恢复。
}
