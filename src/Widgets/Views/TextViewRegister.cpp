// TextViewRegister.cpp —— 寄存器两腿真身(setRegister/getRegister 对)。
//
//   FUN_005c6fae(408B)setRegister(move,key):
//     ① key.isEmpty() → 返回(空键忽略);
//     ② +0xf8 表 ref>1 → qmap_detach_copy_nodes(CoW);
//     ③ qmap_lower_bound_find(key):命中 → 节点值 QVariant::operator=
//        (旧值析构);未命中 → 红黑树下降 + QMapDataBase::createNode
//        (0x30 节点:key QString@+0x18 引用计数复制,value@+0x20);
//     (textview-impl.md 属性存储同布局 — native QMap 承载同相)
//   FUN_005c6ee6(200B)removeRegister(move):
//     ① 同 CoW detach;
//     ② 循环 qmap_lower_bound_find(key):命中 → 节点值析构 + freeNodeAndRebalance,计数++;未命中 break → 返回删除数。
//   getRegister(0x005c4c0a,86B)真身已在 TextView.h(property 同型)。
//
// 消费点:metacall case 0xb8(184)setRegister / 0x88(136)removeRegister。

#include "Widgets/Views/TextView.h"

#include <QString>
#include <QVariant>

// 0x005c6fae(408B)真身:同键覆盖/插入(空键忽略)。
void TextView::setRegister(const QString &key, const QVariant &value)
{
	if (key.isEmpty())                                // ① @005c6fae
		return;
	// ②/③ CoW + 命中覆盖 / 未命中 createNode — native QMap 同相
	m_properties.insert(key, value);
}

// 0x005c6ee6(200B)真身:同键全删,返回删除数。
int TextView::removeRegister(const QString &key)
{
	int removed = 0;                                  // iVar5 @005c6ee6
	while (m_properties.contains(key)) {              // 循环命中即删
		m_properties.remove(key);                     // freeNodeAndRebalance
		++removed;
	}
	return removed;
}
