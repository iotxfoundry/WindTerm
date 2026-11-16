// PatternTableFill.cpp — TextMark 表 pattern 行填充(见头注出处)。

#include "Widgets/Bars/PatternTableFill.h"

#include <QRegularExpression>
#include <QStringList>
#include <QTableWidgetItem>
#include <QTableWidget>

// 出处:0x00567636(1600B)真身(结构级)。
void patternTableFillRow(QTableWidget *table, int row, const QString &pattern,
                         const QString &description)
{
	if (row < 0) // @0056764x
		return;
	if (row >= table->rowCount()) // @0056765x
		return;
	static const QRegularExpression newlineRe(QStringLiteral("\\r?\\n")); // 5 字面 @005676xx

	// ① col0:tr("Text")(0xc9fb6a,PTR_PTR_011962e0 上下文)@0056767x
	auto *it0 = new QTableWidgetItem(tr("Text"));
	// ② col1:pattern → "\\r?\\n"→" " replace → QTableWidgetItem @0056768x-9x
	auto *it1 = new QTableWidgetItem(pattern.replace(newlineRe, QStringLiteral(" ")));
	it1->setData(3, pattern); // vt+0x20 setData(3,...)@005676ax
	// ③ col2:description → 同 replace → setData(3, description)@005676bx-cx
	auto *it2 = new QTableWidgetItem(description.replace(newlineRe, QStringLiteral(" ")));
	it2->setData(3, description);

	table->setItem(row, 0, it0); // @005676dx
	table->setItem(row, 1, it1);
	table->setItem(row, 2, it2);
	// 尾:setData(0x100, map)+ resizeRowToContents(row)@005676ex-fx
	table->resizeRowToContents(row);
}
