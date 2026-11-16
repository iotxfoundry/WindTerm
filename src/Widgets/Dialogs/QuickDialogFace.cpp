// QuickDialogFace.cpp — QuickDialog(批 435)
#include "Widgets/Dialogs/QuickDialogFace.h"

// FUN_006d3630(125B,0022:1844)ctor 真身
QuickDialogFace::QuickDialogFace(QWidget *parent)
	: QDialog(parent, Qt::WindowFlags(0)) // @006d3630
{
	setAttribute(Qt::WA_DeleteOnClose /*0x37*/, true);
	wire();  // @FUN_006cfe98(1230B)
}

// FUN_006cfe98(1230B)接线真身(结构段)
void QuickDialogFace::wire()
{
	// +0x68 / +0x70 / +0x78 / +0x88 / +0x90 / +0x98 六路 connect;
	//   闭包 FUN_006cf7d1 / FUN_006d2576 / FUN_006d42c5 — cited
}

// ───────── 元接口与析构补录(2026-11-16,出处:QMetaObject 0x011a3120)─────────
// 唯一信号(索引 0,发射器 0x00905708,**44B**,activate idx 0,带 2 个实参)。
// dtor 0x0090580e(88B)真身:
//   +0x60 QString 减引用 → **`json_value_destruct(+0x38)`** → QDialog 析构。
//   ⇒ **+0x38 内嵌一个 jsoncpp Value**(不是指针 —— 析构传的是地址 +0x38)。
//     这一点与 CGlobalConfig 的"+0x58 是 json 对象指针"**不同**:
//     那边是指针(取值后 destruct + delete),这边是内嵌值(直接 destruct 地址)。
//     ⇒ 判据:看 `json_value_destruct` 的实参是 `param_1 + 0xNN`(内嵌)
//       还是 `*(param_1 + 0xNN)`(指针)。
// deleting 0x00905940(101B):operator_delete(_, sizeof)。
// metacall 5B 纯转发。
