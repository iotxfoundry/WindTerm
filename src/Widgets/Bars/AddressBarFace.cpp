// AddressBarFace.cpp —— 从 Widgets/Faces 拆出(按 UI 架构归位)
#include "Widgets/Bars/AddressBarFace.h"

// FUN_005211fe(162B,0016.c:15189)AddressBar ctor 真身:
//   基 BreadCrumb ctor → vtable 换 AddressBar → objectName "AddressBar"
//   @00521242-57 → FUN_00521178(134B):connect(edit, FUN_008f826e →
//   this, FUN_005247c5)(edit 类未建模 → 接线 cited 不落)。
AddressBarFace::AddressBarFace(QWidget *parent)
	: BreadCrumbFace(parent) // FUN_00548546 @005211fe
{
	setObjectName(QStringLiteral("AddressBar")); // @00521242-57
	// connect(edit30(), 信号 FUN_008f826e, this, FUN_005247c5)@00521178 — cited。
}

// ───────── 收口(2026-11-16)─────────
// QMetaObject 0x0119aec0:methods=1 **signals=1**,
//   superdata=**0x0119a540 BreadCrumb** ⇒ 链条 QWidget → BreadCrumb → AddressBar。
// 唯一信号 `focusViewRequest()`(请求把焦点交给内容视图)。
//   ⇒ 地址栏回车后不自己处理,而是**发信号请上层把焦点给视图** ——
//     这条与 BreadCrumb 的 `committed` 分工:面包屑报提交,地址栏报"该切视图了"。
// dtor 0x008f8b2a(66B)真身:唯一字段 **+0x38 引用计件** 减一(归零 operator_delete)
//   → QWidget 析构;deleting 0x008f8a46(79B):operator_delete(_, **0x48**)。
// metacast 0x008f8968 / metacall 0x008f89ee(87B)。
