#pragma once

class QMenuBar;
class QWidget;

// KingMenuBar — 主菜单栏的构造(从动作树里**只挑 kind==2 的节点**建成 QMenu)。
//
// 出处:0x00693036(575B,自由函数,语料名 `King::MenuBar::MenuBar`)。
//
// 逐句:`(ctx, ?, parent)` → QMenuBar*
//   ① `bar = new QMenuBar(parent)`(0x30 字节);
//   ② **`bar->setObjectName("MenuBar")`** —— 对象名固定,可据此反查;
//   ③ `registerBarsAndPanes(&标题, &"MenuBar")` → `bar->setWindowTitle(标题)`
//      ⇒ **窗口标题由"注册表"按名字查出来**,不是写死的串;
//   ④ `if (ctx->[0] != nullptr)`(动作树非空):
//        `FUN_006926c2(&it, ctx, ctx[0]+0x28, …)` 遍历动作表;
//        对每一项判 **`(action->+0x20 所指 +0x10) & 0xF == 2`**
//        ⇒ **kind 低 4 位 == 2 才是"菜单"**;命中则
//        `FUN_00692a70(ctx, &item, parent)` 造一个 QMenu → `bar->addMenu(menu)`。
//
// ⇒ 五条可复用结论:
//   1. **动作/条目有 kind 字段,低 4 位是类型**:`2` = 可放进菜单栏的"菜单节点"。
//      其余 kind(按钮、分隔符、子项…)在这条腿上**被跳过** ——
//      所以菜单栏只显示一级菜单,子项由 QMenu 自己装。
//   2. **`& 0xF` 是掩码而非相等**:高 4 位留给标志位(kind 之外的属性)。
//   3. **标题与对象名都来自名字 "MenuBar"** ——
//      `setObjectName` 写死,`windowTitle` 走注册表查;两者同源不同路。
//   4. 整棵菜单栏由 **动作树**驱动,不是代码里逐个 `addMenu("File")` ——
//      所以**加菜单不用改这里**,改 `wind.actions` 一类的数据即可。
//   5. `ctx->[0]` 为空时**不建任何菜单**(空菜单栏),不报错。
//
// ⚠ cited:0x006926c2(遍历)、0x00692a70(造 QMenu)、`registerBarsAndPanes`。

// 0x00693036(575B)
QMenuBar *createKingMenuBar(void *ctx, void *arg2, QWidget *parent);
