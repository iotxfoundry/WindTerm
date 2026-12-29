// 出处:ctor 0x007b86dc(73B)真身;metacall 0x00914d88 + 分发 0x00914cac +
// 信号发射 0x00914bf8/0x00914c58/0x00914c82 真身;QMetaObject 元数据(0x011a8ce0);
// dtor 0x009165c0/0x00914df0 结构登记(铁律 6)
#include "Sessions/Commanders/TerminalSender.h"

TerminalSender::TerminalSender(QObject *parent)
	: QThread(parent)
{
	// 语料序:QThread(parent) → 写 TerminalSender_vtable → +0x10/+0x18
	// QByteArray shared_null → +0x20 QList shared_null → +0x28 QMap
	// shared_null → +0x30 字节 = 0 → +0x34 = 0。成员默认即等价。
}

// run 0x007b8c48(4210B)引用档 —— 发送主循环(逐目标写 hex/text,进度经
// progress 信号上报);qstring_unescape 0x007b8726(1297B)引用档。
void TerminalSender::run()
{
	// 007b8c48 — cited
}
