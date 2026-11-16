// SessionMessageHtml.cpp — 消息字典组装与分发。

#include "Sessions/Core/SessionMessageHtml.h"

// 两个消费者(0x008cxxxx 区,尚未转写):
static void deliverToNotificationMessage(void *out, void *msg, const QMap<QString, QVariant> &m); // 0x008c6f48(1686B)
static void deliverGeneric(void *target, const QMap<QString, QVariant> &m);                        // 0x005bf6ee(115B)

// 0x005c728e(2878B)真身。逐句见头注;四个键与三种 HTML 片段都是**字面实读**:
//   "<b>%1</b><br>"(0xd=13 字节)/ "<br>"(4)/ "\n"(1)/ "id" / "text" /
//   "level" / "buttons"。
void formatMessageHtml(void *target,
                       const QString &id,
                       const QString &title,
                       const QString &body,
                       int level,
                       uint buttons)
{
	// ① 拼正文 HTML
	QString html;
	if (!body.isEmpty()) {
		if (!title.isEmpty())
			html = QStringLiteral("<b>%1</b><br>").arg(title);
		html.append(body); // cited:实参折叠,见头注 ⚠
	}
	// 无条件替换(全局,非只换一次)
	html.replace(QLatin1String("\n"), QLatin1String("<br>"), Qt::CaseSensitive);

	// ②-⑤ 消息字典(键序按语料插入序:id → text → level → buttons)
	QMap<QString, QVariant> m;
	m.insert(QStringLiteral("id"), id);
	m.insert(QStringLiteral("text"), html);
	m.insert(QStringLiteral("level"), QVariant(level));
	m.insert(QStringLiteral("buttons"), QVariant(buttons));

	// ⑥ 按目标类型分发
	if (auto *nm = dynamic_cast<QObject *>(static_cast<QObject *>(target))) {
		Q_UNUSED(nm);
		deliverToNotificationMessage(nullptr, target, m); // 0x008c6f48(1686B)
	} else {
		deliverGeneric(target, m);                        // 0x005bf6ee(115B)
	}
	// ⑦ 调用方释放 m(QMap 栈对象自动析构;语料显式 qmap_freetree_variant_nodes)
}

static void deliverToNotificationMessage(void *, void *, const QMap<QString, QVariant> &) { }
static void deliverGeneric(void *, const QMap<QString, QVariant> &) { }
