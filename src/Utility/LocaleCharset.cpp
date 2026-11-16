// 出处:0x00762abc / 0x00762c2e(两个自由函数真身)。

#include "Utility/LocaleCharset.h"

#include <QLocale>
#include <QProcess>
#include <QProcessEnvironment>

// 0x00762abc(321B)真身:`locale -a` 输出按行切分。
QStringList localeCharsetCandidates()
{
	QProcess p;
	p.start(QStringLiteral("locale"), { QStringLiteral("-a") }, 3); // 3 = OpenMode 字面
	p.waitForFinished();
	const QByteArray out = p.readAllStandardOutput();

	// sep = 10 = '\n';第二参 1 = SkipEmptyParts;第三参 1 = CaseSensitive
	return QString::fromUtf8(out).split(QChar(10), Qt::SkipEmptyParts, Qt::CaseSensitive);
}

// 0x00762c2e(999B)真身。
QString processLocaleCharset(const QString &langOrCharset)
{
	const QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
	const QString lang = env.value(QStringLiteral("LANG")); // 字面 "LANG"
	Q_UNUSED(lang);
	const QString loc = QLocale::system().name();

	QString result = langOrCharset;
	if (result.startsWith(loc, Qt::CaseSensitive))
		return result; // 已以区域名开头 → 不再处理

	const QStringList cands = localeCharsetCandidates();
	static const char *const kSuffixes[] = { ".utf-8", ".utf8", "" }; // 字面实读

	for (const char *suffix : kSuffixes) {
		for (const QString &cand : cands) {
			// 语料:`QString("%1%2").arg(cand, suffix)` 再与输入比较
			if (QStringLiteral("%1%2").arg(cand, QLatin1String(suffix)) == langOrCharset)
				return cand; // 返回**裸名**(候选本身)
		}
	}
	return result;
}
