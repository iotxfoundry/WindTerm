// TextViewAboutToCopy.cpp —— aboutToCopy 槽真身(FUN_005c7154,273B)。
// 接线:textView_connectSignals 第①路(ScintillaEditBase 信号 4
// aboutToCopy,idx 0x00a17708,slot-object 0x005ca010)。
//
// 语料逐句(view, mime):
//   QMimeData::text() → len = size(0x005c716c call 实读):
//     len>0 且 <0x100000(1MB 门,0x005c7194 cmp 实读)→
//       setProperty("\"", text)(键 0x005c71ec '"')— 大文本先入属性表;
//       setProperty("0", text)(键 0x005c722b)— 同值异键,后写覆盖前写
//       (原版怪癖:两键同值,等价单写 "0");
//   无条件:FUN_008f2ea0(mime)= ScintillaEditBase aboutToCopy 原生
//   发射放行(metacall case 0 同地址)— cited。

#include "Widgets/Views/TextView.h"

#include <QString>
#include <QVariant>

namespace {
constexpr int kCopyGate = 0xfffff; // ≤1MB-1(0x005c717c cmp 实读)
} // namespace

// 0x005c7154(273B)真身。mimeText = QMimeData::text()(调用面 — cited)。
void textViewAboutToCopy(TextView &view, const QString &mimeText)
{
	const int len = mimeText.size();
	if (len > 0 && len <= kCopyGate) { // 0x005c717c cmp 0xfffff / jle 实读
		view.setProperty(QStringLiteral("\""),
		                 QVariant(mimeText)); // @005c71ec-0x7285
		view.setProperty(QStringLiteral("0"),
		                 QVariant(mimeText)); // @005c722b-0x7285
	}
	// FUN_008f2ea0(mime)原生放行 — cited
}
