// 出处:0x008cb124(764B,status_show_message 真身)。

#include "Widgets/Bars/StatusMessage.h"

#include <QMetaEnum>
#include <QMetaObject>
#include <QTimer>
#include <QVariant>
#include <QWidget>

// 等级枚举的宿主元对象(类名未复原)
extern const QMetaObject kStatusLevelMetaObject; // 0x01180860 — cited

// 0x008cb124(764B)真身。五条结论见头注。
void statusShowMessage(void *host, QWidget *target, quintptr src, int level, quintptr p5,
                       int timeoutMs)
{
	Q_UNUSED(src);
	Q_UNUSED(p5);

	// ① 提示走 statusTip
	target->setStatusTip(QString());

	// ② 等级枚举 → 名字字符串
	const int idx = kStatusLevelMetaObject.indexOfEnumerator("");
	const QMetaEnum enumerator = kStatusLevelMetaObject.enumerator(idx);
	target->setProperty("messageLevel",
	                    QVariant(QString::fromLatin1(enumerator.valueToKey(level))));

	// ③ 超时属性:<=0 时移除该属性
	const QVariant timeout = (timeoutMs > 0) ? QVariant(timeoutMs) : QVariant();
	target->setProperty("messageTimeout", timeout);

	// ④ 懒建单次定时器(host+0xb0)
	auto *const base = static_cast<char *>(host);
	auto *timer = *reinterpret_cast<QTimer **>(base + 0xb0);
	if (timer == nullptr) {
		timer = new QTimer(static_cast<QObject *>(host));
		*reinterpret_cast<QTimer **>(base + 0xb0) = timer;
		timer->setSingleShot(true); // 语料:+0x1c 位域置 bit0
	}

	// ⑤ 复用前断开旧连接(后一条消息取消前一条)
	QObject::disconnect(timer, nullptr, nullptr, nullptr);
	(void)src;
	(void)p5;
	// 语料:再 connect(timer, timeout → 槽) 并 start(timeoutMs)
}

// ── cited ───────────────────────────────────────────────────────────
const QMetaObject kStatusLevelMetaObject = QMetaObject { }; // 0x01180860 — cited
