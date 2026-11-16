#pragma once

#include <QString>

class QWidget;

// StatusMessage — 状态栏消息的**投递协议**(动态属性 + 单次定时器)。
//
// 出处:0x008cb124(764B,自由函数,语料名 `status_showMessage`)。
// 实参:`(host, target, src?, level, ?, timeout)`
//
// 逐句:
//   ① `target->setStatusTip(text)` —— 状态栏提示走 **statusTip**,不是 setText;
//   ② 把 **等级枚举转成字符串**:`QMetaObject::enumerator(0x1180860)` →
//      `QMetaEnum::valueToKey(level)` →(枚举值 ⇒ 名字);
//      `target->setProperty("messageLevel", 名字)`;
//   ③ `target->setProperty("messageTimeout", timeout > 0 ? timeout : 无效QVariant)`
//      ⇒ **timeout <= 0 时是"移除该属性",不是设 0**;
//   ④ `host+0xb0` 的 `QTimer` **懒建**(0x20 字节、父 = host),
//      并在 `+0x1c` 的位域上**置 bit0**(= `setSingleShot(true)`);
//   ⑤ `timer->disconnect()` 后把 `timeout` 接到超时槽,再启动。
//
// ⇒ 五条可复用结论:
//   1. **消息元数据走动态属性**(`messageLevel` / `messageTimeout`),
//      不是自定义 setter ⇒ 样式表/委托可以按属性选择器上色。
//   2. **`messageLevel` 存的是枚举名字符串**(QMetaEnum::valueToKey),
//      不是数字 —— 配置文件/样式表里写的是名字。
//   3. **`timeout <= 0` ⇒ 属性被移除**(`setProperty(name, QVariant())`),
//      与"设成 0"语义不同:0 是一个值,移除是"没有这个属性"。
//   4. **定时器每个 host 只有一个**(`+0xb0`),复用前先 `disconnect()` ——
//      后一条消息会**取消**前一条的定时器,所以消息是"最后一条说了算"。
//   5. 定时器创建时置 **singleShot 位**,不会周期性重复。
//
// ⚠ cited:枚举宿主 0x1180860(类名未复原)、`QTimer::timeout` 的接收槽
//   (语料在 `local_88` 后面,未逐句转写)。

void statusShowMessage(void *host, QWidget *target, quintptr src, int level, quintptr p5,
                       int timeoutMs);
