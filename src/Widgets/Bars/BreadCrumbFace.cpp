// BreadCrumbFace.cpp —— 从 Widgets/Faces 拆出(按 UI 架构归位)
#include "Widgets/Bars/BreadCrumbFace.h"

// FUN_00548546(110B,0017.c:16245)ctor 真身:
//   @00548546 QWidget(parent,0);@0054856x +0x38/+0x40 = 0;
//   @0054858b setAttribute(0xe,1);@0054859x setFocusPolicy(0xb);
//   @0054859x FUN_0054842a(this)(子件装配,见下)+ FUN_0054813e(this)(cited)。
BreadCrumbFace::BreadCrumbFace(QWidget *parent)
	: QWidget(parent, Qt::WindowFlags(0)) // @00548546
{
	setAttribute(static_cast<Qt::WidgetAttribute>(0xe), true); // @0054858b
	setFocusPolicy(Qt::StrongFocus); // 0xb @0054859x
	// FUN_0054842a(258B)子件装配:
	//   edit = operator_new(0xd8)+FUN_0054e188(edit 类未建模,cited);
	//   tr(0xc899e0)→ FUN_0058dac2(edit,文本);s_CompleterButton_58dad4(
	//   edit,1,1);setFocusProxy(edit);QHBoxLayout(+ 边距/间距 Ghidra 折叠)
	//   → addWidget(edit) → setLayout。因 edit 类未建模,本波仅落布局空壳:
	if (m_edit30 != nullptr) {
		auto *box = new QHBoxLayout(); // 语料 QHBoxLayout(0x20)
		box->addWidget(m_edit30);
		setLayout(box);
		setFocusProxy(m_edit30);
	}
	// FUN_0054813e(748B)接线腿 — cited(体未转写)。
}

// FUN_00548630(55B,0017.c:16344)真身:
//   FUN_0054d22a(*(this+0x30), flags)(编辑件启用/只读面,cited);
//   flag != 0 → QWidget::setFocus(edit, 7 = MenuBarFocusReason)。
void BreadCrumbFace::setCrumbsActive(bool active)
{
	if (m_edit30 == nullptr)
		return;
	if (m_crumb30 != nullptr)
		m_crumb30->setActive(active); // FUN_0054d22a @00548630
	if (active)
		m_edit30->setFocus(Qt::MenuBarFocusReason); // 7 @0054864x
}

// ───────── 元接口补录(2026-11-16,出处:QMetaObject 0x0119a540)─────────
// methods=**8** / **signals=5**:
//   #0 buttonClicked   #1 buttonHovered   #2 committed
//   #3 completerRequested   #4 textEdited
//   #5 showKitButton(重载 1)  #6 showKitButton(重载 2)  #7 showMenu
// ⇒ 面包屑同时是**输入框**(textEdited / committed / completerRequested)
//   和**按钮条**(buttonClicked / buttonHovered / showMenu)。
//   这解释了它与 BreadButton(单个按钮)分成两个类。
//
// 分发 h8f82a6 0x008f82a6(**305B**);metacast 0x008f83d8 /**metacall 0x008f841a**(93B)。
// metaObject 0x008f8170(24B)。
