#pragma once

#include <QString>

// AnsiColorName — 把 **`.ansi` 颜色名**解析成 `#rrggbb` 字面量。
//
// 出处:0x007531fa(764B,自由函数,语料名 `theme_ansiColor`)。
// 实参:`(themeHost, widget, name)`
//
// 逐句:
//   ① **名字里不含字面 `".ansi"` → 原样返回**(不做任何解析);
//   ② 否则沿 **widget 的父链**找一个特定类(`dynamic_cast` 循环,
//      `parent = *(widget+8)+0x10`),用它去 `activeScheme(themeHost, 该对象)`
//      (即 0x0075319a,与本会话早前落的 `TerminalColors::activeScheme` **同一个函数**);
//   ③ 方案为空 → 仍原样返回;
//   ④ `node = schemeLookup(方案, name)`(0x009ba94c,**查不到落默认样式节点**);
//   ⑤ `color = 取色(node, 0)`;出参 = **`color.name(HexRgb)`** ⇒ **`#rrggbb`**。
//
// ⇒ 五条可复用结论:
//   1. **只有含 `.ansi` 的名字才走主题解析** —— 这是 WindTerm 配置里
//      "颜色名 ⇒ 具体色值"的唯一入口;其它颜色名按**字面**处理(交给 QColor 自己解析)。
//   2. **输出格式固定是 `#rrggbb`**(`QColor::name` 的 HexRgb 形式),
//      **不带 alpha、小写十六进制** ⇒ 拿去做样式表/URL 都安全。
//   3. 解析链是"**面板 → 配色方案 → 样式节点 → QColor**"四跳,
//      所以同一名字在不同面板/主题下可以给出**不同色值**。
//   4. 查不到名字**不报错**:`schemeLookup` 落默认样式节点,
//      于是会得到一个"默认色"而不是空 —— 拼错名字**静默变色**。
//   5. 父链查找失败(没有那个类的祖先)→ 用 `0` 去取方案,即"活动窗格"的默认方案。
//
// ⚠ cited:0x0094a576(从样式节点取 QColor)、`dynamic_cast` 目标类
//   (PTR_PTR_011a69d0,类名未复原)、0x0075319a / 0x009ba94c(已在他处落地)。

QString ansiColorName(void *themeHost, void *widget, const QString &name);
