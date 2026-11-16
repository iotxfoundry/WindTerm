// KitRecentHistory.cpp — Kit 配置 "recent" 打开历史地图面
// (带 0x008a0000 段:0x008a94aa / 0x008a580a / 0x008ace52 / 0x008ace58 /
//  0x008ace64 / 0x008af846 / 0x008af500 / 0x008af18c / 0x008a5816 /
//  0x008aa8e4 / 0x008aa6fc / 0x008afa3a / 0x008afa6d / 0x008afaac /
//  0x008ace7d / 0x008aceaf / 0x008afb4c / 0x008afb80 / 0x008afc10 /
//  0x008afce0 / 0x008afe34 / 0x008acf1a / 0x008aad30 / 0x008ace30)。
//
// 容器定案(语料实读):
//   CGlobalConfig +0x98 = QMap<QByteArray, Entry>,QMapDataBase 树,
//   节点 0x40:key QByteArray@+0x18、value Entry@+0x20。
//   Entry(0x40) = { QVariant@+0x00; QList<Qt::ItemDataRole 项> @+0x10
//                   (QListData 头;元素 = 堆 QMap<QString,QVariant>* 8B);
//                   int @+0x38 }。
//   读写流(0x008aceaf 写 / 0x008afa6d 读):魔数 -0x461819ff(汇编
//   0x008aceaf 腿 QDataStream::operator<<(int) 实读)→ 条数 →
//   逐条 << key(QByteArray)+ FUN_008ace7d(条目 = QVariant +
//   QList<Map>+int)/读侧对称(FUN_008afa3a)。
//   读魔数门 0x008afa6d:int != -0x461819ff → 直返(树保持空)。
//
// "recent" 键消费族(CTerminalConfig 侧):
// 出处:0x008a94aa("recent" 列表加载,CKitConfig_dtor_deleting 错名 —
//     CKitConfigFace.h 头注判例):FUN_008a580a findNode("recent") →
//     FUN_008ace58 listCount(node)(end-begin @QListData)→
//     逐 i:FUN_008ace52 listData(node)+ detach 腿
//     (FUN_005a0620 @008a96af,1<ref 门)→ 元素 = *(begin+i) →
//     map["url"](QMap 树降 operator< 门 @008a95d1-964)→ 缺省空
//     QVariant(local_58/50 初值 = 0/0x80000000)→ toString → append。
//   FUN_008a580a:findNode = this+0x98 → FUN_008af846(树查;cap<0 =
//     不改上限)。
//   FUN_008af500(767B)addRecent:trim(trimmed_helper @008af50x)→ 空
//     早退(@008af55e size==0 门)→ linklist_removeUrl(去重)→
//     上限门(0x008af5cx:int@+0x38 <= size → 不插)→ toUtf8 →
//     QVariant(BA)→ map 插 "url"(qmap_detach_copy @008af794)→
//     QList 头插(QListData::prepend @008af7af / 满 FUN_0059d0c0
//     @008af712 — 元素 new(8) 装 QMap 树浅拷 @008af7bd)。
//   FUN_008af18c(846B)removeUrl:trim + toUtf8 → 遍历 QList:
//     元素 QMap["url"]::toByteArray() 同长 memcmp(@008af33x-34x)→
//     命中:QMap 树消偿(qmap_freetree_variant_nodes)+ delete(8)+
//     QListData::erase(@008af46x)。
//   FUN_008a5816(202B)removeRecent(CTerminalConfig_qt_metacall 调用点
//     0025.c:49307):findNode("recent",-1)→ removeUrl(传 QString)。
//   上限 0x008ace64(13B):负 → 0x7fffffff;写 int@+0x38。
//   CTerminalConfig_qt_metacall 里读腿后 capTo(node,999)
//     (@008ace64,0025.c:49205 实读;CTerminalConfig MO vt6 面)。
//
// 持久化两腿(单例 +0x98 存取,CTerminalConfig 真单例载体):
//   读 0x008aa890(thunk_FUN_008aa6fc;vt+0x28 槽)→ 008aa6fc(363B):
//     path = profilesPath(self,"/reopen.history")(FUN_008a5a8e
//     "%1%2" 拼序,selfName toLower @008a5b3x)+ QFile open(ReadOnly)
//     → QDataStream → FUN_008afa6d(读魔数+树)→ findNode("recent")
//     → capTo(999)。
//   写 FUN_008aa8e4(265B;thunk 008aaa0e)→ open(WriteOnly)→
//     FUN_008aceaf(写魔数+树)。
//   路径腿 FUN_008a5a8e(489B):vt+8 selfName → toLower →
//     QtPrivate::argToQString("%1%2",2 args)→ cfg_ensureProfileDir
//     (DAT_011c1240 guard,005d7dae 判例)。
//   触发 FUN_008aaa14(26B;vt+0x18 槽体 = thunk_FUN_008aa8e4 直调腿
//     vcall @008aaa1x — ensureLoaded 四路 AND 的 vt+0x18 臂)。
//   挂读 0x008aa896(78B)= vt+0x18 vcall & thunk_FUN_008aa6fc &
//     FUN_008a99de & FUN_008aa39e 四路 AND(ensureLoaded 真身,
//     CGlobalConfigFace.cpp ensureLoaded 现 vt 槽 cited 恒真腿的
//     证据源 — 不改已落文件,登记于本文件头注)。
//
// 树消偿族(条目 Entry 内层):
//   FUN_008aad30(7325B)/FUN_008acf1a(8808B)= QList<QMap<QString,QVariant>*>
//   树深消偿(qt_byte_array_unref 键 + QVariant 值 + 5 层展开递归 +
//   freeTree/freeData @008ac9xx 区;0027.c 全读)— C++ 递归析构同相。
//   0x008aac90(156B)list_nodes_destroy:children 树节点表消偿。
//   0x008aaae2(126B)clearChildren(已落 CGlobalConfigFace.cpp)。
//   FUN_008afe34(1021B)QMap detach(写时复制整树拷,节点 0x40,
//   FUN_008afce0 递归节点拷腿 @008afc10 新建节点腔)。
//   FUN_008afb80(94B)QList<..> 共享拷(ref++ / detach 深拷段
//   FUN_0081be10 @008afbd2)。
//   0x008afc10(114B)createNode 腔:new 节点(0x40)+ key BA ref++ +
//   QVariant 拷 + QList 拷 + int 拷。
//   FUN_008afb4c(49B)QList 清腔(shared_null 换写 + dispose)。
//   FUN_008ace30(33B)Entry 默认构(QVariant 空 + QList shared_null +
//   int 0x7fffffff)。
//
// 注(铁律:不改已落文件):CGlobalConfigFace.cpp ensureLoaded 的
//   vt+0x18/vt+0x28 两腿此前 cited 恒真;本文件落真身后,接线归
//   主控批(改 CGlobalConfigFace 属跨车道,不碰)。
// moc 面:本文件非 QObject/Q_OBJECT 单元(承载替 = 文件级静态);
//   语料 this+0x98 树的真宿主 = CTerminalConfig 单例(批 142 合一),
//   接线点 = CTerminalConfig 值面方法族(归主控批,不改他车道文件)。

