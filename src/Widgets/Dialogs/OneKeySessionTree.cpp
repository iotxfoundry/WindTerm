// 出处:0x006c2dc6(1547B,oneKeyLoadSessionTree 真身)。

#include "Widgets/Dialogs/OneKeySessionTree.h"

#include <QIcon>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QStringList>

#include "Widgets/Dialogs/OneKeyDialogPages.h"
#include "Widgets/Views/OneKeyStandardItem.h"

namespace {
// 单例会话表访问(承载面)—— 数组取值/键取串全在 json_* 族(cited):
int sessionCount() { return 0; }                                  // FUN_00af35c0/00af35xx — cited
QString sessionKey(int i, const char *key) { Q_UNUSED(i); Q_UNUSED(key); return QString(); } // json_get_string_default — cited
QString sessionGroup(int i) { Q_UNUSED(i); return QString(); }    // s_session_group_805a3e — cited
QString sessionLabel(int i) { Q_UNUSED(i); return QString(); }    // s_session_label_8062b6 — cited
void *findOneKey(const QString &uuid) { Q_UNUSED(uuid); return nullptr; } // FUN_00652c5a — cited
QString oneKeyDisplayName(void *entry) { Q_UNUSED(entry); return QString(); } // FUN_006509c8 — cited
QIcon oneKeyIcon(void *entry) { Q_UNUSED(entry); return QIcon(); }            // FUN_006509b6 — cited
QIcon makeStandardItem(const QString &iconName, const QIcon &fallback)
{
	Q_UNUSED(iconName);
	return fallback; // theme_icon_load_svg / FUN_0075727c — cited
}
QStandardItem *treeItem(const QIcon &icon, const QString &text,
                        const QString &uuid, bool selectable) // 0x006bdebc(本仓已落真身)
{
	return ::oneKeyMakeItem(icon, text, uuid, selectable);
}
} // namespace

// 0x006c2dc6(1547B)真身。逐句见头注。
void oneKeyLoadSessionTree(void *dlg)
{
	QStandardItemModel *model = new QStandardItemModel(static_cast<QObject *>(dlg)); // @006c2e13
	const QIcon defaultIcon; // FUN_0075727c(单例, +0xb8)— cited 预取
	const int n = sessionCount();
	for (int i = 0; i < n; ++i) {
		const QString uuid = sessionKey(i, "session.uuid");     // @006c2ee7
		const QString icon = sessionKey(i, "session.icon");     // @006c2f2a
		const QString group = sessionGroup(i);                  // s_session_group_805a3e @006c2f77
		QString label = sessionLabel(i);                        // s_session_label_8062b6 @006c2f99
		if (uuid.isEmpty() || label.isEmpty())                  // @006c2fd0 双门,命中跳过
			continue;
		const QString oneKeyUuid = sessionKey(i, "session.oneKey"); // @006c2fe8
		void *entry = findOneKey(oneKeyUuid);                   // FUN_00652c5a @006c302d
		const QIcon sessionIco = makeStandardItem(icon, defaultIcon); // @006c303c
		QIcon entryIco;
		QString entryName = QObject::tr("None");                // 0xca0371 默认 @006c30b7
		if (entry != nullptr) {
			entryIco = oneKeyIcon(entry);                       // FUN_006509b6 @006c30cf
			entryName = oneKeyDisplayName(entry);               // FUN_006509c8 @006c30d7
		}
		if (!group.isEmpty())                                   // @006c30d5 组前缀 "%1 / "
			label.prepend(group + QStringLiteral(" / "));
		QStandardItem *left = treeItem(sessionIco, label, uuid, false);       // FUN_006bdebc @006c3127
		QStandardItem *right = treeItem(entryIco, entryName, oneKeyUuid, true); // @006c3132
		model->appendRow({left, right});                        // @006c318e
	}
	model->setHorizontalHeaderLabels({QObject::tr("Session"),   // 0xcba2c0 @006c31f6
	                                  QObject::tr("OneKey")});  // 0xc9dbde @006c322c
	// 模型挂树 FUN_0058c856(+0xb8, model, 1) / sortByColumn(0,0) /
	// setColumnWidth(0) / FUN_0058bb9a(0) — cited(折叠实参未回 asm)
	oneKeyRebuildModels(dlg);                                   // 0x006c12d0 @006c326e 收尾必调
}
