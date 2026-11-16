// 出处:0x00967976(1141B,autorun_applyTimer 真身)。

#include "Sessions/Core/AutoRunTimer.h"

#include <QTimer>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

namespace {
void runAction(void *host, const QVariantMap &entry); // trigger_parseJson — cited
} // namespace

// 0x00967976(1141B)真身。五条结论见头注。
void autoRunTimerTick(void *host)
{
	auto *const base = static_cast<char *>(host);
	auto *const list = reinterpret_cast<QVariantList *>(base + 0x10);
	auto *const timer = *reinterpret_cast<QTimer **>(base + 0x30);
	const int elapsed = *reinterpret_cast<int *>(static_cast<char *>(timer) + 0x14);

	int minRemaining = -1;

	// 倒序遍历:中途删除不影响前面待处理的项
	for (int i = list->size() - 1; i >= 0; --i) {
		QVariantMap entry = list->at(i).toMap();
		const int cond = entry.value(QStringLiteral("condition")).toInt();
		if (cond != 0) // 只有 condition==0(定时类)参与
			continue;

		const int delay = entry.value(QStringLiteral("delay")).toInt();
		const int remaining = delay - elapsed;

		if (remaining < 1) {
			// 到期:delay 归零 → 执行 → 删除
			entry.insert(QStringLiteral("delay"), 0);
			(*list)[i] = entry;
			runAction(host, entry);
			list->removeAt(i);
		} else {
			entry.insert(QStringLiteral("delay"), remaining);
			(*list)[i] = entry;
			if (minRemaining == -1 || remaining < minRemaining)
				minRemaining = remaining;
		}
	}

	// 收尾:单定时器按"最小剩余"续跑
	if (minRemaining != -1) {
		timer->start(minRemaining);
	} else {
		timer->stop();
		timer->setInterval(0);
	}
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void runAction(void *, const QVariantMap &) { } // trigger_parseJson — cited
} // namespace
