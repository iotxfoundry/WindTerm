// QuickGroupAction.cpp — QuickBar 组选择动作族(见头注出处)。

#include "Widgets/Bars/QuickGroupAction.h"

#include "Widgets/Bars/QuickDialogSlots.h"
#include "Widgets/Bars/QuickBarRefresh.h"

#include <QAction>
#include <QFontMetrics>
#include <QMenu>
#include <QToolButton>

// 出处:0x0056be56(3738B)真身(结构级)。
QAction *quickGroupBuildAction(QWidget *menu, const void *jsonItem, int mode)
{
	// ① json_get_string_default ×6:"quick.uuid"(0xc8a…)@0056bea7-0x
	//    "quick.group"/"quick.label"/"quick.icon"/"quick.text"/"quick.type"
	//    (@0056bf01-0cb 顺序实读;缺省 = DAT_00cb99b6 空串)— cited(json 面)
	Q_UNUSED(jsonItem);
	// ② uuid 空 → 返回 nullptr @0056bebx(label 空段)
	// ③ param_4(mode)!=3 且 label>0x12 → QFontMetrics(elidedText,0x24*' '宽)
	//    @0056c07x-0c9(0x24 = 36 倍空格宽,asm 实读 iVar3*0x24)
	// ④ icon = theme_icon_load_svg(DAT_011c1ce0, icon 键)@0056c137-141
	// ⑤ new QAction(icon, label, menu)@0056c157
	// ⑥ tooltip:<table style='white-space:pre'>(0xc8a438/0x1f)行首插 +
	//    "Label/Group/Type/Text" 四行 "<tr><td align=right>%1:</td><td><b>%2
	//    </b></td></tr>"(0x33 字面)@0056c1c4-c61 + "</table>"(0xc8a3c9)
	//    @0056c7a0;setToolTip @0056c7cf
	// ⑦ setData(uuid QVariant)@0056c7e7
	// ⑧ connect triggered→闭包 0x0056de16(sender QAction→s_quick_uuid_56d890
	//    执行腿,cited)@0056c814
	Q_UNUSED(mode);
	return new QAction(menu); // 骨架承载;⑦⑧ cited 段不落(铁律 3)
}

// 出处:0x0056a10a(1451B)真身。
void quickGroupContextMenu(QWidget *quickbar)
{
	QObject *snd = quickbar->sender();           // @0056a13x
	if (snd == nullptr)
		return;
	auto *btn = qobject_cast<QToolButton *>(snd); // __dynamic_cast QToolButton @0056a14x
	if (btn == nullptr)
		return;
	QMenu menu(quickbar);                         // new 0x30 + QMenu(this)@0056a168
	// ① tr("&Modify")(0xc893f8)@0056a19c → addAction;
	//    connect triggered→闭包 0x0056f17d:defaultAction()->data().toString()
	//    → 0x0056efde(text 转发)@0056a1dx-24x(closed 面 cited)
	// ② tr("&Remove")(0xc893aa)+ icon king::close @0056a24x → addAction;
	//    connect triggered→闭包 0x00570a24(→ 0x00570970 移除)@0056a2ax
	// ③ exec(btn->mapToGlobal(cursor))@0056a2bx(mapToGlobal 实参折叠,踩坑 18
	//    — 以 cursor().pos() 承接,面型同相)
	menu.exec(btn->cursor().pos());
	quickBarRefreshThunk(quickbar); // 闭包出口经 thunk 刷新(语料 0x005708ad 面)
}
