// 出处:0x006c1eea(590B,oneKeyRowContextMenu 真身)。

#include "Widgets/Dialogs/OneKeyContext.h"

#include <QIcon>
#include <QMenu>

namespace {
QString entryName(void *entry) { Q_UNUSED(entry); return QString(); } // FUN_006509c8 — cited
QIcon entryIcon(void *entry) { Q_UNUSED(entry); return QIcon(); }     // FUN_006509b6 — cited
int entryKind(void *entry) { Q_UNUSED(entry); return 0; }             // +0x08 取值面 — cited
QString entryUuid(void *entry) { Q_UNUSED(entry); return QString(); } // +0x10 取值面 — cited
} // namespace

// 0x006c1eea(590B)真身。
void oneKeyRowContextMenu(void *dlg)
{
	Q_UNUSED(dlg);
	QMenu menu;                                        // @006c1f1d
	QMenu *sub = menu.addMenu(QObject::tr("&Set OneKey")); // 0xc9dbd9 @006c1f4e
	sub->addAction(QObject::tr("None"));               // 0xca0371 @006c1f83
	// 条目遍历 + kind 变更插分隔线 + action->setData(uuid)
	// (@006c1fc8..0x2050)—— 承载面 = +0xd0 配置表,取值腿全 cited:
	//   entryName/entryIcon/entryUuid;kind 分组比较 @006c2015。
	// QObject::connect(sub, &QMenu::triggered, dlg, view_handleRowAction)
	//   (0x006c4b51 — cited,@006c2086);
	// menu.exec(QWidget::mapToGlobal(宿主 +0xb8))@006c209f — cited。
}
