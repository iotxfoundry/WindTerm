// 出处:0x00a1054a(Lang::Outline 的清理腿)。

#include "Widgets/Views/LangOutline.h"

namespace Lang {

OutlineFace::OutlineFace() = default;

// 0x00a1054a(968B)真身(结构段):
//   vptr 复位 → 列表 A(+0x18/+0x20)与列表 B(+0x30/+0x38)两段各自遍历;
//   列表 B 每元素:先 operator_delete(+0x28)、operator_delete(+0x40),
//                 再 operator_delete(elem, **0x58**);
//   +0x48 的 0x18 字节块 operator_delete;+0x50 清空;
//   容器本体(+0x30 / +0x18)最后 operator_delete。
// 逐元素内部两块的**具体类型**未复原(只知各自单独释放),故按 void* 留位。
OutlineFace::~OutlineFace()
{
	freeEntries();
}

void OutlineFace::freeEntries()
{
	for (int i = m_listB.size() - 1; i >= 0; --i) {
		Entry *const e = m_listB[i];
		if (e == nullptr)
			continue;
		delete e->f28;
		delete e->f40;
		delete e; // 语料:operator_delete(elem, 0x58)
	}
	m_listB.clear();
	m_listA.clear();
}

} // namespace Lang
