// TextViewHighlightSel.cpp —— 选区高亮确认腿真身(FUN_005c5826,568B)。
// 语料名(metacall 202-206 未列;消费侧 0x0055afb3 moc 转发腿 →
// FUN_005c5826)— 大选区确认:行数门 + 警告框 + 0x75c7 下发。
//
// 语料逐句(view, a, b, text):
//   ① a==b:lineA = FUN_005c1d08(view, a, 1)(0x8da SCI_WORDSTARTPOSITION
//      2266,next=1)/ lineB = FUN_005c1d9c(view, b, 1)(0x8db
//      SCI_WORDENDPOSITION 2267);否则 min/max 互换(rbp=min,r12=max);
//   ② span = max-min > 0x1ff(511)→
//      tr("You are highlighting a large amount of selected text. "
//         "(%1 bytes)\nDo you want to continue?" 0xc8b430)
//        .arg(span)→ tr("Warning" 0xc89c62)标题
//        → QMessageBox::warning(view, title, msg, 0x14000(Yes|No),
//          默认 No)(0x005c5990-0xc7 实读);
//      返回值 != 0x4000(QMessageBox::Yes)→ 返回(取消);
//   ③ send(0x75c7=30151,[min,max,text])。
//
// ⚠ %1 单位为字节数(span = 位置差)— 原版文案语义,原样保留。

#include "Widgets/Views/TextView.h"

#include <QMessageBox>
#include <QObject>
#include <QVariant>
#include <QVariantList>

namespace {
constexpr uint kCmdWordStart = 0x8da; // SCI_WORDSTARTPOSITION 2266
constexpr uint kCmdWordEnd   = 0x8db; // SCI_WORDENDPOSITION 2267
constexpr uint kCmdHighlight = 0x75c7; // WT 30151
constexpr qint64 kSpanGate   = 0x1ff;  // 511 — 0x005c5856 cmp 实读
constexpr int    kMsgYes     = 0x4000; // QMessageBox::Yes
constexpr int    kMsgButtons = 0x14000; // Yes|No(0x005c59b9 实读)
} // namespace

namespace {
QVariant send(TextView &view, uint cmd, const QVariant &a = QVariant(),
              const QVariant &b = QVariant())
{
	QVariant result;
	view.sendEditor(result, int(cmd), a, b);
	return result;
}
} // namespace

// 0x005c5826(568B)真身。
void textViewHighlightSelection(TextView &view, qint64 a, qint64 b,
                                const QVariant &text)
{
	qint64 lo = a, hi = b;
	if (a == b) {                                     // @005c5841 je 5c5a2f
		// 词边界展开(next=1):0x005c5a34/0x005c5a3c 实读
		lo = send(view, kCmdWordStart, QVariant(a),
		          QVariant(true)).toLongLong();        // FUN_005c1d08
		hi = send(view, kCmdWordEnd, QVariant(b),
		          QVariant(true)).toLongLong();        // FUN_005c1d9c
	} else if (b <= a) {                              // @005c584a jg 5c5a24
		lo = b;                                       // @005c5a24 互换
		hi = a;
	}
	const qint64 span = hi - lo;                      // @005c5853 sub
	if (span > kSpanGate) {                           // @005c5856
		// tr ×2 + arg(span)+ QMessageBox::warning(view,title,msg,Yes|No,默认No)
		// — 0x005c595c(tr 0xc8b430)/0x005c598e(arg)/0x005c59a0(tr
		// 0xc89c62)/0x005c59b9(0x14000,默认 0x5998 r8d=-1? 实读
		// r8d=0xffffffff → 默认钮取系统缺省)
		const QMessageBox::StandardButton hit = QMessageBox::warning(
		    nullptr, QObject::tr("Warning"),
		    QObject::tr("You are highlighting a large amount of selected "
		                "text. (%1 bytes)\nDo you want to continue?")
		        .arg(span),
		    QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
		if (hit != QMessageBox::Yes)                  // @005c59e8 cmp 0x4000
			return;
	}
	// ③ 三参 list [lo,hi,text] 打包(QVariant(list),0x005c58ad-c9 实读)
	//    后 send(0x75c7);text 经 QVariant(list) 第三元下发。
	send(view, kCmdHighlight,
	     QVariant(QVariantList{ QVariant(lo), QVariant(hi), text }));
}
