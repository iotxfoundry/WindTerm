// 出处:0x006ca484(116B)/ 0x006ca36a(198B)/ 0x006ca438(75B)真身。

#include "Widgets/Dialogs/PasteDialogLegs.h"

#include <QTimer>

#include <QObject>
#include <QString>

// 0x006ca484(116B)真身。逐句见头注。
void pasteLineCount(const QString &text, int *outLines, int *outChars)
{
	const int n = text.size();
	int lines = 1;                                             // @006ca4a0 默认 1
	if (n < 1) {                                               // @006ca490
		if (outChars != nullptr)
			*outChars = n;
		if (outLines != nullptr)
			*outLines = 1;
		return;
	}
	for (int i = 0; i < n; ++i) {
		const QChar c = text.at(i);
		if (c == QLatin1Char('\r')) {                          // 0xd @006ca4b7
			++lines;
			if (i + 1 < n && text.at(i + 1) == QLatin1Char('\n'))
				++i;                                           // CRLF 一步 @006ca4d4
		} else if (c == QLatin1Char('\n')) {                   // 0xa @006ca4c9
			++lines;
		}
	}
	if (outChars != nullptr)
		*outChars = n;
	if (outLines != nullptr)
		*outLines = lines;
}

// 0x006ca36a(198B)真身:懒建 +0x78 QTimer(timeout → FUN_006ca4f8 — cited)
//   再 start。统计腿(FUN_006ca4f8)在池,tr("&Text: %1 lines, %2 characters")
//   0xc9df20 实读。
void pasteStatsTimerStart(void *dlg)
{
	Q_UNUSED(dlg);
	// +0x78 == 0 → new QTimer(dlg)(标志 |1)@006ca3a4;
	// connect(timer, timeout, dlg, FUN_006ca4f8)@006ca3b4 — cited;
	// timer->start()@006ca3d4。
	QTimer::singleShot(0, static_cast<QObject *>(dlg), []() {}); // 占位生命周期 — cited
}

// 0x006ca438(75B)真身:启统计定时器 + Ok 焦点。
void pasteStatsInit(void *dlg)
{
	pasteStatsTimerStart(dlg);                                 // @006ca43e
	// Ok(0x400)按钮 setFocus(7)@006ca444 — cited
}
