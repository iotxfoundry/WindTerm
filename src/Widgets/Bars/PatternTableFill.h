#pragma once

#include <QString>

class QTableWidget;

// PatternTableFill — TextMark 表 pattern 行填充(自由函数;宿主表 +0x40)。
//
// 出处:0x00567636 s_text_pattern_567636(1600B,0017.c)真身:
//   行界门(0 ≤ row < rowCount);map 取 "text.pattern"/"description"(缺省空)
//   → QTableWidgetItem(tr("Text",0xc9fb6a))+ 两枚"换行 → 空格"单元格
//   (QRegularExpression("\\r?\\n") replace;.setData(3, 原 pattern)/
//   setData(3, 原 description))→ setItem(0/1/2)+ setData(0x100, map)→
//   resizeRowToContents(row)。

// 0x00567636(1600B)真身(结构级;QVariantMap 读取面照序)。
void patternTableFillRow(QTableWidget *table, int row, const QString &pattern,
                         const QString &description);
