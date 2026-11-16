#pragma once

#include <QList>
#include <QString>

namespace Lang {

// Outline — 大纲(符号表)数据模型,**多容器布局**。
//
// 出处:0x00a1054a(968B,语料名 `scanner_freeEntries`)。
// **类别由 vtable 反查确认**:`PTR_scanner_freeEntries_011ae108` 的
// typeinfo 是 **`N4Lang7OutlineE` = `Lang::Outline`** ——
// 语料名里的 "scanner" 是错的,这是 `Lang::Outline` 的**析构/清空腿**。
// (方法:读 vtable[-1] → typeinfo,再取 typeinfo 的 name。本会话第 2 次
//  靠这条链定类名,前一次是 SlipButtonAction 的 metaObject 复用。)
//
// 布局(dtor 逐段实读,九个槽):
//   +0x18/+0x20 —— 列表 A(begin/end,元素 8 字节指针)
//   +0x30/+0x38 —— 列表 B(begin/end)
//   +0x48       —— 单件指针(operator_delete(_, **0x18**))
//   +0x50       —— 另一个待清指针
//   (+0x08/+0x10/+0x28/+0x40 由基类链负责,不在本函数里)
//
// 列表 B 的**元素是 0x58 字节**,且元素内部还持有两块:
//   · 元素 +0x28 —— 单独 operator_delete
//   · 元素 +0x40 —— 单独 operator_delete
//   · 元素本体 —— operator_delete(elem, **0x58**)
//
// ⇒ 两条可复用事实:
//   1. **`Lang::Outline` 的条目是 0x58 字节**,内含至少两个自有指针
//      (+0x28 / +0x40)。装配大纲树时,这两个位置就是"名字串"与"子节点表"的候选。
//   2. 清理顺序是"先逐元素删内部两块,再删元素,最后删容器本体" ——
//      与 SftpFolder / Tools / Grep 的列表清理同族(元素内部有计件时必须
//      逐层拆,不能直接 delete 元素)。
class OutlineFace {
public:
	OutlineFace();
	~OutlineFace(); // 0x00a1054a

	void freeEntries();

	// 条目(sizeof **0x58**)
	struct Entry {
		void *f28 = nullptr; // +0x28(自有,单独释放)
		void *f40 = nullptr; // +0x40(自有,单独释放)
	};

private:
	QList<Entry *> m_listB;   // +0x30/+0x38
	QList<void *> m_listA;    // +0x18/+0x20
	void *m_f48 = nullptr;    // +0x48(0x18 字节块)
	void *m_f50 = nullptr;    // +0x50
};

} // namespace Lang
