// 出处:QMetaObject 元数据(moc 仅声明本类,无独立 meta 方法 —— 见 .h 头注)。
// ctor 入口地址**未单点取证**:真身化时回二进制补 FUN_ 地址,勿按基类推测。

#include "SerialBridge.h"

SerialBridge::SerialBridge(QObject *parent)
	: SuperBridge(parent)
{
}

// ───────── 收口(2026-11-16)─────────
// QMetaObject 0x011a95e0:**methods=0 / signals=0**,superdata=SuperBridge
//   ⇒ 0 条自有信号槽,metacall 5B 纯转发。
// dtor 0x0086f4b0(75B)真身:**+0x18 引用计数件**减一,归零 operator_delete
//   → QObject 链析构。
// deleting 0x0086f4fc(23B)真身:operator_delete(_, **0x38**)。
// 三条小虚面:vt13 0x0086f61a(14B)/ vt14 0x0086f608(18B)均 `return this`;
//             vt15 0x0086f628(9B)。
// 公共清理腿 0x007c83c6(271B)—— 注意**它被 SshBridge 的 dtor 调用**
//   (见 SshBridge.cpp 的 ③ 步),是 Bridges 家族的共享收尾,不是本类私有。
