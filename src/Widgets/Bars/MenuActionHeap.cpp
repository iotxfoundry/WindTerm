// 出处:0x00858005(822B,menu_findActionByText 真身:堆插入,键 = text())。

#include "Widgets/Bars/MenuActionHeap.h"

#include <QAction>

namespace {
// 语料:两处比较都是现算 text(),CaseSensitive
inline int textCompare(const QAction *a, const QAction *b)
{
	return QString::compare(a->text(), b->text(), Qt::CaseSensitive);
}
} // namespace

// 0x00858005(822B)真身:下沉 + 上浮。
void menuActionHeapInsert(QAction **listData, qint64 fromIndex, qint64 count, QAction *action)
{
	const qint64 hole = count - 1; // 语料:位置从"堆大小−1"

	// ① 下沉:把较小的子上移,直到叶
	qint64 pos = fromIndex;
	qint64 child = pos * 2 + 1;
	while (child < hole) {
		// 两子里取较小者
		if (textCompare(listData[child], listData[child + 1]) > 0)
			++child;
		listData[pos] = listData[child];
		pos = child;
		child = pos * 2 + 1;
	}
	// 只剩一个子的收尾:((count-2)/2 == pos) → 直接搬左子
	if ((count - 2) / 2 == pos) {
		const qint64 left = pos * 2 + 1;
		listData[pos] = listData[left];
		pos = left;
	}

	// ② 上浮:新动作 text() 更小就继续往上
	if (fromIndex < pos) {
		while (fromIndex < pos) {
			const qint64 parent = (pos - 1) / 2;
			if (textCompare(listData[parent], action) <= 0)
				break;
			listData[pos] = listData[parent];
			pos = parent;
		}
	}

	// ③ 落位
	listData[pos] = action;
}
