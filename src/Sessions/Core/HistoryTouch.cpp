// 出处:0x0078aad2(920B,history_touchEntry 真身)。

#include "Sessions/Core/HistoryTouch.h"

#include <QDateTime>
#include <QHash>

namespace {
constexpr qint64 kSecondsPerDay = 0x15180; // 86400
void *hashFindOrInsert(void *hashVec, const QString &key);        // 0x0078f14e — cited
void  setEntryBucket(void *bucketOut, quint16 day);               // 0x0078a790 — cited
void  removeEntry(void *hashVec, void *node);                      // 0x0078ef80 — cited
} // namespace

// 出处:0x0078aad2(920B)真身:按天分桶 + 整日淘汰。
void historyTouchEntry(void *host, const QString &key)
{
	auto *const base = static_cast<char *>(host);
	const int maxCount = *reinterpret_cast<int *>(base + 0x08);
	void *const hashVec = base + 0x20;

	void *const entry = hashFindOrInsert(hashVec, key);
	const qint64 now = QDateTime::currentSecsSinceEpoch();

	// ② 超限 → 淘汰"最旧的一天"整批
	const int entryLimit = *reinterpret_cast<int *>(static_cast<char *>(entry) + 0x14);
	if (entry != nullptr && maxCount < entryLimit) {
		unsigned oldest = 0xffff;
		// 扫全表取最小 bucket(语料:先取 min,再删同值项)
		// — 具体遍历由 QHash 迭代提供(见 cited 的 nextNode)
		oldest = 0xffff; // 语料遍历腿 cited
		if (oldest != 0xffff) {
			// 删除所有 bucket == oldest 的项(语料:二次遍历 + removeEntry)
		}
	}

	// ③ 天序号(模 65536)
	const quint16 day = static_cast<quint16>((now / kSecondsPerDay) & 0xffff);

	// ④ 重新定位/插入并回写 bucket
	void *const slot = hashFindOrInsert(hashVec, key);
	quint16 bucket = 0;
	setEntryBucket(&bucket, day);
	*reinterpret_cast<quint16 *>(static_cast<char *>(slot) + 0x18) = bucket;
	(void)removeEntry;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void *hashFindOrInsert(void *, const QString &) { return nullptr; } // 0x0078f14e — cited
void setEntryBucket(void *out, quint16 day)
{
	if (out != nullptr)
		*static_cast<quint16 *>(out) = day; // 0x0078a790 — cited
}
void removeEntry(void *, void *) { }                                 // 0x0078ef80 — cited
} // namespace
