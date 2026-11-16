// SuperTermFace.cpp — 终端视图面抽象。

#include "Terminal/SuperTermFace.h"

// 出处:QMetaObject 0x011a82e0(methods=37 signals=37);ctor 内联在调用点。
SuperTermFace::SuperTermFace(QObject *parent)
    : QObject(parent)
{
}

// 0x007f582e(809B)dtor 真身(结构段):
//   +0x1e0 的列表:先 detach(0x007fa000),再逐元素释放 ——
//     元素内部带引用计数(dtor 走 0x007fa000 那条腿),与 BreadButton 同型;
//   其余字段释放后落 QObject 析构(具体偏移见 dtor 其余段落,未逐条转写)。
// deleting 0x007f5b58(23B)真身:+ operator_delete(this, **0x210**)。
//
// 注:0x007f834c(4449B)是 **QMap<QString,QVariant> 的 free-tree 模板实例**,
//   与 KitGroup / OneKeyCenter / ForwardingCenter 里那三个 4449B 完全同尺寸,
//   不是本类私有逻辑。
SuperTermFace::~SuperTermFace() = default;

// metasurface:metaObject 0x00913150;qt_metacast 0x00914358;
// qt_metacall 0x0091439a(109B);分发 h91382e 0x0091382e(2834B)本批 cited ——
// 37 条信号与索引序已按串表钉住,分发体留到终端面开批。
