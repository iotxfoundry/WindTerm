// TextViewWrite.cpp —— TextView 大块写入预检腿(0x005c4e86,364B)真身。
// 消费点:0x00891544("\n\n" 追加 + 折叠展开,164B)/
//         0x00748b08(追加文本 + 行尾补 "\n",249B)。
//
// 语料逐句(param_1=目标视图, param_2=位置 u64, param_3=文本, param_4=select):
//   ① SCI_GETREADONLY(0x85c)→ toBool;false(只读)直接走 ③
//      —— 原版怪癖:变量名取反,实际语义 = "是否可写"。
//   ② 可写时:SCI_SETREADONLY(0x87b,false)锁写 → FUN_005c4d5e
//      (appendText 0x7551)→ SCI_SETREADONLY(true)解锁;
//   ③ 只读/解锁后:FUN_005c4d5e 直接追加。
// 注:param_4(select)与 param_2(位置)经 0x7551 打包下发,本腿不拆。

#include "Widgets/Views/TextView.h"

#include <QVariant>

namespace {
constexpr uint kSciGetReadOnly = 0x85c;  // SCI_GETREADONLY 2140
constexpr uint kSciSetReadOnly = 0x87b;  // SCI_SETREADONLY 2171
} // namespace

// 语料 ret 读法 = sendEditor 的首参(0x005b5d68 签名);同形包装。
static QVariant sendEditorRetOf(TextView &view, uint cmd, const QVariant &a)
{
	QVariant result;
	view.sendEditor(result, cmd, a, QVariant());
	return result; // NOLINT(misc-*) — result 由 sendEditor 模板写回
}

void textViewAppendTextChecked(TextView &view, quint64 position,
                               const QVariant &text, bool select)
{
	// ① 0x005c4ed8-ee:GETREADONLY → toBool(语义 = "可写",怪癖见头注)
	const bool writable = sendEditorRetOf(view, kSciGetReadOnly,
	                                      QVariant()).toBool();
	const QVariant pos = QVariant::fromValue<quint64>(position);
	const QVariant sel = QVariant(select);

	if (writable) {
		// ② 0x005c4f45-0x4f92:setReadOnly(false) → append → setReadOnly(true)
		sendEditorRetOf(view, kSciSetReadOnly, QVariant(false));
		view.appendText(pos, text, sel);      // FUN_005c4d5e / CMD 0x7551
		sendEditorRetOf(view, kSciSetReadOnly, QVariant(true));
		return;
	}
	// ③ 0x005c4f9e:只读直追
	view.appendText(pos, text, sel);
}
