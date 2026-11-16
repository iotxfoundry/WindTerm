// ToolRunnerFace.cpp — 外部工具运行器。

#include "Widgets/Controls/ToolRunnerFace.h"

#include <QTextDecoder>

// 出处:QMetaObject 0x0119f6e0(methods=3 signals=3);ctor 内联在调用点。
ToolRunnerFace::ToolRunnerFace(QObject *parent)
    : QObject(parent)
{
}

// 0x00696dbe(208B)dtor 真身:
//   ① +0x28 QTextDecoder 析构 + operator_delete(_, **0x28**);
//   ② +0x20 QString 减引用;
//   ③ 其余两条小件(+0x18)释放;
//   → QObject 析构。
// deleting 0x00696e8e(23B)真身:+ operator_delete(this, **0x30**)。
ToolRunnerFace::~ToolRunnerFace() = default;

// metasurface:metaObject 0x008fd3a8;qt_metacast 0x008fd636;
// qt_metacall 0x008fd678(93B);分发 0x008fd4ec(132B)。
