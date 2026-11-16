// ExplorerEditorFace.cpp — 文件浏览器内嵌编辑器。

#include "Widgets/Views/ExplorerEditorFace.h"

// 出处:QMetaObject 0x011944c0(methods=3 signals=3);ctor 内联在调用点。
ExplorerEditorFace::ExplorerEditorFace(QWidget *parent)
    : QWidget(parent)
{
}

// dtor 0x008f077a(29B)真身:零自有字段;
// deleting 0x008f07b8(47B)真身:+ operator_delete(this, **0x68**)。
ExplorerEditorFace::~ExplorerEditorFace() = default;
