#pragma once

#include <QPointF>

// EditorHitTest — 屏幕坐标 → 编辑器位置(行/列)的命中测试。
//
// 出处:0x00a2b246(641B,自由函数,语料名 `editor_hitTest`)。
// 实参:`(x, y, out, ed, clampFlag, col?, extra?)`;出参是一个 **RunNode**
// (三字段:`[0]` 值、`[1]`、`[2]`;由 `runstyles_runnode_init` 初值化)。
//
// **本函数顺带把三个编辑器偏移定死了**(都是 int,直接参与算术):
//   `ed+0xd04` = **行高**(像素)      —— `line = floor(y / 行高)`
//   `ed+0xd7c` = **左侧留白/装订线宽** —— `x` 先减掉它
//   `ed+0x1098` = **行索引/文档对象**(行数、行首偏移都从它取)
//   `ed+0x10a0` = **文本长度对象**(`editor_textLength(ed+0x10a0)`)
//   ⇒ `ed+0x1098` 与 `getSelRange` 里 `FUN_00930e4e(*(ed+0x1098), from, 0)`
//     **同址互证**,可当确定事实。
//
// 逐句(两个分支):
//   **clampFlag == 0**:
//     `col = xToColumn(ed, x) - 左留白`;
//     `line = floor(y / 行高)`;**负行号夹到 0**;
//     `if (文本长度(ed+0x10a0) <= line)` → 出参 = `runNode(行数(ed+0x1098), 0, 0)`
//        (**越界给"末行之后"的空节点**,不报错);
//     否则 `mapToPosition(x, &tmp, ed, line, 列, …)` → 出参 = `runNode(值, −1, 0)`。
//   **clampFlag != 0**:
//     先取**可见矩形**(`FUN_00a1f7e2`);若控件有坐标变换(vtable +0x80 非默认),
//     把矩形与点都按该变换平移;
//     然后要求 `rect.left ≤ x ≤ rect.right`、`rect.top ≤ y ≤ rect.bottom`、
//     `x ≥ 左留白`、`y ≥ 0` —— **全部满足**才继续做同样的行列换算;
//     越界 → 返回空节点(值 = `−1`)。
//
// ⇒ 五条可复用结论:
//   1. **行 = `y / 行高` 取整、再夹到 `[0, 行数)`** —— 行高是**整数**,不是浮点度量。
//   2. **列 = x 减左留白后再换算**;左留白(装订线/行号栏)因此**不参与列号**,
//      点在上面会得到列 0 而非负列。
//   3. **越界不报错**,而是给 `runNode(行数, 0, 0)` / 值 `−1` 的"空位置"。
//   4. `clampFlag` 就是"**是否要求点落在可见区域内**"的开关:0 = 只看文档边界,
//      非 0 = 连可见矩形一起卡(滚动到屏幕外的点会被拒)。
//   5. **坐标变换走 vtable +0x80**,默认实现 `FUN_00a1e400` 时跳过 ——
//      即"缩放/平移"是可选能力,不是所有视图都有。
//
// ⚠ cited:0x00a22508(x→列)、0x00a1fbaa(行列→位置)、0x00a1f7e2(可见矩形)、
//   `runstyles_runnode_init`、`editor_textLength`、0x0092801a(行数)。

// RunNode:三字段,由 runstyles_runnode_init 初始化
struct EditorRunNode {
	qint64 value = 0;  // [0]
	qint64 f1 = 0;     // [1]
	qint64 f2 = 0;     // [2]
};

// 0x00a2b246(641B)
EditorRunNode editorHitTest(double x, double y, void *ed, bool clampToVisible,
                            int column, qintptr extra);
