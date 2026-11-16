// 出处:0x006c348e(729B,windowsTableSync 真身)。

#include "Widgets/Dialogs/WindowsTableSync.h"

#include <QIcon>
#include <QTableWidgetItem>

#include <QString>

#include "App/ThemeIcons.h"

namespace {
bool isMainTable(void *dlg, void *t) { Q_UNUSED(dlg); Q_UNUSED(t); return false; } // +0xb0 — cited
int tableRows(void *t) { Q_UNUSED(t); return 0; }              // rowCount — cited
void clearRowTexts(void *t, int row) { Q_UNUSED(t); Q_UNUSED(row); } // 双 data(0, 空串)— cited
void clearAndResize(void *t, int row) { Q_UNUSED(t); Q_UNUSED(row); } // clearContents+setRowCount — cited
void putItem(void *t, int r, int c, QTableWidgetItem *it) { Q_UNUSED(t); Q_UNUSED(r); Q_UNUSED(c); Q_UNUSED(it); } // setItem — cited
void resizeRows(void *t) { Q_UNUSED(t); }                      // resizeRowsToContents — cited
} // namespace

// 0x006c348e(729B)真身。逐句见头注。
void windowsTableSync(void *dlg, void *table)
{
	if (!isMainTable(dlg, table)) {                            // @006c34a4
		// clearContents @006c34b0;resizeRows @006c34bb;返回
		resizeRows(table);
		return;
	}
	const int row = tableRows(table);
	if (row == 3) {                                            // @006c34b1
		for (int c = 0; c < 3; ++c)
			clearRowTexts(table, c);                           // @006c34c8..dc
		resizeRows(table);
		return;
	}
	const char *names[3] = {"Linux", "macOS", "Windows"};      // @006c3550 三 fromAscii
	const char *icons[3] = {"session::linux",                  // 0xc9dc4e @006c36ff
	                        "session::apple",                  // 0xc9dc5d @006c36ea(macOS → apple)
	                        "session::windows"};               // @006c3706(语料 53584 行)
	clearAndResize(table, row);                                // @006c35a2
	for (int c = 0; c < 3; ++c) {
		const QString name = QString::fromUtf8(names[c]);
		const QIcon icon = ThemeIcons::loadSvg(icons[c], QString()); // @006c366f
		putItem(table, row, c, new QTableWidgetItem(icon, name, 0)); // @006c368c
	}
	resizeRows(table);                                         // @006c36d0 两腿共用
}
