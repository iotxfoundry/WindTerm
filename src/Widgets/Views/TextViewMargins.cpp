// TextViewMargins.cpp —— margin 表三腿真身。
//
//   s_text_hiddenMargins_5c207a(247B):
//     ① FUN_005b95b4(0x7595,30101)— 全 margin 隐藏(成员 +0x1ab..1ae)
//     ② 遍历传入表(qlist begin(+8)/end(+0xc)指针对,元素 u64 margin id)
//        逐项 FUN_005bdc2e(0x7596,30102)— 单 margin 应用
//     ③ sessionOptionGet("text.hiddenMargins",QVariant())→ toStringList
//        → FUN_005bd3d6(0x7592,30098)— 键值列表下发
//   FUN_005bd3d6(108B):QVariant(QStringList) → send(0x7592)。
//   FUN_005bdc2e(84B):send(0x7596, marginId)。
//   FUN_005b95b4(109B):send(0x7595)。
//
// margin id = u64(qlist 元素直读);隐藏列表来自 wind.config
// "text.hiddenMargins"(逗号名表 — 与 columnMarkerColumns 同型)。

#include "Widgets/Views/TextView.h"

#include <QStringList>
#include <QVariant>

#include "Editor/Config/SessionOptGet.h"

namespace {
constexpr uint kCmdMarginsHideAll = 0x7595; // WT 30101(FUN_005b95b4)
constexpr uint kCmdMarginApply    = 0x7596; // WT 30102(FUN_005bdc2e)
constexpr uint kCmdMarginsNames   = 0x7592; // WT 30098(FUN_005bd3d6)
} // namespace

namespace {
void send(TextView &view, uint cmd, const QVariant &a = QVariant())
{
	QVariant result;
	view.sendEditor(result, int(cmd), a, QVariant());
}
} // namespace

// 0x005b95b4(109B)真身:全 margin 隐藏(无参)。
void textViewMarginsHideAll(TextView &view)
{
	send(view, kCmdMarginsHideAll); // @005b95f3
}

// 0x005bdc2e(84B)真身:单 margin 应用(u64 id)。
void textViewMarginApply(TextView &view, quint64 margin)
{
	send(view, kCmdMarginApply, QVariant::fromValue<quint64>(margin)); // @005bdc52
}

// 0x005bd3d6(108B)真身:margin 名表下发(QStringList → 0x7592)。
void textViewMarginsSetNames(TextView &view, const QStringList &names)
{
	QVariant result;
	view.sendEditor(result, int(kCmdMarginsNames), QVariant(names),
	                QVariant()); // @005bd40f
}

// 0x005c207a(247B)真身:hiddenMargins 初始化三步。
void textViewHiddenMarginsInit(TextView &view, const QList<quint64> &margins)
{
	textViewMarginsHideAll(view); // ① 0x005b95b4
	// ② 表遍历:qlist begin(+8)/end(+0xc)指针对,元素 u64(0x005c20aa-d5)
	for (quint64 m : margins)
		textViewMarginApply(view, m);
	// ③ 键值列表("text.hiddenMargins" → toStringList → 0x7592)
	// 语料:optGet 结果(QList 承)→ toStringList(0x005c211d)
	const QStringList names = sessionOptionGet(
	    &view, QByteArray("text.hiddenMargins"), QVariant())
	    .toStringList();
	textViewMarginsSetNames(view, names);
}
