// ExplorerDelegateFace.cpp — 文件浏览器条目委托。

#include "Widgets/Views/ExplorerDelegateFace.h"

// 出处:QMetaObject 0x01194480(methods=0,signals=0,superdata=WidgetDelegate);
// ctor 内联在调用点。
ExplorerDelegateFace::ExplorerDelegateFace(QObject *parent)
    : WidgetDelegateFace(parent)
{
}

// dtor 0x008f0740(19B)真身:零字段;
// deleting 0x008f0754(37B)真身:+ operator_delete(_, size)。
ExplorerDelegateFace::~ExplorerDelegateFace() = default;
