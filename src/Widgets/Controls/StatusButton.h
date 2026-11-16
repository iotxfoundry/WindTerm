#pragma once

#include <QVariant>

class QAbstractButton;

// StatusButton — 配置项状态的**四态按钮**(文案 + 颜色)。
//
// 出处:0x0058f3e6(895B,自由函数,语料名 `statusButton_setState`)。
//
// 实参:`(host, state)` —— `host[0]` = 按钮,`host[1]` = 宿主对象。
//
// 逐句:
//   ① **未初始化就强制归零**:`if (host[1]+0xa0 == 0) state = 0`
//      ⇒ 宿主那一位为空时,无论传什么状态都按 **0** 处理。
//   ② 四态文案(tr 源串全实读):
//        **1 → "Changed"**  ·  **2 → "Mismatched"**
//        **3 → "Unknown"**  ·  其余(含 0) → **"Known"**
//   ③ `setText(文案.toUpper())` ⇒ 显示为 **CHANGED / MISMATCHED / UNKNOWN / KNOWN**
//      —— 界面上一律全大写,不是原样大小写。
//   ④ 颜色:样式表字面 `"QToolButton { color: %1; }"`(长 0x1a ✓)
//        **state == 1 → "red"**,其余(含 2/3)→ **"green"**
//      ⇒ **只有 "Changed" 是红的**;"Mismatched" 与 "Unknown" 都是绿的。
//        这不是笔误,语料里就是 `if (state == 1) red else green` 一条判断。
//
// ⇒ 三条结论:
//   1. 这是"配置文件相对内置版本的状态"指示器(known/changed/mismatched/unknown),
//      常见于设置页头部那枚小按钮。
//   2. **颜色只有两种**、判据只有 state==1 —— 想加第三色必须改这条 if,
//      不存在"按 state 取色"的表。
//   3. 文案走 `tr()`,颜色不走(直接 QLatin1String "red"/"green")。
class StatusButton {
public:
	// host[0] = 按钮,host[1] = 宿主(取 +0xa0 判初始化)
	static void setState(void **host, const QVariant &state);
};