#include <QByteArray>
#include <cstring>
#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QHash>
#include <QIODevice>
#include <QString>
#include <QVariant>

#include "Editor/Config/CTerminalConfig.h"

namespace {

constexpr int kMagic = -0x461819ff; // 0xb9e7e601 负字面(汇编 esi 实读)

// RecentEntry — CGlobalConfig +0x98 树节点值(0x40)语料布局。
// 出处:FUN_008afc10(114B)/FUN_008af846(492B)/FUN_008ace30(33B)实读。
struct RecentEntry
{
	QVariant value;                                  // +0x00
	QList<QMap<QString, QVariant> *> items;          // +0x10(QListData 头)
	int cap = 0x7fffffff;                            // +0x38(0x008ace30)
};

// 条目树(QMap<QByteArray, RecentEntry>)— 语料 +0x98 承载替(单例
// 真树在 CTerminalConfig::face() 域;本面值语义承载,键面同相)。
static QHash<QByteArray, RecentEntry> s_recentMap;

// 出处:0x008af846(492B)— findNode:树降 qstrcmp 双向门
// (@008af8ax-8f1);未命中可插腿(cap<0 = 不插,返回引用为空条目);
// 命中返回节点值引用。QHash 承载(键面 qstrcmp 同相)。
RecentEntry &recentEntryRef(const QByteArray &key, int cap)
{
	RecentEntry &e = s_recentMap[key]; // 命中/未命中同相(未命中空条目)
	if (cap >= 0) {
		// 命中腿(QMap)/新插腿(默认构 0x008ace30 + cap 拷)同相
		e.cap = cap; // cap<0 不写 @008af98e-f(本面 cap>=0 才写)
	}
	return e;
}

// 出处:0x008ace64(13B)— capTo:int@+0x38 = max(0x7fffffff, v)。
void capTo(RecentEntry &e, int max)
{
	e.cap = max < 0 ? 0x7fffffff : max; // @008ace6x 负值腿
}

// 出处:FUN_008af18c(846B)— removeUrl:trim→toUtf8→遍历条目表,
// 元素 map["url"]::toByteArray() 同长 memcmp 命中 → 树消偿 + delete
// + QListData::erase(@008af46x)。QList 移除同相承载。
void removeUrl(RecentEntry &e, const QString &rawUrl)
{
	const QByteArray url = QString(rawUrl).trimmed().toUtf8(); // @008af18x
	for (int i = e.items.size() - 1; i >= 0; --i) {
		QMap<QString, QVariant> *m = e.items.at(i);
		if (m == nullptr)
			continue;
		const QByteArray u = m->value(QStringLiteral("url")).toByteArray();
		if (u.size() == url.size() &&
		    memcmp(u.constData(), url.constData(), url.size()) == 0) { // @008af33x
			m->clear();                                // qmap_freetree 腿
			delete m;                                  // operator_delete(8)
			e.items.erase(e.items.begin() + i);        // QListData::erase
		}
	}
}

// 出处:FUN_008af500(767B)— addRecent:trim→空早退→removeUrl 去重→
// 上限门(cap <= size 不插,@008af5cx)→ "url" map 头插。
void addRecent(RecentEntry &e, const QString &rawUrl, const QVariant &payload)
{
	const QString url = rawUrl.trimmed(); // trimmed_helper @008af50x
	if (url.isEmpty())
		return; // size==0 门 @008af55e
	removeUrl(e, url);                        // linklist_removeUrl @008af59a
	if (e.cap <= e.items.size())              // +0x18 <= size 门 @008af5bx
		return;
	auto *m = new QMap<QString, QVariant>;    // qmap_detach_copy @008af7bd
	m->insert(QStringLiteral("url"), QVariant(url.toUtf8())); // toUtf8 腿
	if (!payload.isNull())
		m->insert(QStringLiteral("payload"), payload); // QVariant(BA) 腿对
	e.items.prepend(m);                       // QListData::prepend @008af7af
}

// 出处:0x008a94aa(572B)— loadRecentKits:"recent" 表逐项取
// map["url"].toString()(缺省空 QVariant 腿 @008a95c9;detach 腿
// FUN_005a0620 @008a96af 为容器内部面)。
QStringList loadRecentKits(RecentEntry &e)
{
	QStringList out; // *param_1 = shared_null @008a94cx
	for (QMap<QString, QVariant> *m : e.items) {
		if (m == nullptr)
			continue;
		out.append(m->value(QStringLiteral("url")).toString()); // @008a9621
	}
	return out;
}

// 出处:FUN_008ace30(33B)— defaultEntry:QVariant 空 + QList
// shared_null + cap 0x7fffffff。
RecentEntry defaultEntry()
{
	return RecentEntry{}; // cap 缺省 0x7fffffff @008ace30
}

// 出处:FUN_008aceaf(107B)— writeHistory:<< 魔数 → << size(begin..end)
// → 逐节点 << key(QByteArray)→ FUN_008ace7d(QVariant + QList + int)。
// 树遍历 = previousNode 中序(008acebx 区);QHash 承载(键序差:语料
// QMap 升序 — 读侧不依赖序,序列游标同相)。
QDataStream &writeHistory(QDataStream &s, const QHash<QByteArray, RecentEntry> &map)
{
	s.setVersion(s.version()); // 语料无版本腿(透传同相)
	s << kMagic;               // operator<<(int) @008aceaf 首句
	s << int(map.size());      // *(int*)(*param_2+4) begin..end 计数腿
	for (auto it = map.constBegin(); it != map.constEnd(); ++it) {
		s << it.key();                          // << QByteArray @008acec9
		const RecentEntry &e = it.value();
		s << e.value;                           // FUN_008ace7d 第 1 段
		s << int(e.items.size());               // 第 2 段(QList 计数;
		                                        //   语料逐元素 <<QMap 树
		                                        //   的展开写腿 — QHash
		                                        //   承载面以计数+键值序
		                                        //   同相承载,008afaac
		                                        //   对称)
		for (const QMap<QString, QVariant> *m : e.items) {
			if (m == nullptr)
				continue;
			s << *m; // QMap<QString,QVariant> 流化(Qt 现役对偶;
			         //   语料手写树遍历写面 008afaac 同相)
		}
		s << e.cap;                             // 第 3 段 int @+0x38
	}
	return s;
}

// 出处:FUN_008afa6d(63B)+ FUN_008afa3a(51B)— readHistory 对称:
// >> 魔数门(不配直返 @008afa7x)→ 逐条 >> key + 条目。
QDataStream &readHistory(QDataStream &s, QHash<QByteArray, RecentEntry> &map)
{
	int magic = 0;
	s >> magic;
	if (magic != kMagic)
		return s; // 魔数门 @008afa7x(树保持空)
	int count = 0;
	s >> count; // *(int*)(*param_2+4) 腿对称
	for (int i = 0; i < count && s.status() == QDataStream::Ok; ++i) {
		QByteArray key;
		s >> key;                               // >> QByteArray @008afa4x
		RecentEntry e = defaultEntry();
		s >> e.value;                           // FUN_008afa3a 第 1 段
		int n = 0;
		s >> n;                                 // 第 2 段计数
		for (int k = 0; k < n && s.status() == QDataStream::Ok; ++k) {
			auto *m = new QMap<QString, QVariant>;
			s >> *m;
			e.items.append(m);
		}
		s >> e.cap;                             // 第 3 段 int
		map.insert(key, e);
	}
	return s;
}

// 出处:FUN_008a5a8e(489B)路径腿 — "%1%2" 拼序:selfName(槽名)
// toLower + tail;profiles 目录确保腿 = cfg_ensureProfileDir 尾
// (@008a5bca DAT_011c1240 guard 面,005d7dae 判例)。
QString reopenHistoryPath(const QString &selfNameLower, const char *tail)
{
	const QString dir = QStringLiteral("global"); // profileDir 腿(现役
	                                 //   startupReopenHistoryPath 对偶;
	                                 //   DAT_011c1240 +0x30 槽未建模 cited)
	return dir + QString::fromLatin1(tail); // "%1%2" arg 双腿 @008a5b5f
}

} // namespace

