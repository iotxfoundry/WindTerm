// 出处:0x005e5146(1852B,fsitem_infoWidget 真身)。

#include "Widgets/Views/FileInfoWidget.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QLocale>
#include <QString>
#include <QWidget>

namespace {

// 0x008c55bc:取 host+0x100 的路径串(未转写,cited)
QString pathOfHost(void *host);
// 0x005e4cf2(1015B):加一行(两个 QLabel + 一个复制钮)。未转写,cited
void addInfoRow(void *host, QGridLayout *grid, int *row, const QString &label,
                const QString &value, bool flag);
// 0x005b844a(129B)/0x005b83b8(129B):缓冲区行数 / 字符数(未转写,cited)
int bufferLineCount(void *host);
qint64 bufferCharCount(void *host);

} // namespace

// 0x005e5146(1852B)真身。行序与占位串见头注。
QWidget *fsItemInfoWidget(void *host)
{
	auto *page = new QWidget(nullptr, Qt::Widget); // 语料 QWidget(0,0)
	auto *grid = new QGridLayout(page);
	int row = 0;

	const QFileInfo fi(pathOfHost(host)); // host+0x100
	const bool exists = fi.exists();
	const QLocale locale;

	addInfoRow(host, grid, &row, QStringLiteral("Disk Path:"),
	           exists ? QDir::toNativeSeparators(fi.absoluteFilePath())
	                  : QStringLiteral("None"),
	           true);

	addInfoRow(host, grid, &row, QStringLiteral("Disk Size:"),
	           locale.toString(fi.size()) + QStringLiteral(" Bytes"), false);

	addInfoRow(host, grid, &row, QStringLiteral("Created Time:"),
	           exists ? locale.toString(fi.birthTime()) : QStringLiteral("None"), true);

	addInfoRow(host, grid, &row, QStringLiteral("Modified Time:"),
	           exists ? locale.toString(fi.lastModified()) : QStringLiteral("None"), true);

	addInfoRow(host, grid, &row, QStringLiteral("Accessed Time:"),
	           exists ? locale.toString(fi.lastRead()) : QStringLiteral("None"), true);

	addInfoRow(host, grid, &row, QStringLiteral("Owner:"),
	           fi.owner().isEmpty() ? QStringLiteral("Unknown") : fi.owner(), false);

	// 权限串:三组 rwx,组间一个空格,高位组在前(每轮 insert(0,…) + >>=4)
	QString perms;
	QFileDevice::Permissions p = fi.permissions();
	for (int i = 3; i > 0; --i) {
		perms.insert(0, (p & QFileDevice::ExeUser) ? QLatin1Char('x') : QLatin1Char('-'));
		perms.insert(0, (p & QFileDevice::WriteUser) ? QLatin1Char('w') : QLatin1Char('-'));
		perms.insert(0, (p & QFileDevice::ReadUser) ? QLatin1Char('r') : QLatin1Char('-'));
		if (i == 1)
			break;
		perms.insert(0, QLatin1Char(' '));
		p = p >> 4;
	}
	addInfoRow(host, grid, &row, QStringLiteral("Permissions:"), perms, false);

	// 横线(Shape=HLine(4),Shadow=Sunken(0x30)),跨 3 列
	auto *line = new QFrame(nullptr, Qt::Widget);
	line->setFrameShape(QFrame::HLine);
	line->setFrameShadow(QFrame::Sunken);
	grid->addWidget(line, row, 0, 1, 3, Qt::Alignment());
	++row;

	addInfoRow(host, grid, &row, QStringLiteral("Buffer Lines:"),
	           QString::number(bufferLineCount(host)), false);
	addInfoRow(host, grid, &row, QStringLiteral("Buffer Characters:"),
	           locale.toString(bufferCharCount(host)) + QStringLiteral(" Bytes"), false);

	return page;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QString pathOfHost(void *) { return QString(); }        // 0x008c55bc — cited
void addInfoRow(void *, QGridLayout *, int *, const QString &, const QString &, bool) { } // 0x005e4cf2 — cited
int bufferLineCount(void *) { return 0; }               // 0x005b844a — cited
qint64 bufferCharCount(void *) { return 0; }            // 0x005b83b8 — cited
} // namespace
