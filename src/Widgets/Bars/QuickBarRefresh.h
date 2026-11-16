#pragma once

#include <QString>
#include <QWidget>

// QuickBarRefresh — QuickBar 刷新族(自由函数;主腿 0x0056f866 3951B)。
//
// 出处(真身,结构级):
//   0x0056f866 s_king__config_56f866(3951B,0017.c:45000):
//   (a) json 根(FUN_008065a2)空 → 返回;
//   (b) showMultipleGroups 假 且 +0x68 >1 → 折叠为首项单项;
//   (c) QHash<QString> 收集全部 quick.group → 倒序删除 hash 查不到的项;
//   (d) +0x58 QMenu::clear;king::config + tr("Config") action 头插
//       (connect triggered→闭包 0x0056f1d9 = openQuickDialog 空参);
//   (e) 遍历 json:group=="Quick"(compare)→ 收集 QList;
//   (f) 全部组名插 std::set(_Rb_tree 排序去重);
//   (g) Quick 列表非空 → QWidgetAction(LabelAction_vtable)+QLabel(tr("Quick"))
//       + addWidget;FUN_0056e420(排序去重腿);逐项 s_quick_group_56be56(...,3)
//       + addAction;
//   (h) 组数>0 → showMultipleGroups 重读;tr("Groups")(0xd0cb2f)标签
//       QWidgetAction;逐组 QAction(text=组名,setData("group"))+ addAction
//       +connect(triggered→0x0056f5c5);FUN_0056f262(勾选同步);
//   (i) showGroupTitle 假 → pixelMetric(0x52);+0x38 布局 setSpacing;
//       findChildren<QToolBar*> 逐个 removeWidget+deleteLater;
//   (j) +0x68 每项 s_ActionButton_56e540(已落 ActionToolBarFace)→
//       insertWidget(+0x38, idx)。

// 0x0056f866(3951B)— 结构级转写;cited 段:json 读取/组名集合/_Rb_tree
//   /QHash 三段(Qt/STL 委托),其余语句序照语料。
void quickBarRefresh(QWidget *quickbar);

// 0x0056f476(335B)组切换真身:contains(text,1) 命中 → 找到同串项 removeAt;
//   contains 假 且 !showMultipleGroups → 清空 +0x68;append(text);
//   FUN_0056f262(勾选同步)。
void quickBarToggleGroup(QWidget *quickbar, const QString &text);

// 0x0056f5c5(646B)组 action triggered 槽真身:sender→QAction cast;
//   text;FUN_0056f476;showGroupTitle 假 → pixelMetric(0x52) 间距;
//   +0x38 setSpacing;findChildren<QToolBar*> 逐个 removeWidget+deleteLater;
//   +0x68 每项 s_ActionButton_56e540 → insertWidget。
void quickBarGroupTriggered(QWidget *quickbar);

// 0x0056f262(500B)勾选同步真身:showMultipleGroups;actions() 遍历;
//   data()=="group"(compare)命中 → text ∈ +0x68 → setCheckable+setChecked。
void quickBarSyncChecks(QWidget *quickbar);
