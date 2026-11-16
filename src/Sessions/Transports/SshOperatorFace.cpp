// SshOperatorFace.cpp — SSH 操作基座。

#include "Sessions/Transports/SshOperatorFace.h"

// 出处:QMetaObject 0x011a9320(methods=0 signals=0);ctor 内联在调用点。
SshOperatorFace::SshOperatorFace(QObject *parent)
    : QObject(parent)
{
}

// 本类无 dtor entry(两个 moc 名字都是错挂,见头注)⇒ 不落字段。
// metachsemantics:metacast 0x0091839a / metacall 0x009183dc(5B,纯转发)。
