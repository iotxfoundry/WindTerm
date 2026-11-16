#pragma once

#include <QByteArray>

// SshDisconnectClassify — 把 SSH 断开原因串**分类**,再决定要不要清状态。
//
// 出处:0x00862bc6(683B,自由函数,语料名 `ssh_disconnectMsg`)。
//
// 逐句(`(session, msg)`;`msg+0x08` 是一个 std::string 的 C 串):
//   `text = QString::fromAscii(<msg 描述串>)`;然后**按子串判定**
//   (全部 `indexOf(…, Qt::CaseSensitive)`,**字面实读**):
//
//   ┌ `text` 含 **"SSH_MSG_DISCONNECT"** → A
//   ├ 否则含 **"no error"**             → A
//   ├ 否则含 **"disconnected"**         → A
//   └ 否则:
//       含 **"closed"**:
//         含 **"not closed"** → 若还含 **"timeout"** → A,否则 → B
//         不含 "not closed"   → **A**
//       不含 "closed"        → 含 **"timeout"** ? A : B
//
//   **A**:`FUN_007c85dc(session, 0, QVariant())`(清/设状态,**cited**)→ 再发消息;
//   **B**:**不调用** `FUN_007c85dc`,直接发消息;
//   最后两者都:`tr(<msg 描述串>)` → `FUN_00911eb6(session, msg 类型, 文本)`。
//
// ⇒ 合成一个判据:**A ⇔ 含 `"SSH_MSG_DISCONNECT"` 或 `"no error"` 或
//   `"disconnected"`,或 (含 `"closed"` 且不含 `"not closed"`),或 含 `"timeout"`**。
//
// ⇒ 四条可复用结论:
//   1. **判定全部基于子串**,顺序敏感:`"not closed"` **先于** `"closed"` 判断
//      (否则永远命中 "closed")—— 这是典型的"长串先匹配"。
//   2. **`"not closed"` 是唯一能把 `"closed"` 从 A 拉到 B 的例外**,
//      但**再叠加 `"timeout"` 又回 A** ⇒ 谓词不是简单的"包含即命中"。
//   3. 消息文案走 **`tr(<原串>)`** —— 即**把库返回的英文串本身当翻译键**。
//      所以没进翻译表的串会原样显示。
//   4. 两个分支的差别**只在于是否清状态**;发消息这一步是共用的。
//
// ⚠ cited:`FUN_007c85dc`(状态腿)、`FUN_00911eb6`(发消息)。
//   两个函数的**语义未复原**(只能确定调用位置与顺序),故此处只落**判据**。

// 0x00862bc6(683B)
bool sshDisconnectClearsState(const QByteArray &reason);
void sshDisconnectHandle(void *session, void *msg);
