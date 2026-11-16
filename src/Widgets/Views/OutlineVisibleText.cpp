// 出处:0x00746ec6(910B,outline_collectVisibleText 真身)。

#include "Widgets/Views/OutlineVisibleText.h"

#include <QAbstractItemModel>
#include <QClipboard>
#include <QGuiApplication>
#include <QItemSelectionModel>
#include <QModelIndex>
#include <QTreeView>

namespace {
QString sliceText(void *buffer, quint32 from, quint32 to); // 0x005b9110 — cited
void toClipboard(const QString &text);                      // 0x0075c278 — cited
constexpr int kRolePackedRange = 0x107;
} // namespace

// 出处:0x00746ec6(910B)真身:Role 0x107 高 32 位 = 该行起点。
QString collectOutlineVisibleText(QTreeView *view)
{
	QString out;
	QItemSelectionModel *const sel = view->selectionModel();
	if (sel == nullptr)
		return out;

	void *const buffer = *reinterpret_cast<void **>(reinterpret_cast<char *>(view) + 0x50);

	const QModelIndexList rows = sel->selectedRows();
	for (const QModelIndex &row : rows) {
		// 本行起点 = 高 32 位
		const quint64 packed = row.data(kRolePackedRange).toULongLong();
		// 下一行起点
		QModelIndex below = view->indexBelow(row);
		const quint64 packedBelow = below.isValid()
		                                ? below.data(kRolePackedRange).toULongLong()
		                                : 0ULL;

		QString slice = sliceText(buffer, static_cast<quint32>(packed >> 32),
		                          static_cast<quint32>(packedBelow >> 32));
		if (!slice.endsWith(QLatin1Char('\n')))
			slice.append(QLatin1Char('\n')); // ④ 每行补换行
		out.append(slice);
	}

	if (!out.isEmpty())
		toClipboard(out); // ⑥ 直接写剪贴板
	return out;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QString sliceText(void *, quint32, quint32) { return QString(); } // 0x005b9110 — cited
void toClipboard(const QString &text)
{
	if (QGuiApplication::clipboard() != nullptr)
		QGuiApplication::clipboard()->setText(text); // 0x0075c278 — cited
}
} // namespace
