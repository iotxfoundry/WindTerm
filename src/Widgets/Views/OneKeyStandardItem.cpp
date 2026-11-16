// 出处:0x006bdebc(191B,oneKeyMakeItem 真身)。

#include "Widgets/Views/OneKeyStandardItem.h"

#include <QStandardItem>

// 0x006bdebc(191B)真身。
QStandardItem *oneKeyMakeItem(const QIcon &icon, const QString &text,
                              const QString &uuid, bool selectable)
{
	auto *item = new QStandardItem(icon, text);          // @006bdeeb
	Qt::ItemFlags flags = item->flags();
	flags.setFlag(Qt::ItemIsSelectable, selectable);     // @006bdff1(flags|=/&=~2)
	item->setData(text, 3);                              // @006be023(vtable setData 角色 3)
	item->setData(uuid, 0x100);                          // @006be04b(角色 0x100 = UUID)
	item->setFlags(flags);                               // @006be061
	return item;
}
