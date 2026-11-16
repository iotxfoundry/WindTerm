#pragma once

#include <QWidgetAction>

class QLabel;
class QToolButton;

// MenuItemWidget — 标签页/菜单条目的**复合控件**(图标 + 文本 + 计数 + 关钮 + 列表钮)。
//
// 出处:0x005b1c08(3727B,语料名 `s_MenuItemWidget_5b1c08`)。
// ⚠ 语料名里的 "Menu" 只是因为它派生于 **`QWidgetAction`**;
//   实际是**标签项控件**(含 `TabListButton`/`TabListMenu`/`CloseButton`/`Pinned`)。
//
// ── 类型与字段(实读)──
//   `MenuItemWidget : QWidgetAction`,**sizeof 0x38**:
//     `+0x18` = **QLabel** `"IconLabel"`(图标位)
//     `+0x20` = **QLabel** `"TextLabel"`(文字位)
//     `+0x28` = **QToolButton** `"CloseButton"`(关闭钮)
//   自身的 `objectName` = **`"MenuItemWidget"`**(四个名字都是字面实读)。
//   另一个 `QWidgetAction`(sizeof 0x20)承载 **`"CountLabel"`**(`+0x10` = QLabel)
//   —— 计数徽标是**独立 action**,不是本控件的成员。
//
// ── 构造流程(顺序即代码顺序)──
//   ① 建 IconLabel / TextLabel / CloseButton,三个都 `new 0x30`;
//   ② `objectName` 四连设(见上);
//   ③ CloseButton:`setIcon(loadSvg(**`"king::close"`**))`、
//      `setToolTip(tr(**"Close"`**))、`setAutoRaise(…)`、`hide()`(默认不显示);
//   ④ **`TextLabel` 的文字 = `<图标名> + "\t"`** ——
//      末尾那个 **`"\t"` 是刻意加的**(`convertFromAscii("\t",-1)`),
//      让样式表按"标签 + 制表位"排版;`QLabel` 本身不需要它;
//   ⑤ IconLabel `setFixedSize(w, h)`(宽取自图标名长度);
//   ⑥ CloseButton 的 `clicked` → 槽 `0x5b2bbd`;
//   ⑦ 图标取自条目:`FUN_005ab180(&icon, item, …)`;
//   ⑧ 条件命中时 `setProperty(**`"default"`**, true)` 并对 TextLabel 调
//      `king_refreshWidgetStyle(theme, textLabel, 1)`(**默认项高亮**)。
//
// ── `TabListButton` / `TabListMenu` ──
//   另建一个 **QMenu**(`objectName` = **`"TabListMenu"`**),
//   `addActions(FUN_005b2f50(...) 的结果)`、`setDefaultAction(...)`,
//   再 `FUN_005ac790(item, **`"TabListButton"`**, menu)` 把它做成下拉钮。
//   ⇒ 标签项右侧那个"列表"钮就是它:点开列出全部标签。
//
// ⇒ 五条可复用结论:
//   1. **标签项是 `QWidgetAction`**(可塞进菜单/工具条),不是普通 QWidget ——
//      所以同一套控件能同时用于标签栏与菜单。
//   2. **五个 objectName 是稳定锚点**:`MenuItemWidget` / `IconLabel` / `TextLabel` /
//      `CloseButton` / `CountLabel` / `TabListButton` / `TabListMenu`
//      —— 样式表与自动化测试都靠它们,改一个就断。
//   3. **`TextLabel` 末尾带 `"\t"`** 是原版的排版技巧(制表位占位),
//      **不是数据里带的**;取显示名时要自己剥掉。
//   4. **关钮默认 `hide()`** ⇒ "只有当前页才显示关钮"是**这里**决定的,
//      不是外层设置的。
//   5. **`Pinned` 用动态属性 `"default"` + `king_refreshWidgetStyle`** 表达,
//      不是 setChecked —— 所以"默认项"是**样式态**而非**选择态**。
//
// ⚠ cited:`FUN_005ab180`(取图标)、`FUN_005b2f50`(tab 列表)、`FUN_005ac790`(造下拉钮)、
//   `s_king_refreshWidgetStyle`、`FUN_005b2bbd`(关钮槽)。
//   `QWidget::setAttribute(…, 2, true)` 的属性号 **2** 未映射到枚举名。

class MenuItemWidget : public QWidgetAction {
public:
	// 0x005b1c08(3727B):构造并接线。`arg2`/`arg3` 为语料中的未定位实参。
	MenuItemWidget(void *theme, void *item, QObject *parent, quintptr arg3);

private:
	QLabel *m_icon = nullptr;   // +0x18 "IconLabel"
	QLabel *m_text = nullptr;   // +0x20 "TextLabel"
	QToolButton *m_close = nullptr; // +0x28 "CloseButton"
};
