#pragma once

#include <QByteArray>
#include <QList>
#include <QString>

// CommandHistory — 命令历史的序列化(QDataStream 二进制格式)。
//
// 出处:0x0078e196(982B,自由函数,语料名 `history_serialize`)。
//
// **本函数把"二进制格式"完整说清了** —— 有 magic、有段序、有每段的字段。
// 逐段(全部实读,`operator<<` 的实参逐个核对):
//
//   头部
//     QDataStream s(&out, QIODevice::WriteOnly)
//     s << **-0x461819da**          ← magic/版本号(int32;uint32 即 0xB9E7E626)
//     s << <名称串>.toUtf8()        ← 变长 QByteArray
//     s << list1.size()
//
//   ① 整数表(list1,元素 8 字节、首字段是 int)
//     for (i : list1) s << *(int*)i;      ← **每项只写 1 个 int,步进 8**
//
//   ② 四个标量(顺序固定,不可换):
//     s << *(int*)(h+0x18 + 4)
//     s << *(int*)(h+0x28 + 0x14)
//     s << *(int*)(h+0x20 + 0x14)
//     s << *(int*)(h + 0x0c)
//
//   ③ 条目表(list2,元素 **0x18 字节**):
//     for (idx, e : list2)
//        s << idx;                       ← 序号(int)
//        s << <e 的串>.toUtf8();
//        s << *(int*)(e+0x08)  << *(int*)(e+0x0c)
//          << *(int*)(e+0x14)  << *(int*)(e+0x10)   ← **注意 0x14 在 0x10 之前**
//
//   ④ 尾部表(+0x20 的哈希节点):
//     for (node : hash)
//        s << <node 键>.toUtf8();
//        s << *(**short**)(node+0x18) << *(short*)(node+0x1a);  ← **两个 int16**
//
// ⇒ 三条容易踩的细节:
//   1. `0x14` 写在 `0x10` **之前** —— 不是偏移升序。照升序写就读不回来。
//   2. 尾段是 **short(16 位)** 不是 int —— 与前面清一色 int 不同。
//   3. magic 在反编译里显示成 **负数**(-0x461819da),按 uint32 理解是
//      0xB9E7E626;按 int32 写和按 uint32 写字节相同,但读侧比较要一致。

// list1 / list2 / hash 的具体类型未复原(语料只暴露元素偏移),故此处用
// 三个不透明结构承接,序列化**字节序与字段序**按上面逐条落。
struct CommandHistoryData {
	QString name;                                   // 头段名称串
	QList<int> ints;                                // ① 8 字节元素的首 int
	int scalar18 = 0;                               // ② h+0x18+4
	int scalar28 = 0;                               // ② h+0x28+0x14
	int scalar20 = 0;                               // ② h+0x20+0x14
	int scalar0c = 0;                               // ② h+0x0c
	struct Entry {                                  // ③ 0x18 字节元素
		QString text;
		int f08 = 0, f0c = 0, f10 = 0, f14 = 0;
	};
	QList<Entry> entries;
	struct Tail {                                   // ④ 哈希节点
		QString key;
		qint16 f18 = 0, f1a = 0;
	};
	QList<Tail> tails;
};

QByteArray commandHistorySerialize(const CommandHistoryData &h);
