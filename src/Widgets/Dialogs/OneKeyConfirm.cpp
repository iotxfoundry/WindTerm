// 出处:0x006c0c3e(1512B,oneKeyConfirm 真身)。

#include "Widgets/Dialogs/OneKeyConfirm.h"

// 0x006c0c3e(1512B)真身。逐句见头注。
void oneKeyConfirm(void *dlg)
{
	Q_UNUSED(dlg);
	// FUN_006c0994(dlg, -1)@006c0c66 — cited;
	// FUN_00656802(单例, +0xd0)@006c0c6c — cited;
	// model = FUN_0058c75c(+0xb8)@006c0c75 — cited;空 → accept;
	// 行扫描 @006c0d76:双 item(i,0/1)→ data(0x100).toString();
	//   utf8→std::string 内联块 @006c0dff..0x0e5b(Ghidra SSO 展开);
	//   空载荷双门 @006c0ebb..0x0ed9(任一列空 → 跳过写);
	//   FUN_00810c4e(单例, uuid, "session.oneKey", 载荷, 0)@006c0f26
	//     — cited(键名 fromAscii n=14);命中置 local_9d;
	// local_9d → FUN_00806958(单例)@006c0f1a 邻域 — cited;
	// topLevelWidgets × findChildren("OneKeyComboBox")@006c0fc2
	//   → s_session_oneKey_652d46(866B)— cited @006c1057;
	// FUN_0069eab0 — cited;QDialog::accept() @006c11b0。
}
