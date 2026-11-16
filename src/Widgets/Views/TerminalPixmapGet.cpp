// TerminalPixmapGet.cpp —— 视图取图标位图腿真身(FUN_005c9ebe,214B)。
// 消费点:TerminalWidget 标签图标(0x7544=30020 视图→QPixmap 元型读)。
//
// 语料逐句(scale 出参 QPixmap, view):
//   ① send(0x7544, QVariant(double scale))(30020;实现列 =
//      QVariant::toReal FUN_00a4186e — 引擎侧缩放读)
//   ② 结果 userType()==0x41(QPixmap 元型 id)→ constData 直接拷贝构造;
//   ③ 否则 QPixmap 空图 → QVariant::convert(0x41):
//      失败 → 出参 = 空 QPixmap;成功 → 出参 = 转换结果。
//
// ⚠ 0x41 = Qt5 QMetaType::QPixmap(67)— 语料同值;空图构造腿
//   (0x005c9f1e)为语料原样(先建空图再 convert 覆写)。

#include "Widgets/Views/TextView.h"

#include <QPixmap>
#include <QVariant>

namespace {
constexpr uint kCmdViewPixmap = 0x7544; // WT 30020
constexpr int  kPixmapTypeId  = 0x41;   // QMetaType::QPixmap
} // namespace

// 0x005c9ebe(214B)真身。
QPixmap textViewFetchPixmap(TextView &view, double scale)
{
	QVariant result;
	view.sendEditor(result, int(kCmdViewPixmap), QVariant(scale),
	                QVariant()); // @005c9efc-0x9f07

	QPixmap out;
	if (result.userType() == kPixmapTypeId) {
		out = *static_cast<const QPixmap *>(result.constData()); // @005c9f82
		return out;
	}
	QPixmap converted;                                    // @005c9f1e
	if (result.convert(QMetaType::QPixmap)) {             // @005c9f31
		out = converted;
	}
	// convert 失败 → out 保持空图(语料 0x005c9f6e 空构造腿)
	return out;
}
