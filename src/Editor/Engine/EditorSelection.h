#pragma once

#include <QString>

// EditorSelection — 编辑器"选择/编辑事务"的三个小接口(本批全部落地)。
//
// 出处(三个自由函数,真身):
//   0x00974800( 85B)`editor_selCtor`      —— 事务对象构造(含三种附加动作)
//   0x00958a80(179B)`editor_lineEndIdx`   —— **行末位置(CRLF 感知)**
//   0x00a22d46(241B)`editor_matchBracket` —— 括号匹配 + 命中回调
//
// ── 0x00974800(85B)事务构造 ──
//   `sel[0] = ed`;`sel[1] = ed->+0x1038`(视图);`sel[2] = flags`
//   `flags & 2` → `FUN_0097557e(视图, 0)` 后返回;
//   否则 `if (!已被修改() && !(flags & 1))`:
//       `flags & 4` → `FUN_0097a2a4(视图, 1)`;
//       再 `FUN_00a2dada(ed)`。
//   ⇒ **三个位各有含义**:bit1(2) = 提前返回腿;bit0(1) = 抑制主腿;
//     bit2(4) = 额外动作。三者**不是互斥**,bit0 与 bit2 可同时出现。
//
// ── 0x00958a80(179B)行末位置 ──
//   `ed->+0x1128 != 0` → 走 `FUN_009584c6`(另一套口径);
//   `sel[0x2c] == 0`   → `lineEndPosition(视图)`(Scintilla 原生);
//   `pos < 文本长度−1`:
//       `next = 下一行行首`;
//       `if (本行有行末符)`:
//            `r = next − 1`;
//            **若 `charAt(next−2) == '\r'` 且 `next−1 ≤ 本行行首` → `r = next − 2`**
//   `else` → 行数。
//   ⇒ **"行末"不含行末符**;`\r\n` 时**两个字节都排除**(退到 `next−2`),
//      `\n` 时只退 1。这是"取可编辑区间"的正确定义,不要用 `下一行行首−1` 硬算。
//
// ── 0x00a22d46(241B)括号匹配 ──
//   建两份临时状态 → `FUN_0096be24(&view, &b, &a, 0)` → `FUN_0096c50e(&view, p2, p3)`;
//   **命中时**:`FUN_00a2270e(&tmp, ed, p2, p3)` 再走 **vtable +0x98**(通知),
//   最后返回命中标志。
//   ⇒ 匹配逻辑本身在 `FUN_0096c50e`(未转写);本函数只是"建视图 → 匹配 → 通知"的骨架,
//     且**销毁两份临时状态与视图**的顺序固定(先 b、后 a、最后 view)。
//
// ⚠ cited:0x0097557e / 0x0097a2a4 / 0x00a2dada / 0x009584c6 / 0x0092520c /
//   0x00958498 / 0x00958750 / 0x009284aa / 0x0092801a /
//   0x00a20680 / 0x00a20666 / 0x0096be24 / 0x0096c50e / 0x00a2270e。

// 事务对象(至少 3 个 qword)
struct EditorSelCtor {
	void *ed = nullptr;     // +0x00
	void *view = nullptr;   // +0x08(= ed+0x1038)
	quint32 flags = 0;      // +0x10
};

void editorSelCtorInit(EditorSelCtor *sel, void *ed, quint32 flags); // 0x00974800
qint64 editorLineEndIndex(void *sel, qint64 pos);                    // 0x00958a80
bool editorMatchBracket(void *ed, quintptr p2, quintptr p3);         // 0x00a22d46

// ── 同族第三块:0x00a2e4e6(874B)`editor_clearSelectState` ──
// **选择状态对象**在 **`ed+0xfb8`**(语料 `param_1[0x1f7]`),大小 **0x88**:
//   `+0x38` = **80 字节(10 个 qword)的"当前选区快照"**
//   `+0x48 / +0x58 / +0x60 / +0x68` = 一个 **split-vector(分块 deque)**
//   其余(qword 0..6 之外的头部)由 0x0096bd82 初始化
//
// 两个方向(由第二个实参选):
//   **flag == 0(清空)**:对象为空 → 直接返回;分块向量**已空** → 也直接返回
//       (即"没选区时不清")→ 把快照**整体置零**(10 个 qword)→ 释放分块
//       → 走 **`ed->vtable+0xa0`** 通知。
//   **flag != 0(建立)**:对象为空 → `new 0x88` + 初始化 + `+0x38..+0x80` 十连零,
//       换掉旧对象(旧的先释放分块再删);
//       分块向量**非空** → 直接返回(已建立);
//       否则 `if (!FUN_00974d18(ed+0x1038, 0))` → `FUN_0097710e(&tmp, ed+0x1038)`
//       取视图当前选区,再拷进快照与分块向量。
//   ⇒ **`ed+0x1038` 是视图槽**(与本文件 `editorSelCtorInit` 里 `sel[1] = ed+0x1038`
//     **同址互证** —— 两条独立函数对同一个偏移给出同一结论)。
//
// ⇒ 三条可复用结论:
//   1. **"清空"是幂等的**:对象空、或分块已空,都不做多余动作、也不通知。
//   2. **快照是 80 字节定长**(10 qword),与"范围列表"分开存放 ——
//      前者是"当前一处",后者是"多处选区"。
//   3. 建立方向**先判分块是否非空再取** —— 避免把已有多处选区覆盖成单点。
void editorClearSelectState(void *ed, bool build);
