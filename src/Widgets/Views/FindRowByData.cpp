// 出处:0x0055487c(933B,view_findRowByData 真身)。

#include "Widgets/Views/FindRowByData.h"

#include <QAbstractItemModel>
#include <QModelIndex>
#include <QModelIndexList>

namespace {
QModelIndexList selectedIndexesOf(void *view);                  // vtable +0x2c8 — cited
void *handleFileEntry(const QVariant &value);                    // 0x008c52fa — cited
void applyFileEntry(void *obj, const QVariant &value);           // 0x0091abec — cited
void applyText(void *obj);                                       // 0x5e2382 族 — cited
void applyLineNumber(void *singletonHost, void *obj, int line);  // 0x00695796 — cited
} // namespace

// 出处:0x0055487c(933B)真身。角色 0x102 与三个 kind 见头注。
void forEachSelectedRowData(void *view, RowPickKind kind, void *src)
{
	Q_UNUSED(src);
	const QModelIndexList indexes = selectedIndexesOf(view);
	for (const QModelIndex &index : indexes) {
		// 角色 0x102 = UserRole+2(本仓"行数据")
		const QVariant value = index.data(0x100 | 0x02);
		if (!value.isValid())
			continue;

		switch (kind) {
		case RowPickKind::FileEntry: {
			void *const obj = handleFileEntry(value);
			if (obj != nullptr)
				applyFileEntry(obj, value);
			break;
		}
		case RowPickKind::Text:
			// 语料:dynamic_cast 成编辑器类后取文本
			applyText(nullptr);
			break;
		case RowPickKind::LineNumber:
			// 语料:dynamic_cast 后转 int,再交单例
			applyLineNumber(nullptr, nullptr, value.toInt());
			break;
		}
	}
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QModelIndexList selectedIndexesOf(void *) { return QModelIndexList(); } // cited
void *handleFileEntry(const QVariant &) { return nullptr; }              // 0x008c52fa — cited
void applyFileEntry(void *, const QVariant &) { }                        // 0x0091abec — cited
void applyText(void *) { }                                               // cited
void applyLineNumber(void *, void *, int) { }                            // 0x00695796 — cited
} // namespace
