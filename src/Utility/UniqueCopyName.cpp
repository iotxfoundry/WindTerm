// 出处:0x008ebe4e(1073B,自由函数 file_uniqueCopyName 真身)。

#include "Utility/UniqueCopyName.h"

#include <QDir>
#include <QFileInfo>

// 0x008ebe4e(1073B)真身。逐句见头注。
QString uniqueCopyName(const QString &dir, const QString &fileName, int flags)
{
	QString out = fileName;
	QDir baseDir(dir);
	QFileInfo fi(baseDir, out);

	for (int n = 0; fi.exists(); ++n) {
		const QString suffix =
		    (n == 0) ? QStringLiteral(" - Copy")
		             : QStringLiteral(" - Copy(%1)").arg(n, 0, 10, QLatin1Char(' '));

		if ((flags & ~0x4) == 1) {
			// 追加到全名之后:"a.txt - Copy"
			out = fileName + suffix;
		} else {
			// 插在扩展名之前:"a - Copy.txt"
			// 无条件插 '.',故无扩展名时留下尾随点(原版怪癖,勿修)
			out = fi.baseName() + suffix + QLatin1Char('.') + fi.completeSuffix();
		}

		fi.setFile(baseDir, out);
	}
	return out;
}
