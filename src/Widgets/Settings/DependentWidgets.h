#pragma once

class QWidget;

// DependentWidgets — 设置页"从属控件"的**统一启用/禁用**。
//
// 出处:0x00736bfe(862B,自由函数,语料名 `settings_enableDependentWidgets`)。
// 实参:`(page, enable)`
//
// 逐句:
//   ① `w = 找页内某个特定子控件(page)`;非空才继续:
//        **`FUN_005be37e(w, enable ^ 1)`** —— 它的启用状态**永远与 enable 相反**;
//        `setEnabled(*(page+0x98), enable)` —— `page+0x98` 那个控件**跟随** enable;
//   ② 然后对四类子控件 **全部 `setEnabled(enable)`**(`findChildren` 逐个):
//        **`QRadioButton`**
//        **`QSpinBox`**        + 若 `lineEdit()` 非空 → 还设一次**光标位置**
//        **`QDoubleSpinBox`**  + 同上
//        **`QComboBox`**
//
// ⇒ 五条可复用结论:
//   1. **"从属控件"= 这四类**:单选钮、整数/浮点微调框、下拉框。
//      **不含** QLineEdit / QCheckBox / QPushButton —— 这三类需要显式接线,
//      不会被本函数连带禁用。
//   2. **有一个控件是反相关系**(`enable ^ 1`):勾选 A 时它必须**能**用、
//      取消时**不能**用 —— 典型的"启用自定义值 → 反过来禁用默认值"配对。
//   3. **微调框还要复位光标位置**:禁用/启用会重建内部 lineEdit 的显示,
//      不复位时光标会跑到开头(语料里那句 `setCursorPosition` 就是治这个)。
//   4. 判据是 `page+0x98` 这个**固定槽**的控件,不是按名字找。
//   5. 该函数**只动 enabled 状态**,不改值、不触发信号(不调 setChecked 一类)。
//
// ⚠ cited:0x005be37e(反相腿)、`findChildren` 的四个 metaobject(已实读),
//   以及 `setCursorPosition` 的实参(Ghidra 折叠,未回 asm)。

void enableDependentWidgets(QWidget *page, bool enable);
