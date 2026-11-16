// TextEditLineOps.cpp —— TextEdit 行操作双件真身(QMap 装配腿)。
// 消费点:TextEdit metacall(0x008f267a)真逻辑体表:
//   35 removeDuplicateLines(0x005cc94e)/ 43 shuffleLines(0x005cebe6)。
//
// 语料逐句(view, caseFlag):
//   0x005cc94e:map = {{"type","unique"(0xd0cef9 实读)},
//                     {"case",  QVariant(caseFlag)},
//                     {"numeric", false},
//                     {"punctuation", true}}
//     → send(0x758a=30090, QVariant(map))(引擎 0x006698xx QCollator 面,
//       EditorEngine.cpp 0x758a 已落);
//   0x005cebe6:同型,{type="shuffle"} 单键 + 其余腿 = 语料 if(1<…)
//     共享空分支(shared_null 短路;Ghidra 警告原样)— 装配面同相;
//   QMap 节点 0x30:key QString@+0x18(引用计数复制)/value QVariant@+0x20
//     (textview-impl.md 属性表同布局);destructor 噪声段(~80%)为
//     Ghidra 内联展开,Qt5 QMap 承载同相。
//
// ⚠ caseFlag:0x005cc9d6 QVariant(int)(ebp 实参)→ "case" 值;
//   "numeric"/"punctuation" 常量 false/true(0x005cc9fc/0x005cca1e 实读)。

#include "Widgets/Views/TextEdit.h"

#include <QMap>
#include <QVariant>

// 0x005cc94e(8699B)真身:removeDuplicateLines(case)。
void TextEdit::removeDuplicateLines(int caseFlag)
{
	QMap<QString, QVariant> options;
	options.insert(QStringLiteral("type"),
	               QVariant(QByteArray("unique"))); // 0xd0cef9 fromRawData 实读
	options.insert(QStringLiteral("case"), QVariant(caseFlag));   // @005cc9d6
	options.insert(QStringLiteral("numeric"), QVariant(false));   // @005cc9fc
	options.insert(QStringLiteral("punctuation"), QVariant(true)); // @005cca1e
	sendEditor(m_result, 0x758a, QVariant(options), QVariant()); // @005ce32e
}

// 0x005cebe6(7738B)真身:shuffleLines()。
void TextEdit::shuffleLines()
{
	QMap<QString, QVariant> options;
	options.insert(QStringLiteral("type"),
	               QVariant(QByteArray("shuffle"))); // 0xd0cf05 fromRawData 实读
	// 语料其余键走 shared_null 短路(空表分支)— 单键表同相
	sendEditor(m_result, 0x758a, QVariant(options), QVariant()); // @005d02e9
}
