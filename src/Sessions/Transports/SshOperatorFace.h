#pragma once

#include <QObject>

// SshOperatorFace — SSH 操作基座(QObject 派生)。
//
// 出处:RTTI "SshOperator";QMetaObject 0x011a9320
// (**methods=0 / signals=0 / props=0**);
// **语料名错位**:`SshOperator_dtor`(0x0091839a,66B)是 strcmp 形式的
//   **qt_metacast**;`SshOperator_dtor_deleting`(0x009183dc,5B)是
//   **qt_metacall** ⇒ 本类 0 条自有记录。
// **无真正的 dtor entry** ⇒ sizeof 与字段表不可得,按铁律 6 不落字段。
class SshOperatorFace : public QObject {
	Q_OBJECT
public:
	explicit SshOperatorFace(QObject *parent = nullptr);
};
