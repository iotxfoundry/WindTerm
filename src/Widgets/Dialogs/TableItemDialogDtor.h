#pragma once

// TableItemDialogDtor — TableItemDialog 析构族(0x006c5db6/0x006c5ded/
// 0x006c62f0/0x006c6342)与"启用校验腿"0x006c5e40(288B)。
//
// 出处:
//   0x006c5db6(55B)基本 dtor:vtable 复位 + **+0x38/+0x30 两 QString**
//     引用减 → QDialog::~QDialog;
//   0x006c6342(68B)deleting:同上 + operator_delete(_, **0x60**);
//   0x006c5ded / 0x006c62f0 为 Ghidra 对同一两函数的第二视图(base 调整
//     视角,param_1 = this+0x10),**同一实体**,不另立。
//   → TableItemDialogFace(批 432)sizeof = 0x60;唯一两字段 +0x30/+0x38。
//
// 0x006c5e40(288B)启用校验腿(编辑器启用/禁用 Ok):
//   方法名 +0x30 == "Public Key" → 跳过两编辑框检查;
//   否则:+0x58 输入 trimmed() 非空 && +0x50 输入非空 →
//     dynamic_cast(+0x50 → PTR_PTR_01195a90 类)— cited;
//   收尾:按钮盒 Ok(0x400)setEnabled(结果)。
//   触发方:filterPane_connectSignals(0x006c644c)+0x50/+0x58 两
//   QLineEdit::textChanged 与下拉 FUN_008f12ba(@006c65e2..668)。
void tableItemValidate(void *dlg); // 0x006c5e40(288B)
