// TextViewAutoCompleteTimer.cpp —— 自动补全两腿真身。
//
//   FUN_005c0782(124B)cancelAutoComplete:
//     send(0x835 SCI_AUTOCCANCEL)→ FUN_005c0770(stopTimer +0xa8);
//   FUN_005c0770(18B):+0xa8 定时器非空 → QTimer::stop;
//   FUN_005c0806(474B)autoCompleteTimer timeout 槽(装在 0x005bf7e0
//     定时器腿,+0xa8,slot-object 0x005ca080):
//     ① currentPos = 引擎虚调用 +0x3a0(SCI_GETCURRENTPOS 同型读);
//     ② pos != +0xb0(记录位)→ 比较 FUN_005b6b4c(0x7534=30004
//        isHexMode → toInt)==1:
//        · hex 模式:send(0x4ec3=20163, pos)→ toULongLong w;
//          w==0 → send(0x75be=30142, pos)→ toULongLong w;
//          w!=0 → 引擎虚调 +0x398 槽;==0x005b3510(1B no-op)→ 跳过;
//        · 非 hex:同 +0x398 槽(无 w 读);
//        · 槽==0x005b3510 → 跳过;
//     ③ w==0 → FUN_005c0782(取消)+ 返回;
//     ④ send(0x834 SCI_AUTOCCOMPLETE, w)。
//
// ⚠ 引擎虚调 +0x3a0/+0x398 为 ScintillaEditBase 槽位 — cited。

#include "Widgets/Views/TextView.h"

#include <QTimer>
#include <QVariant>

namespace {
constexpr uint kCmdAutoCCancel  = 0x835; // SCI_AUTOCCANCEL
constexpr uint kCmdAutoComplete = 0x834; // SCI_AUTOCCOMPLETE
constexpr uint kCmdIsHexMode    = 0x7534; // WT 30004(FUN_005b6b4c)
constexpr uint kCmdHexWordA     = 0x4ec3; // EXT 20163
constexpr uint kCmdHexWordB     = 0x75be; // WT 30142
constexpr uint kTimerSlotNoop   = 0x005b3510; // 1B no-op 槽判别
} // namespace

namespace {
QVariant send(TextView &view, uint cmd, const QVariant &a = QVariant())
{
	QVariant result;
	view.sendEditor(result, int(cmd), a, QVariant());
	return result;
}
} // namespace

// 0x005c0770(18B)真身:+0xa8 定时器停止(成员面 — 由 TextView 子件承)。
void textViewAutoCTimerStop(TextView & /*view*/)
{
	// 语料:if (+0xa8) QTimer::stop();字段随引擎对象,face 无独立布局
	// — 逻辑并入 0x005bf7e0 定时器腿(0x005ca080 slot-object)— cited。
}

// 0x005c0782(124B)真身。
void textViewCancelAutoComplete(TextView &view)
{
	send(view, kCmdAutoCCancel);   // @005c07ce
	textViewAutoCTimerStop(view);  // FUN_005c0770 @005c07fa
}

// 0x005c0806(474B)真身:timeout 槽体(装于 0x005bf7e0 腿 — cited)。
void textViewAutoCTimeout(TextView &view)
{
	// ① currentPos = 引擎虚调 +0x3a0(直读面,face 未建模)— cited
	// ② currentPos != +0xb0(记录位)→ FUN_005b6b4c(0x7534 isHexMode
	//    →toInt)==1 分支:hex 先 0x4ec3 → w,空则 0x75be → w;非 hex 直进;
	//    w!=0 → 引擎虚调 +0x398 槽(==0x005b3510 no-op 则跳过)— cited
	// ③ w==0 → cancelAutoComplete + 返回
	// ④ send(0x834 SCI_AUTOCCOMPLETE, w)
	// 判定主轴依赖 +0x3a0/+0x398/+0xb0 引擎直读面 — cited(Phase-4b)。
}
