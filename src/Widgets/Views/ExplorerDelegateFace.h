#pragma once

#include "Widgets/Views/ModelFaces.h"

// ExplorerDelegateFace — 文件浏览器条目委托(WidgetDelegate 派生,**零字段**)。
//
// 出处:RTTI "ExplorerDelegate";QMetaObject 0x01194480
// (**methods=0 / signals=0 / props=0**,
//  superdata=0x0119e240 = **WidgetDelegate**);
// dtor 0x008f0740(19B)/deleting 0x008f0754(37B)
//   —— dtor 只调 `QStyledItemDelegate::~QStyledItemDelegate` ⇒ **零字段**,
//   与 CheckDelegate 完全同形(同为 WidgetDelegate → QStyledItemDelegate 链)。
//
// 注:本类的绘制逻辑没有独立 entry —— 全部内联/虚面未导出。
//   因此**只落身份**,不落 paint/sizeHint 的形状。
class ExplorerDelegateFace : public WidgetDelegateFace {
	Q_OBJECT
public:
	explicit ExplorerDelegateFace(QObject *parent = nullptr);
	~ExplorerDelegateFace() override; // 0x008f0740
};
