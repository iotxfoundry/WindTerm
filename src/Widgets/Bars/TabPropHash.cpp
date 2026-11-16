// 出处:0x005a6fbe / 0x005a7408(两个自由函数真身)。

#include "Widgets/Bars/TabPropHash.h"

#include <QTabBar>

// 0x005a6fbe(213B)真身:取第 index 页的键;越界返回空串。
QString tabEntryKey(const QTabBar *bar, int index, bool withSuffix)
{
	const int n = bar->count();
	if (n <= index)
		return QString(); // 越界门(语料:size <= index → 空)

	QString key = bar->tabText(index);
	if (withSuffix) {
		// cited:条目 +0x10 非空时 append(":" + 该段);段语义未复原
		const QString suffix = bar->tabData(index).toString();
		if (!suffix.isEmpty())
			key.append(QLatin1Char(':')).append(suffix);
	}
	return key;
}

// 0x005a7408(991B)真身:遍历建哈希,跳过 skipIndex。
QHash<QString, int> tabbarBuildPropHash(const QTabBar *bar, int skipIndex)
{
	QHash<QString, int> out;
	const int n = bar->count();
	for (int i = 0; i < n; ++i) {
		if (i == skipIndex)
			continue; // "除我之外"
		out.insert(tabEntryKey(bar, i, true), i);
	}
	return out;
}
