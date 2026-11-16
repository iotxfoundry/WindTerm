// 文件级出处:0x00a8991e(convert_qmapToStdMap)。

#include "Utility/QMapBridge.h"

// 0x00a8991e(998B)真身 —— 出处注释必须**紧贴定义**(不能写在 include 之上),
// 否则 origin_of() 的注释块会被空行/include 截断。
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
