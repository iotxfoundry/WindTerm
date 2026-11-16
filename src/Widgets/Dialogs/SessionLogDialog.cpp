// 出处:0x0070c15e(936B,log_showSaveDialog 真身)。

#include "Widgets/Dialogs/SessionLogDialog.h"

#include <QFileDialog>
#include <QFileInfo>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QWidget>

namespace {
void filterlineSetText(void *line, const QString &text);  // cited
QString joinName(const QString &dir, const char *name);   // 0x0069e842 — cited
} // namespace

// 0x0070c15e(936B)真身。逐句与四条结论见头注。
void logDialogResult(int result, void *ctx)
{
	if (result == 0) {
		if (ctx != nullptr)
			delete static_cast<char *>(ctx); // 取消 = 销毁一次性对话框
		return;
	}
	if (result != 1)
		return;

	const auto *const base = static_cast<char *>(ctx);
	QString name = QString(); // = lineEdit->text()(语料 QLineEdit::text)
	const QFileInfo fi(name);
	const QString filter = QStringLiteral("Log Files (*.log);;Any Files (*)"); // 长 32 ✓

	if (!fi.exists()) {
		// 用正则匹配 `/` 或 `\`
		const int idx = name.lastIndexOf(QRegularExpression(QStringLiteral("[/\\\\]")));
		QString dir;
		QString file;
		if (idx == -1) {
			dir = name;
		} else {
			dir = name.left(idx);
			file = name.mid(idx + 1);
		}
		if (file.isEmpty())
			file = QStringLiteral("%n_%Y-%m-%d_%H-%M-%S.log"); // %n = 会话名
		if (!QFileInfo(dir).exists())
			dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation); // 1
		name = QStringLiteral("%1/%2").arg(dir, file);
	} else if (fi.isDir()) {
		name = joinName(name, "%n_%Y-%m-%d_%H-%M-%S.log");
	}

	const QString path = QFileDialog::getSaveFileName(
	    *reinterpret_cast<QWidget **>(base + 0x10), QStringLiteral("Session Log"), name,
	    filter, nullptr, QFileDialog::Options());
	if (!path.isEmpty())
		filterlineSetText(*reinterpret_cast<void **>(base + 0x18), path);
}

namespace {
void filterlineSetText(void *, const QString &) { }                       // cited
QString joinName(const QString &dir, const char *name)                    // 0x0069e842 — cited
{
	return dir + QLatin1Char('/') + QLatin1String(name);
}
} // namespace
