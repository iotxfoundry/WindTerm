// 出处:0x005aa330(833B,tabbar_detachTab 真身)。

#include "Widgets/Bars/TabEntryCopy.h"

#include <QIcon>
#include <QString>
#include <QVariant>

// 标签项(0xa0 字节)。只落语料直接访问到的字段,其余留填充。
struct TabEntryLayout {
	quint8 f00 = 0;      // +0x00
	quint8 f01 = 0;      // +0x01
	quint8 pad1[2] { };
	qint32 f04 = 0;      // +0x04
	QString s08;         // +0x08
	QString s10;         // +0x10
	QString s18;         // +0x18
	QIcon icon20;        // +0x20
	quint8 pad2[0x40] { };
	QVariant var68;      // +0x68
	quint8 pad3[0x1c] { };
	qint32 f8c = 0;      // +0x8c
	void *f90 = nullptr; // +0x90 引用计数对象
	void *f98 = nullptr; // +0x98 多态子对象
};

// 0x005aa330(833B)真身:逐项 new + 拷贝,再释放旧表。
void detachTabEntries(QList<TabEntryLayout *> &entries)
{
	QList<TabEntryLayout *> fresh;
	fresh.reserve(entries.size());
	for (TabEntryLayout *const src : entries) {
		if (src == nullptr) {
			fresh.append(nullptr);
			continue;
		}
		auto *const dst = new TabEntryLayout(); // 0xa0
		dst->f00 = src->f00;
		dst->f01 = src->f01;
		dst->f04 = src->f04;
		dst->s08 = src->s08;   // 引用计数 +1
		dst->s10 = src->s10;
		dst->s18 = src->s18;
		dst->icon20 = src->icon20;
		dst->var68 = src->var68;
		dst->f8c = src->f8c;
		dst->f90 = src->f90;   // 引用计数 +1(语料手工加)
		dst->f98 = src->f98;   // 多态子对象(语料只拷指针)
		fresh.append(dst);
	}
	entries.swap(fresh); // QListData::detach + 换表
	// 旧表在 swap 后随 fresh 析构释放(cited:QListData::dispose)
}
