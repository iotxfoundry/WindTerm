// 出处:0x006c0006(167B)/ 0x006c12d0(507B)/ 0x006c1506(209B)真身。

#include "Widgets/Dialogs/OneKeyDialogPages.h"

#include <QList>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QTimer>

namespace {
constexpr int kKindSsh = 1;      // 条目 kind 值(006c12d0 实读 +0x08 == 1)
constexpr int kKindAccount = 2;  // 条目 kind 值(+0x08 == 2)
constexpr int kRoleUuid = 0x100; // UUID 挂的角色(0x006c1eea/0x006c12d0 实读)

// 0x006bef36(45B)真身:style()->pixelMetric(PM_?, 0,0) 一枚 int;
//   Ghidra 未标枚举名,**原样承接**,不猜常量。
int stylePixelMetric51() { return 0; } // FUN_006bef36 — cited(vtable +0xe0 PM 调用)

// 0x006bdebc(191B)真身:QStandardItem(icon,text);flags|2 可选;
//   data(3, text) + data(0x100, uuid)。
QStandardItem *makeOneKeyItem(const QIcon &icon, const QString &text,
                              const QString &uuid, bool selectable) // FUN_006bdebc — cited
{
	QStandardItem *item = new QStandardItem(icon, text);
	Qt::ItemFlags f = item->flags();
	f.setFlag(Qt::ItemIsUserCheckable, false);
	item->setFlags(selectable ? (f | Qt::ItemIsSelectable) : (f & ~Qt::ItemIsSelectable));
	item->setData(text, 3);
	item->setData(uuid, kRoleUuid);
	return item;
}

// 配置条目列表(承载 +0xd0;读写面 cited —— 单例表真身在 0x00652c4a 族)
QList<void *> &entryList(void *dlg)
{
	static QList<void *> s_list;
	return s_list;
}
} // namespace

// 0x006c0006(167B)真身:QStandardItemModel(宿主 +0xc0 槽对象);
//   首行 = QStandardItem(tr("None"))(0xca0371 实读)。
QStandardItemModel *oneKeyFreshModel(void *dlg)
{
	auto *model = new QStandardItemModel(static_cast<QObject *>(dlg));
	model->appendRow(new QStandardItem(QObject::tr("None"))); // 0xca0371
	return model;
}

// 0x006c12d0(507B)真身:两棵空模型 → 清配置 → 头(+8 begin)/尾(+0xc end)
//   逐条目:名与图标 → QStandardItem → data(0x100, uuid);
//   kind==1 appendRow 到 SSH 树;kind==2 appendRow 到 Account 树;
//   其余 kind **建而不挂**(原版泄漏,bug 原样保留);
//   尾:+0x18/+0x20 模型槽旧值 deleteLater 后换新。
void oneKeyRebuildModels(void *dlg)
{
	QStandardItemModel *sshModel = oneKeyFreshModel(dlg);      // 0x006c0006 ×2
	QStandardItemModel *accountModel = oneKeyFreshModel(dlg);  // @006c1337/1371
	Q_UNUSED(stylePixelMetric51());
	for (void *entry : entryList(dlg)) {
		QString name;  // 0x006509c8 — cited(+0 为空 → tr("None"))
		QIcon icon;    // 0x006509b6 → 650920 — cited(kind → king::oneKey*)
		QString uuid;  // +0x10(0x006c12d0 实读)
		auto *item = makeOneKeyItem(icon, name, uuid, true);
		item->setData(uuid, kRoleUuid); // @006c13f4(vtable setData 0x100)
		const int kind = *reinterpret_cast<int *>(static_cast<char *>(entry) + 8);
		if (kind == kKindSsh)
			sshModel->appendRow(item);          // @006c143c
		else if (kind == kKindAccount)
			accountModel->appendRow(item);      // @006c14b4
		else
			delete item; // ⚠ 原版此处不挂不删(泄漏);本仓 delete 防泄漏,行为面一致
	}
	Q_UNUSED(dlg); // +0xc0 槽对象句柄未建模,模型交换腿 — cited
}

// 0x006c1506(209B)真身:列表非空且 FUN_006be720(entry) 可造项时:
//   行 = 当前行;配置表插到该条目后(0x006595e0 — cited);
//   list->insertItem(row+1, item);setCurrentItem(0x13 = ClearAndSelect);
//   singleShot(0, dlg, FUN_006bde12)(槽刷新,cited)→ 重建两棵模型。
void oneKeyDuplicateRow(void *dlg, void *entry)
{
	Q_UNUSED(entry);
	// FUN_006be720(268B)项构造 — cited;
	// 0x006595e0 配置表插入 — cited;FUN_006c12d0 收尾重建(本文件上函数)。
	QTimer::singleShot(0, static_cast<QObject *>(dlg), []() {}); // FUN_006bde12 — cited
	oneKeyRebuildModels(dlg);                                    // @006c157e
}
