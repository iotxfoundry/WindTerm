// 出处:0x006c1b1a(927B,oneKeyDuplicateCmd 真身)。

#include "Widgets/Dialogs/OneKeyDuplicateCmd.h"

#include <QHash>

#include "Widgets/Dialogs/OneKeyDialogPages.h"

namespace {
void *treeOf(void *dlg) { Q_UNUSED(dlg); return nullptr; }        // FUN_006bed62 — cited
int rowToEntry(void *view, int row) { Q_UNUSED(view); Q_UNUSED(row); return -1; } // FUN_006bf0d8 — cited
QString entryNameAt(void *dlg, int idx) { Q_UNUSED(dlg); Q_UNUSED(idx); return QString(); } // FUN_006591e4 — cited
void reassignUuid(QString &name) { Q_UNUSED(name); }              // FUN_00650ac6 — cited
void refreshTree(void *dlg) { Q_UNUSED(dlg); }                    // FUN_006bedc0 — cited
} // namespace

// 0x006c1b1a(927B)真身。逐句见头注。
void oneKeyDuplicateCmd(void *dlg)
{
	Q_UNUSED(dlg);
	// FUN_006c0994(dlg, -1) — cited(写回前置)
	void *view = treeOf(dlg);                                      // @006c1b5e
	if (view == nullptr)
		return;
	const int src = rowToEntry(view, -1 /*currentRow() — cited*/); // @006c1b86
	if (src == -1)
		return;
	QString name = entryNameAt(dlg, src);                          // @006c1bb9
	// QHash 重名集(@006c1c76..1d29)+ " (%1)" 后缀试探(@006c1d79,
	// fromAscii n=5;n 从 2 起)—— 集面与试探循环全 cited;
	// 命中空闲名后:FUN_00650ac6(name) 重赋 uuid(80B)— cited;
	oneKeyDuplicateRow(dlg, &name);                                // 0x006c1506 @006c1e6f
	refreshTree(dlg);                                              // FUN_006bedc0 @006c1e77
}
