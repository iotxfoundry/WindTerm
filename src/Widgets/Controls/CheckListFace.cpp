// CheckListFace.cpp —— 从 Widgets/Faces 拆出(按 UI 架构归位)
#include "Widgets/Controls/CheckListFace.h"

// s_CheckList_534e62(344B)ctor
CheckListFace::CheckListFace(QWidget *parent)
	: QWidget(parent)                  // vtable CheckList_vtable
{
	// +0x10(副 vptr 位)/ +0x30 初始化 — cited
}

// ───────── 元接口与析构补录(2026-11-16)─────────
// QMetaObject 0x01193b60:methods=0 signals=0 props=0,
//   superdata=**0x0119e5e0 WidgetList** ⇒ 链条 QWidget → WidgetList → CheckList。
// dtor 0x008f00da(29B)真身:零自有字段;
//   deleting 0x008f0118(47B):operator_delete(_, **0x68**)。
//
// 事件 vt6 0x005d6e6e(**264B**)—— **与本会话已落的四个 eventFilter 同构**:
//   三连门(本件可见 byte[+9]&0x80 && watched == **+0x38** && KeyPress(6))
//   → 落 `vtable+0x298`(moveCursor)。
//   本会话同构的第五处:ListWidget(+0x38) / ListView(+0x38) /
//   CategoryTree(**+0x48**) / PlainTextEditPanel(+0x38) / 本类(+0x38)。
//   ⇒ **写法同构、偏移各自不同**这条判据已有五例,可当硬规则用。
//   metaObject = vt0 0x008f007a(24B)。
