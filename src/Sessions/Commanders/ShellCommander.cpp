// 出处:QMetaObject 元数据(moc 仅声明本类,无独立 meta 方法 —— 见 .h 头注)。
// ctor 入口地址**未单点取证**:真身化时回二进制补 FUN_ 地址,勿按基类推测。

#include "ShellCommander.h"

ShellCommander::ShellCommander(QObject *parent)
	: SuperCommander(parent)
{
}

// ───────── 收口(2026-11-16)─────────
// QMetaObject 0x011a9c80:**methods=0 / signals=0**,superdata=SuperCommander
//   ⇒ 本类 0 条自有信号槽,metacall 5B 纯转发。
// dtor 0x00918cf6(29B)真身:零自有字段(vptr 复位 + SuperCommander 析构)。
// deleting 0x00918d34(47B)真身:operator_delete(_, **0x128**)。
// metaObject 0x00918c96 / metacast 0x00918cae。
//
// ⚠ 尺寸 0x128 与 SuperCommander 的 0x128 一致 —— 说明本类**一个字段都不加**,
//   与 SerialCommander / SshCommander / TcpCommander 三兄弟完全同形
//   (四者的 dtor 都是 29B 级)。协议差异全在实现里,不在字段里。
