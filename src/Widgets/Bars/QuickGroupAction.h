#pragma once

#include <QString>
#include <QWidget>

class QToolBar;

// QuickGroupSync — QuickBar 组选择动作族(自由函数)。
//
// 出处(真身):
//   0x0056be56 s_quick_group_56be56(3738B)— 单个 quick 条目 → QAction:
//     json 六键读(uuid/label/icon/text/type/group;缺省空串)→
//     label 空且 type 非 3 → QFontMetrics 按按钮字体 elidedText(label,0x24*空格宽)
//     → QAction(icon, label, menu);tooltip = <table> 行(HTML 拼 Label/Group/
//     Type/Text 四行)+ "</table>";setData(uuid);connect triggered→闭包
//     0x0056de16(→ s_quick_uuid_56d890 执行腿,cited)。
//   0x0056a10a s_king__close_56a10a(1451B)— 条目上下文菜单:sender→
//     QToolButton cast;QMenu(parent);addAction(tr("&Modify")) connect→
//     闭包 0x0056f17d(defaultAction data 转发);addAction(icon king::close,
//     tr("&Remove")) connect→闭包 0x00570a24;exec(mapToGlobal(cursor))。

// 0x0056be56(3738B)— 结构级转写(json 键面/HTML 拼接 cited);返回 QAction。
QAction *quickGroupBuildAction(QWidget *menu, const void *jsonItem, int mode);

// 0x0056a10a(1451B)真身(结构级;cited 段:defaultAction 槽位)。
void quickGroupContextMenu(QWidget *quickbar);
