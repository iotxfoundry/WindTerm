#pragma once

// AutoFormatCheck — "自动格式化"选中行的样式/标记修正(动作名 **"Auto Format"**)。
//
// 出处:0x00a248f4(770B,自由函数,语料名 `editor_checkAutoFormat`)。
//
// 逐句:
//   ① **前置门**:`FUN_00930ec0(*(ed+0x1098), −1)` 为假 → 直接返回;
//   ② `editor_selMake(&sel, ed, **"Auto Format"**, **0**, 2)`
//      ⇒ 动作名字面实读;**注意第 4 实参是 `0`,而 `Trim/Indent/Case` 三条是 `0xc`**
//      —— 同族里这一处不一致,照抄;
//   ③ `n = FUN_00975682(view)` = 选区个数;逐选区:
//        `range = scintilla_get_text_range(view, i, 0)`;
//        `fromLine = 行(range.起)`,`toLine = 行(range.止)`;
//        **单行**(`fromLine == toLine`)且 **空行**(`行首 == 行尾`):
//            `style = FUN_0092d7d6(lineIndex, line, **200**)`;
//            节点 = `runNode(行首, style, 0)`,写进 range 的两个节点槽;
//        **跨行**:`if (FUN_0092d76e(lineIndex, range.起))` →
//            节点 = `runNode(FUN_00928404(lineIndex, fromLine), 0, 0)`;
//            `if (posCmp(range.节点, node) != 0)` → 再写一次。
//
// ⇒ 四条可复用结论:
//   1. **动作名 `"Auto Format"`**,进撤销栈显示的就是它。
//   2. **`editor_selMake` 的第 4 实参在本条是 `0`**(其它三条按行命令是 `0xc`)
//      —— 说明这个实参不是全局常量,而是**每条命令自己的档位**;
//   3. **魔数 `200`** 出现在"空行取样式"的调用里(`FUN_0092d7d6(lineIndex, line, 200)`),
//      是这一族的样式基值/上限;语义未复原,**不要改成变量名**;
//   4. **单行与跨行走不同分支**:单行只处理"空行"(补样式),跨行只保证**首行标记**存在
//      —— 即自动格式化**不改文本内容**,只改样式/标记。
//
// ⚠ cited:0x00930ec0(前置判定)、0x00975682(选区数)、`scintilla_get_text_range`、
//   0x0092522a(位置→行)、0x00925200/0x0092520c(行首/行尾)、0x0092d7d6(取样式)、
//   0x0092d76e(判定)、0x00928404(取标记)、`editor_posCmp`。

// 0x00a248f4(770B)
void checkAutoFormat(void *ed);