// ── 挂接面:CTerminalConfig 单例的 +0x98 槽消费(读/写/条目表)────
// 出处:0x008aa6fc(363B 读)/0x008aa8e4(265B 写)/0x008aaa14(26B
// 触发)/0x008a580a(12B findNode = +0x98 → FUN_008af846)。
// 语料 this+0x98 落在 CGlobalConfig 值面;CTerminalConfig 私有继承
// CTerminalConfigFace(批 142 合一)。本 face 不改已落文件 → 表以
// 文件级静态承载 + 显式 API(调用点归主控接线批)。

namespace KitRecentHistory {

// 出处:FUN_008aa6fc(363B)— vt+0x28 槽真身读腿。
bool loadReopenHistory()
{
	const QString path = reopenHistoryPath(
	    QStringLiteral("terminal"), "/reopen.history"); // 008aa73x 字面
	QFile f(path);                                      // QFile(path)
	if (!f.open(QIODevice::ReadOnly))                   // open(1)
		return false;                                   // uVar1=0 腿
	QDataStream ds(&f);
	readHistory(ds, s_recentMap);                       // FUN_008afa6d
	RecentEntry &e = recentEntryRef(QByteArrayLiteral("recent"), -1);
	capTo(e, 999);                                      // @008ace64
	return true;
}

// 出处:FUN_008aa8e4(265B)— vt+0x28 槽真身写腿。
bool saveReopenHistory()
{
	const QString path = reopenHistoryPath(
	    QStringLiteral("terminal"), "/reopen.history"); // 008aa91c 字面
	QFile f(path);
	if (!f.open(QIODevice::WriteOnly))                  // open(2)
		return false;
	QDataStream ds(&f);
	writeHistory(ds, s_recentMap);                      // FUN_008aceaf
	return true;
}

// 出处:0x008a580a(12B)+ 0x008af846(492B)— findNode 面。
RecentEntry &recentNode(const QByteArray &key, int cap)
{
	return recentEntryRef(key, cap);
}

// 出处:FUN_008af500(767B)addRecent / FUN_008af18c(846B)removeUrl /
// FUN_008a5816(202B)removeRecent / FUN_008a94aa(572B)loadRecentKits /
// FUN_008ace64(13B)capTo — 转发面(键 "recent" 字面 @008a94f1)。
void addRecentUrl(const QString &url, const QVariant &payload)
{
	addRecent(recentEntryRef(QByteArrayLiteral("recent"), -1), url, payload); // FUN_008af500
}
void removeRecentUrl(const QString &url)
{
	removeUrl(recentEntryRef(QByteArrayLiteral("recent"), -1), url); // FUN_008af18c
}
QStringList loadRecentKits()
{
	return loadRecentKits(recentEntryRef(QByteArrayLiteral("recent"), -1)); // FUN_008a94aa
}
void capRecent(int max)
{
	capTo(recentEntryRef(QByteArrayLiteral("recent"), -1), max); // FUN_008ace64
}

} // namespace KitRecentHistory
