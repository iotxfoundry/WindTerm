// ApplicationThemeFace.cpp — 应用主题对象。

#include "App/ApplicationThemeFace.h"

// 出处:QMetaObject 0x011a6740(methods=0 signals=0);ctor 内联在调用点。
ApplicationThemeFace::ApplicationThemeFace(QObject *parent)
    : QObject(parent)
{
}

// 0x00753978(312B)dtor 真身(结构段):
//   +0x28 / +0x50 两个可空子件:非空则走 `vtable+0x20` 释放,然后置 0;
//   +0x20 主件:先取内部指针、再按内部计数释放;
//   +0x10 / +0x18 / +0x30 / +0x38 / +0x40 / +0x48 一批件依次减引用;
//   → QObject 析构。
// deleting 0x00753ab0(23B)真身:+ operator_delete(this, **0x58**)。
ApplicationThemeFace::~ApplicationThemeFace() = default;

// metasurface:metaObject 0x0090bd56;qt_metacast 0x0090bd6e;
// qt_metacall 0x0090bdb0(5B)= 纯转发。
