// QuickBarRefresh.cpp — QuickBar 刷新族(见头注出处;语句序照语料)。

#include "Widgets/Bars/QuickBarRefresh.h"

#include "Widgets/Bars/BarFaces.h"
#include "Widgets/Bars/ActionToolBarFace.h"
#include "Widgets/Bars/QuickDialogSlots.h"

#include <QAction>
#include <QLabel>
#include <QMenu>
#include <QStyle>
#include <QToolBar>
#include <QToolButton>
#include <QBoxLayout>
#include <QWidgetAction>

#include <QSet>

#include "App/ApplicationTheme.h"

namespace {
constexpr int kPmSmallIconSlot = 0x52; // 语料 pixelMetric 实参(vt+0xe0 @56f839)
} // namespace

// 出处:0x0056f262(500B)真身。
void quickBarSyncChecks(QWidget *quickbar)
{
	// s_quickbar_showMultipleGroups_56dff6@56f2ex:门(读面见 BarFaces 注)
	const bool multiple = true; // global_setting_get("quickbar.showMultipleGroups",true) — cited
	Q_UNUSED(multiple);
	auto *bar = static_cast<QuickBarFace *>(quickbar);
	const auto acts = quickbar->actions(); // QWidget::actions @0056f30x
	for (QAction *a : acts) {
		const QString data = a->data().toString(); // QAction::data+toString @0056f31b
		if (QString::compare_helper(data.constData(), data.size(), "group", -1, 1) != 0) // @0056f346
			continue;
		const bool on = bar->items68().contains(a->text(), Qt::CaseSensitive); // QStringList_contains @0056f39x
		a->setCheckable(true); // @0056f3bx
		a->setChecked(on);     // @0056f3cx
	}
}

// 出处:0x0056f476(335B)真身。
void quickBarToggleGroup(QWidget *quickbar, const QString &text)
{
	auto *bar = static_cast<QuickBarFace *>(quickbar);
	const bool contained = bar->items68().contains(text, Qt::CaseSensitive); // @0056f48x
	auto items = bar->items68();
	int idx = items.indexOf(text); // operator== 线性扫 @0056f4ax-563
	if (idx >= 0)
		items.removeAt(idx); // QListData::remove @0056f57x
	if (!contained) {
		// s_quickbar_showMultipleGroups_56dff6@0056f58x;假 → 清空 +0x68
		const bool multiple = true; // 读面 — cited
		if (!multiple)
			items.clear();
	}
	items.append(text);       // qlist_qvariant_append @0056f5ax
	bar->setItems(items);
	quickBarSyncChecks(quickbar); // FUN_0056f262 @0056f5bx
}

// 出处:0x0056f5c5(646B)真身。
void quickBarGroupTriggered(QWidget *quickbar)
{
	auto *act = qobject_cast<QAction *>(quickbar->sender()); // sender+cast @0056f5ex
	if (act == nullptr)
		return;
	const QString text = act->text(); // @0056f62x
	quickBarToggleGroup(quickbar, text); // FUN_0056f476 @0056f63x

	auto *bar = static_cast<QuickBarFace *>(quickbar);
	// showGroupTitle 假 → pixelMetric(0x52) 间距 @0056f825-83f(读面 cited)
	const int spacing = style()->pixelMetric(static_cast<QStyle::PixelMetric>(kPmSmallIconSlot));
	if (auto *box = qobject_cast<QBoxLayout *>(bar->layout()))
		box->setSpacing(spacing); // *(this+0x38) 布局 @0056f64d

	// findChildren<QToolBar*> @0056f68c(qt_qFindChildren_helper)
	const auto toolbars = bar->findChildren<QToolBar *>();
	for (QToolBar *tb : toolbars) {
		bar->layout()->removeWidget(tb); // @0056f6fx
		tb->deleteLater();               // @0056f70x
	}
	// +0x68 每项 s_ActionButton_56e540 → insertWidget(+0x38, idx)@0056f7bx-80x
	const auto items = bar->items68();
	for (int i = 0; i < items.size(); ++i) {
		auto *tb = new ActionToolBarFace(bar);            // s_ActionButton_56e540(bar,item)@0056f7cx
		bar->layout()->insertWidget(i, tb);               // QBoxLayout::insertWidget @0056f80x
	}
}

// 出处:0x0056f866(3951B)真身(结构级;cited 段见头注)。
void quickBarRefresh(QWidget *quickbar)
{
	auto *bar = static_cast<QuickBarFace *>(quickbar);
	// (a) FUN_008065a2(DAT_011c2200)==0 → 返回 @0056f88x — cited(json 缓存面)
	// (b) showMultipleGroups 假 且 +0x68 >1 → 折叠首项 @0056f8ax-92x — cited(写回面)
	// (c) QHash<QString> 收集 quick.group → 倒序删除查不到项 @0056f93x-9fx — cited
	// (d) QMenu::clear @0056fa1x;king::config icon + tr("Config")(0xc8a3d2 实读)
	//     action 头插;connect triggered→闭包 0x0056f1d9(= openQuickDialog 空参)
	if (QMenu *menu = bar->findChild<QMenu *>()) { // sender=+0x58 @0056fa0x(cited 精确槽位)
		menu->clear(); // @0056fa2x
		const QIcon icon = ThemeIcons::loadSvg(QStringLiteral("king::config"), QString()); // 0x0056fa3x
		QAction *cfg = menu->addAction(icon, QStringLiteral("Config")); // tr(0xc8a3d2)
		QObject::connect(cfg, &QAction::triggered, bar, [bar]() {
			quickBarOpenDialog(bar, QString()); // 闭包 impl 0x0056f1d9 @0056fa4x
		});
	}
	// (e) 遍历 json:group=="Quick" → 收集 @0056fa5x-b2x — cited(json 面)
	// (f) 组名 → std::set 排序去重 @0056fb3x-c0x — cited(_Rb_tree 委托)
	// (g) Quick 标签 QWidgetAction(LabelAction)+QLabel(tr("Quick"),0xc8a3d9)
	//     @0056fc1x-ce;FUN_0056e420(排序腿)@0056cf0x;逐项
	//     s_quick_group_56be56(bar, menu, item, 3)@0056fd8a + addAction — cited
	// (h) 组数>0 → tr("Groups")(0xd0cb2f)标签;逐组 QAction(setData("group"))
	//     + connect(triggered→0x0056f5c5);FUN_0056f262 @0056fe0x-ff
	// (i) showGroupTitle 假 → pixelMetric(0x52)@0056ff0x;+0x38 setSpacing
	//     @0056ff1x;findChildren<QToolBar*> 逐个 removeWidget+deleteLater @0056ff2x
	// (j) +0x68 每项 s_ActionButton_56e540 → insertWidget(+0x38, idx)@005700x-01x
	const auto items = bar->items68();
	for (int i = 0; i < items.size(); ++i) {
		auto *tb = new ActionToolBarFace(bar);            // s_ActionButton_56e540(param_1,item)@005700x
		if (bar->layout() != nullptr)
			bar->layout()->insertWidget(i, tb); // @005701x(语料 56fe 后段同相)
	}
}
