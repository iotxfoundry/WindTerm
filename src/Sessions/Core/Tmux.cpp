// 出处:ctor FUN_0087842e(2971B)前段真身(余段 0x00878600 后引用档);
// dtor 0x007fd670(6261B)结构登记(铁律 6);QMetaObject 元数据(0x11aa220);
// 分发体 0x00919420 与信号发射器 FUN_00919198/1c0/1f6/22c/262/29e/2da/316 真身
#include "Sessions/Core/Tmux.h"

Tmux::Tmux(void *param2, QObject *parent)
	: QObject(parent)
	, m_p10(param2)
{
	// 语料序(FUN_0087842e 前段,0x0087842e..0x00878600 实读):
	// 写 Tmux_vtable → +0x10 = param_2 → +0x18/+0x20 = 0 → +0x28 字节 = 1 →
	// +0x2c = -1 → +0x34 = 0xffffffff → +0x40 QString shared_null →
	// +0x48..+0x50 清零 → FUN_0087dd5c(+0x50,0) 容器初始化 → +0x58..+0xf0
	// 清零区 → FUN_0087dd5c(+0xa0,0) → +0xf8..+0x140 清零 → +0x100 = 8 →
	// operator_new(0x40) 存 +0xf8 指向的槽 + operator_new(0x200)(屏幕缓冲)。
	// 0x00878600 之后的构造余段(容器填充/初读)未逐句读 —— 引用档。
	m_bufF8 = ::operator new(0x40);
	// 语料:+0x100 = 8(槽数);0x40 数组槽位 (8-1>>1)=3(偏移 24)再存
	// operator_new(0x200) 屏幕缓冲。
	*(reinterpret_cast<void **>(m_bufF8) + 3) = ::operator new(0x200);
}

Tmux::~Tmux() // 0x007fd670(6261B)结构登记
{
	// 语料序:vtable 回写 → +0x28 QMap 族树消偿(5 层内联展开)→
	// +0x10 列表逐项(项含 +0x50 QMap,helper FUN_007fb0e6 9607B)→
	// QRegularExpression 件销毁(0x007f6be6)→ ~QObject() +
	// operator_delete(this,0x250)。容器原生析构承载,余量登记。
}
