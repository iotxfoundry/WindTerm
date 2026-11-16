// 出处:0x005d937e(865B,config_getValueGuarded 真身)。

#include "Editor/Config/ConfigGuardedValue.h"

#include <QRegularExpression>

#include <cerrno>
#include <ctime>

namespace {
QVariant lookupValue(void *store, const QString &key, quintptr a5, quintptr a6); // 0x00a7fe9a — cited

// 自适应三段退让(不是 mutex)
void backOff(unsigned attempts)
{
	if (attempts < 2)
		return;
	if (attempts <= 15) {
		sched_yield();
		return;
	}
	timespec ts { };
	ts.tv_nsec = (attempts < 32) ? 100 : 10000; // 100ns → 10µs
	while (nanosleep(&ts, &ts) == -1 && errno == EINTR) {
		// 语料:EINTR(=4)重试
	}
}
} // namespace

// 0x005d937e(865B)真身。锁与回落见头注。
QVariant configValueGuarded(void *cfg, const QString &key, const QVariant &defaultValue,
                            quintptr a5, quintptr a6)
{
	auto *const base = static_cast<char *>(cfg);
	auto *const store = *reinterpret_cast<void **>(base + 0x50);
	if (store == nullptr)
		return defaultValue; // 未装配 → 不加锁,直接默认值

	// ① 标志字节自旋
	unsigned attempts = 0;
	quint8 &lock = *reinterpret_cast<quint8 *>(base + 0x20);
	while (lock != 0) {
		backOff(attempts);
		++attempts;
	}
	lock = 1;

	// ② 取值 + `.text.` 前缀回落
	QVariant v = lookupValue(store, key, a5, a6);
	if (!v.isValid() && key.contains(QLatin1String(".text."))) {
		const QString stripped = QString(key).remove(
		    QRegularExpression(QStringLiteral("^\\w+\\.(?=text\\.)")));
		v = lookupValue(store, stripped, a5, a6); // 回落后不再校验
	}

	lock = 0; // 解锁

	// ③ 出参
	return v.isValid() ? v : defaultValue;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QVariant lookupValue(void *, const QString &, quintptr, quintptr)
{
	return QVariant(); // 0x00a7fe9a — cited
}
} // namespace
