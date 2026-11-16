// FocusModeControllerFace.cpp — 专注模式控制器。

#include "Widgets/Dialogs/FocusModeControllerFace.h"

// 出处:QMetaObject 0x011a2ea0(methods=0 signals=0);ctor 内联在调用点。
FocusModeControllerFace::FocusModeControllerFace(QWidget *parent)
    : QWidget(parent)
{
}

// dtor 0x00905690(86B)真身:唯一字段 +0x30 QString 减引用 → QWidget 析构;
// deleting 0x0090557c(92B)真身。
FocusModeControllerFace::~FocusModeControllerFace() = default;
