#pragma once

#include <QString>

class QWidget;

// MarkerTooltip — 悬浮标记的提示气泡(链接类标记的"Ctrl+Click"提示)。
//
// 出处:0x005c5daa(951B,自由函数,语料名 `marker_showTooltip`)。
//
// 逐句:`(widget, a2, a3, info)`;`info == 0` 时**自己去问标记**:
//   ① `信息表 = widget->vtable[+0x1d8]()`(返回 QVariantMap)
//   ② `text = 信息表["text"].toString()` / `type = 信息表["type"].toString()`
//   ③ **只对 `type == "url"` 且 text 非空的标记弹气泡**:
//        `html = "<p style='white-space:pre'>" + text
//                + "<br/><b>" + tr("Ctrl+Click to follow link") + "</b>"`
//        `QToolTip::showText(widget->mapToGlobal(…), html, nullptr)`
//      ⇒ 三个字面串全部 .rodata 实读:
//        `"<p style='white-space:pre'>"`(0xc8b351)
//        `"<br/><b>"`(0xc8b387) / `"</b>"`(0xc8a9b4)
//        提示文案 `"Ctrl+Click to follow link"`(经 tr,0xc8b36d)
//   ④ 非 url 分支:检查**自定义信号**是否已连接 —— 未连接 → 直接返回;
//      已连接 → 发信号(0x008f357a)。该信号的 `QMetaMethod` 是
//      **函数内静态**(`__cxa_guard_acquire` 守卫),进程内只构造一次。
//
// ⇒ 四条可复用结论:
//   1. **提示是富文本 + 等宽空白**(`white-space:pre`),所以标记文本里的
//      空格/换行**原样显示**,不会被 HTML 折叠。
//   2. **只有 `type == "url"` 才显示"Ctrl+Click"提示** ——
//      链接的可点击性由**标记类型**决定,不由文本里有没有 http 决定。
//   3. 气泡的第三个实参是 **nullptr**(不指定 widget 归属)——
//      气泡跟随全局坐标,不随控件移动。
//   4. `info` 非空时**跳过取信息表**、直接走下面的信号腿 ——
//      即"外部已经给了信息"的调用方拿不到工具提示,只能拿到信号。
//
// ⚠ cited:0x008f357a(信号发射)、`vtable+0x1d8`(取信息表)。

void showMarkerTooltip(QWidget *widget, quintptr a2, quintptr a3, void *info);
