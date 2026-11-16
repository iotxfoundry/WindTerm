#pragma once

#include <QMap>
#include <QString>
#include <QVariant>

// SessionMessageHtml — 把"标题 + 正文 + 级别 + 按钮"组装成消息字典再分发。
//
// 出处:0x005c728e(2878B,**自由函数**,不是任何类的方法)。
//
// **它做的事就是构造一个 QMap<QString,QVariant> 消息字典**,然后按目标类型
// 分发给两种消费者。四个键(字面实读):`id` / `text` / `level` / `buttons`。
//
// 逐句结构:
//   ① 若 body(param_4 指向的串)非空:
//        html = (*title 非空) ? QString("<b>%1</b><br>").arg(*title) : html;
//        html.append(<body>);                     ← 实参折叠,见下方 ⚠
//      然后**无条件** html.replace("\n", "<br>", Qt::CaseSensitive);
//   ② m["id"]      = *id;                         ← param_2
//   ③ m["text"]    = html;
//   ④ m["level"]   = QVariant(level);             ← param_5(int)
//   ⑤ m["buttons"] = QVariant(buttons);           ← param_6(uint)
//   ⑥ dynamic_cast 分发:
//        成功 → s_SessionNotificationMessage_8c6f48(out, cast, &m)  (1686B)
//        失败 → FUN_005bf6ee(target, &m)                            (115B)
//   ⑦ qmap_freetree_variant_nodes(&m)
//
// ⇒ 两条可读出的设计:
//   · **`<b>%1</b><br>` 只在 title 非空时加** —— 标题为空时正文不额外留空行。
//   · **换行替换是全局的**(replace 的第三参是 CaseSensitive 而非"只换一次"),
//     所以正文里每个 "\n" 都变 "<br>"。QMessageBox 类控件不做这件事,
//     说明消息是给**富文本控件**(QLabel/NotificationMessage)用的。
//
// ⚠ `html.append(<body>)` 的实参被 Ghidra 折叠(踩坑 18)。此处按调用形态取
//   `*body`(与"body 非空才拼"的门一致);**未回 asm 逐条核**,故标 cited。
void formatMessageHtml(void *target,
                       const QString &id,
                       const QString &title,
                       const QString &body,
                       int level,
                       uint buttons);
