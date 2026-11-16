// 出处:0x00a8991e(convert_qmapToStdMap 真身)。

#include "Utility/QMapBridge.h"

std::map<std::string, std::string>
qmapToStdMap(const QMap<QString, QVariant> &src)
{
	std::map<std::string, std::string> out;

	// QMap 红黑树中序遍历(Qt5 QMap 的 const_iterator 即此语义)
	for (auto it = src.constBegin(); it != src.constEnd(); ++it) {
		const QString k = it.key();
		const QString v = it.value().toString(); // 值统一字符串化
		out.emplace(k.toUtf8().toStdString(), v.toUtf8().toStdString());
	}
	return out;
}
