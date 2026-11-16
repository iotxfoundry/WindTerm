// BreadButtonFace.cpp — 面包屑按钮。

#include "Widgets/Controls/BreadButtonFace.h"

// 出处:QMetaObject 0x0119ac60(methods=0 signals=0);ctor 内联在调用点。
BreadButtonFace::BreadButtonFace(QWidget *parent)
    : QToolButton(parent)
{
}

// dtor 0x008f87b4(95B)真身:
//   +0x40 QList 走 qlist_unref_dispose(元素带引用计数的列表专用清理)
//   → +0x30 QString 减引用 → QToolButton 析构
// deleting 0x008f88e8(101B)真身:+ operator_delete(this, 0x50)。
BreadButtonFace::~BreadButtonFace() = default;
