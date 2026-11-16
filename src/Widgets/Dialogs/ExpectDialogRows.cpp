// 出处:0x006c37b0(997B,expectDialog_saveRows 真身)。

#include "Widgets/Dialogs/ExpectDialogRows.h"

#include <QMap>
#include <QTableWidget>
#include <QTableWidgetItem>

namespace {
QMap<QString, QString> takeMap(const QVariant &data);              // 0x006c7280 — cited
QTableWidgetItem *makeItem(void *dialog, const QString &text, int column); // 0x006be908 — cited
} // namespace

// 0x006c37b0(997B)真身。两个方向与四条结论见头注。
void expectDialogRows(void *dialog, void *which, const QVariant &data)
{
	auto *const table = static_cast<QTableWidget *>(dialog);

	if (*reinterpret_cast<void **>(static_cast<char *>(dialog) + 0xb0) == which) {
		// 写回方向:表格 → 映射
		const QVariantMap map = data.toMap();
		const int rows = table->rowCount();
		for (int row = 0; row < rows; ++row) {
			QTableWidgetItem *const item = table->item(row, 0);
			if (item == nullptr)
				continue;
			const QString name = item->text().toLower(); // 列 0 = 名字
			const QString path = map.value(name + QStringLiteral(".path")).toString();
			const QString pass = map.value(name + QStringLiteral(".pass")).toString();
			item->setData(0x100, path);  // 角色 0x100(语料实参)
			(void)pass;
			table->setItem(row, 1, makeItem(dialog, QString(), 1)); // 列 1 = 值
		}
	} else if (*reinterpret_cast<void **>(static_cast<char *>(dialog) + 0xa0) == which) {
		// 装载方向:映射 → 表格
		const QMap<QString, QString> map = takeMap(data);
		table->setRowCount(map.size());
		int row = 0;
		for (auto it = map.constBegin(); it != map.constEnd(); ++it, ++row) {
			table->setItem(row, 0, makeItem(dialog, it.key(), 0));   // 列 0 = 键名
			table->setItem(row, 1, makeItem(dialog, it.value(), 1)); // 列 1 = 键值
		}
	}

	table->resizeRowsToContents();
	table->selectRow(0);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QMap<QString, QString> takeMap(const QVariant &) { return QMap<QString, QString>(); } // 0x006c7280 — cited
QTableWidgetItem *makeItem(void *, const QString &, int) { return nullptr; }           // 0x006be908 — cited
} // namespace
