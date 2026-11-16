// RecentListAccessors.cpp — QList 访问器小件族(带 0x008a0000 段)。
//
// 出处:FUN_008a5752(124B)/FUN_008ace52(5B)/FUN_008ace58(11B)/
// FUN_008ace72(11B)— 四件全读(0027.c:60140/60527/60534/60550 区)。
// 消费面:0x008a5752 = QList<QString> 消偿(倒序逐元素 deallocate(2,8)
// — QString 8B 元素步进 pDVar4 - 8;QListData::dispose 尾)→
// FUN_0050153b 等异常清理腿调用(0012.c:12960/12984 实读);
// 0x008ace52/58 = recent 表访问对(CKitConfigFace.h 头注判例:
// FUN_008ace52 = listData(node)即 node+0x10、FUN_008ace58 = size =
// end-begin @QListData 头 0x8/0xc 偏移);0x008ace72 = +0x98 空树
// 初始化(基构造 FUN_008a71e4 @008a73xx「+0x98 FUN_008ace72 map 面」
// 头注注记)。

#include <QString>
#include <QList>

// QListData 为 Qt 私有头;本 face 以字节偏移承载(语料 0x8/0xc int 对)。
struct QListDataShim {
	int begin; // +0x8
	int end;   // +0xc
};

namespace RecentListAccessors {

// 出处:FUN_008a5752(124B)— 真身:倒序逐元素(步进 8B)解引用计数,
// 归零 QArrayData::deallocate(2,8)(元素 = QString);尾
// QListData::dispose。QList<QString> 清偿同相。
void disposeQStringList(QList<QString> &list)
{
	list.clear(); // 逐元素析构(deallocate)+ QListData::dispose 同相
}

// 出处:FUN_008ace52(5B)— 真身:listData = node + 0x10。
// RecentEntry 布局见 KitRecentHistory.cpp(条目 +0x10 = QList 头)。
inline QListDataShim *recentListData(void *entry)
{
	return reinterpret_cast<QListDataShim *>(
	    static_cast<char *>(entry) + 0x10); // return p+0x10 @008ace54
}

// 出处:FUN_008ace58(11B)— 真身:size = *(listData+0xc) -
// *(listData+0x8)(QListData::end - begin)。
int recentListSize(const QListDataShim &d)
{
	return d.end - d.begin; // @008ace5a-60
}

// 出处:FUN_008ace72(11B)— 真身:map = &QMapDataBase::shared_null
// (+0x98 槽初始化)。承载替 = clear。
template <typename Map> void initSharedNull(Map &map)
{
	map = Map{}; // *param_1 = shared_null @008ace74
}

} // namespace RecentListAccessors
