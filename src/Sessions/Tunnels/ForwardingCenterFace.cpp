// ForwardingCenterFace.cpp — 端口转发中心。

#include "Sessions/Tunnels/ForwardingCenterFace.h"

// 出处:QMetaObject 0x0119f260(methods=4 signals=4);ctor 内联在调用点。
ForwardingCenterFace::ForwardingCenterFace(QObject *parent)
    : QObject(parent)
{
}

// dtor 0x005ecd00(308B)真身:
//   +0x18 列表(detach 后逐元素 0x005ef878 清理,元素内部 release 0x18 字节件)
//   → +0x20 列表(0x005ee504 走 qlist_data_unref)
//   → QObject 析构。
// deleting 0x005ece34(23B)真身:+ operator_delete(this, **0x28**)。
//
// 注:0x005ee52a(4449B)是 QMap<QString,QVariant> free-tree 的**第 5 份实例化**
//   (前四:KitGroup / OneKeyCenter / SuperTerm / Grep),不是本类逻辑。
ForwardingCenterFace::~ForwardingCenterFace() = default;

// metasurface:metaObject 0x008fc820;qt_metacast 0x008fca4a;
// qt_metacall 0x008fca8c(95B);子件清理 0x005ee303(154B)。
