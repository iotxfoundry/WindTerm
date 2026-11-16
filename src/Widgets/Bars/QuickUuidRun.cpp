// QuickUuidRun.cpp — quick 条目触发执行腿(见头注出处)。

#include "Widgets/Bars/QuickUuidRun.h"

#include <QAction>
#include <QWidget>

namespace {
inline char *base(QWidget *w) { return reinterpret_cast<char *>(w); }
} // namespace

// 出处:0x0056d890(1318B)真身(结构级)。
void quickUuidRun(QWidget *host, const QString &uuid)
{
	Q_UNUSED(uuid);
	// ① lVar3 = FUN_008065a2(DAT_011c2200)json 根;空/0 项 → 返回 @0056d8ax — cited
	// ② 遍历:json_get_string_default(item,"quick.uuid","")与 uuid 相等 →
	//    "quick.type" → FUN_006d09f6(141B,compare "Send Text" 返回 bool)
	//    @0056d8bx-cx — cited(json 面)
	// ③ "quick.text" 读;text 空 → 下一项 @0056d8dx
	// ④ FUN_008cabee(host+0x30 宿主槽)(49B:+0x88 有值直返;否则 FUN_008ca6ca
	//    → FUN_008bca9e(…,1))→ __dynamic_cast(011925c8→011a7470)取终端
	//    @0056d8ex — cited(会话链)
	// ⑤ parent 链:__dynamic_cast(011ab930)→ FUN_008d9764 → cast 011abb90
	//    @0056d8fx — cited(pane 链)
	// ⑥ FUN_0083c538(只读门):假 → FUN_005be77e(vt 0x7fffffffffffffff)
	//    /真 → FUN_00842d34;FUN_005be68c(0x7fffffffffffffff)@0056d90x — cited
	// ⑦ qstring_unescape(text)→ FUN_0083e286(注入)@0056d91x — cited
	// ⑧ QWidget::setFocus(终端,7)@0056d92x
	if (auto *term = *reinterpret_cast<QWidget **>(base(host) + 0x30)) {
		Q_UNUSED(term); // setFocus 腿 — cited(注入面未建模)
	}
}

// 出处:0x0056de16(90B)真身。
void quickUuidTriggered(QWidget *host)
{
	QObject *snd = host->sender();               // @0056de2x
	if (snd == nullptr)
		return;
	auto *act = qobject_cast<QAction *>(snd);    // __dynamic_cast QAction @0056de3x
	if (act == nullptr)
		return;
	quickUuidRun(host, act->data().toString());  // data→toString @0056d89x 头段
}
