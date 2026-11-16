#pragma once

#include <QString>

// EditorLineCommands — 三条"按行/按串"编辑器命令的**入口契约与动作名**。
//
// 出处(三个自由函数,本批真身):
//   0x00a05738(878B)`editor_applyCase`     —— 按选项转换串大小写
//   0x00a35652(851B)`editor_trimLineBlanks` —— 去行首/行尾空白
//   0x00a3a0a6(806B)`editor_indentLines`    —— 增/减行缩进
//
// ── 三条共用的入口契约 ──
//   都先调 **`editor_selMake(&sel, ed, 动作名, 0xc, 2)`**(0x00963aa0,113B)
//   —— 与 `editor_undoBegin` 里那个 `&2` **同一个 kind**,0xc 是伴生常量。
//   然后按 `from == -1 && to == -1` 判定"**作用于整篇**"(取视图完整区间),
//   否则作用于给定区间。
//
// ── 动作名(进撤销栈的显示名,字面实读)──
//   0x00a35652: `trailing ? "Trim Line Trailing Blanks" : "Trim Line Leading Blanks"`
//   0x00a3a0a6: `increase ? "Increase Line Indent" : "Decrease Line Indent"`
//   ⇒ 两条都是**布尔开关 + 一对动作名**,布尔为假时是"leading / decrease"。
//
// ── 0x00a05738 的特殊处 ──
//   大小写选项是**字面串**(不是枚举):
//     **`"downcase"`** → 逐字节 `std::ctype<char>::tolower`(facet 虚表 +0x20)
//     **`"upcase"`**   → 逐字节 `std::ctype<char>::toupper`(+0x10)
//   两者都在 **`std::string`(字节串)** 上做,再用 `std::string::push_back`
//   把结果追加到出参。
//
// ⇒ 四条可复用结论:
//   1. **大小写转换是"按字节 + C locale"的**(`std::ctype<char>`),
//      **不是 UTF-8 感知** —— 对非 ASCII 文本(中文/带重音的拉丁字母)无效或乱改。
//      这是原版行为,不要"顺手"换成 `QString::toUpper`。
//   2. 三条命令都把**动作名写进撤销栈**,所以撤销菜单里看到的就是这些英文串。
//   3. **`-1/-1` = 全篇** 是这套编辑器命令的通用约定(不是"无选区")。
//   4. 行区间是通过 **RunStyles 的 run 表**遍历出来的(视图对象 vtable
//      +0x30/+0x38/+0x40),即**按"连续同属性段"处理**而不是逐行 ——
//      所以一次缩进可能跨多段的代价是多次 run 回调。
//
// ⚠ RunStyles 属 B 类(`docs/ext-boundary.md`:不逆向),其 run 遍历腿
//   一律委托真库;此处只落"入口契约 + 动作名 + 布尔极性"。
// ⚠ cited:0x00963aa0(editor_selMake)、0x0096bd82/0x0096bd50(视图区间)、
//   0x0088ff00(段属性查询)、0x00925200/0x0092520c(行首/行尾位置)。

// 0x00a05738(878B)
void applyCaseString(void *ed, void *outString, void *args);
// 0x00a35652(851B)
void trimLineBlanks(void *ed, bool trailing, qint64 from, qint64 to);
// 0x00a3a0a6(806B)
void indentLines(void *ed, bool increase, qint64 position);
