// 出处:0x0080a992(941B,quickcmd_makeLabel 真身)。

#include "Widgets/Settings/QuickCommandLabel.h"

#include <QHash>
#include <QRandomGenerator>
#include <QStringList>

namespace {
QStringList sessionNamesOf(void *themeHost, const char *kind); // 0x00756872 — cited
} // namespace

// 出处:0x0080a992(941B)真身。五条结论见头注。
QString quickCommandLabel(void *themeHost, const QString &group)
{
	const QStringList list = sessionNamesOf(themeHost, "session");

	// ② 抽 "-" 之后的部分作标签
	QStringList tags;
	for (const QString &item : list) {
		const int dash = item.indexOf(QLatin1Char('-'));
		if (dash > 0)
			tags.append(item.mid(dash + 1));
	}
	// ③ 去重 + 排序
	tags.removeDuplicates();
	tags.sort();
	if (tags.isEmpty())
		return QString(); // ④

	// ⑤ 选 tag
	QString tag;
	if (group == QLatin1String("Quick"))
		tag = QStringLiteral("deeppink"); // 特例组:写死
	else
		tag = tags.at(static_cast<int>(qHash(group) % static_cast<uint>(tags.size())));

	// ⑥ 过滤 + ⑦ 随机挑一项
	const QStringList filtered = list.filter(tag);
	if (filtered.isEmpty())
		return QString();
	const QString picked =
	    filtered.at(static_cast<int>(QRandomGenerator::global()->generate()
	                                 % static_cast<unsigned>(filtered.size())));
	return QStringLiteral("%1::%2").arg(picked, QStringLiteral("session"));
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QStringList sessionNamesOf(void *, const char *) { return QStringList(); } // 0x00756872 — cited
} // namespace
