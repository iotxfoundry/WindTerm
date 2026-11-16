// 出处:0x00967588(872B,macro_parseCondPos 真身)。

#include "Editor/Engine/MacroPositions.h"

#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

namespace {
void recomputeCachedPos(void *host); // 0x00967576 — cited
} // namespace

// 0x00967588(872B)真身。四条结论见头注。
void shiftRecordedPositions(void *host, qint64 limitPos, qint64 delta)
{
	auto *const base = static_cast<char *>(host);
	const int c18 = *reinterpret_cast<int *>(base + 0x18);
	const int c1c = *reinterpret_cast<int *>(base + 0x1c);

	// ① 空门
	if (c18 < 1 && c1c < 1) {
		*reinterpret_cast<qint64 *>(base + 0x20) = -1;
		return;
	}

	auto *const list = reinterpret_cast<QVariantList *>(base + 0x10);

	// ② 倒序遍历
	for (int i = list->size() - 1; i >= 0; --i) {
		QVariantMap entry = list->at(i).toMap();
		const int cond = entry.value(QStringLiteral("condition")).toInt();
		if (cond != 1 && cond != 2) // 只有 1/2 跟随文本
			continue;

		qint64 pos = entry.value(QStringLiteral("position")).toLongLong();
		if (limitPos < pos) {
			pos += delta;
			if (delta < 0 && pos < limitPos) // 删除下限夹紧
				pos = limitPos;
			entry.insert(QStringLiteral("position"), pos);
			(*list)[i] = entry;
		}
	}

	// ③ 收尾:插入/增长时先重算缓存位置,再平移
	if (delta >= 1)
		recomputeCachedPos(host);
	qint64 &cached = *reinterpret_cast<qint64 *>(base + 0x20);
	if (limitPos < cached)
		cached += delta;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void recomputeCachedPos(void *) { } // 0x00967576 — cited
} // namespace
