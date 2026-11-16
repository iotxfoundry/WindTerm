// TextViewTermOps.cpp —— TextView 三元组/选项列表命令装配真身四件。
// 公共形态:QList<QVariant> 堆装(qlist_variant_append_heap)→
// QVariant(list)或 QVariant(qlist 指针)→ sendEditor(cmd,a,b)。
//
//   FUN_005c5346(552B,cmd 0x756d)/FUN_005c55b6(552B,cmd 0x756e):
//     list = [from,to,style,termStruct] — termStruct 用 std::string
//     自定义 metatype("std::string" 归一化类型 0xc8b330 实读;惰性注册
//     QMetaType::registerNormalizedType("std::string",dtor 0x005ca156,
//     clone 0x005ca6cb,sizeof 8,flags 0x103,0),句柄 DAT_011c1220)。
//   FUN_005c5022(323B,cmd 0x7552):
//     list = [pos,len,flags(bytes 0x7552 参3),bytearray(type=0xc 常量)]。
//   FUN_005c51aa(335B,cmd 0x757e indexOf):
//     list = [pattern,p1,p2,p3,p4](5 参 moc 记录;返回 toList)。
//
// ⚠ 终值消费在引擎 0x756d/0x756e(00925c02 行操作)/0x7552(30034)/
//   0x757e(indexOf)侧;此处只落装配腿。

#include "Widgets/Views/TextView.h"

#include <QByteArray>
#include <QList>
#include <string>
#include <QMetaType>
#include <QVariant>

namespace {

// 语料惰性注册(DAT_011c1220 句柄;两处同型,共享句柄)— 0x005c5493/c55b6
// normalizedType("std::string") — 串 0xc8b330 实读(0x005c5489 lea)。
int termTypeHandle()   // DAT_011c1220
{
	static const int handle = [] {
		// 语料:QMetaType::registerNormalizedType(normalizedType("std::string"),
		//   dtor 0x005ca156, clone 0x005ca6cb, sizeof 8, flags 0x103, 0)
		// — Qt5 std::string 已有内建元型,同 id 同型。
		return int(QMetaType::fromType<std::string>().id());
	}();
	return handle;
}

QVariant packList(const QList<QVariant> &items)
{
	return QVariant(items); // qlist_variant_append_heap 等价
}

} // namespace

// 0x005c5346(552B):[from,to,style,term(std::string)] → 0x756d(WT 30061)
void textViewTermOpA(TextView &view, qint64 from, qint64 to, int style,
                     const QVariant &term)
{
	const int tid = termTypeHandle(); // 惰性注册(DAT_011c1220)
	// 语料第 4 元 = QVariant(metatypeId, param_6, 0)(0x005c5439 句柄构造)
	const QVariant termVar = QVariant(int(tid), term.constData());
	const QVariant payload = packList({ QVariant(from), QVariant(to),
	                                    QVariant(style), termVar });
	QVariant result;
	view.sendEditor(result, 0x756d, payload, QVariant()); // @005c5444
}

// 0x005c55b6(552B):同型,cmd 0x756e(WT 30062)
void textViewTermOpB(TextView &view, qint64 from, qint64 to, int style,
                     const QVariant &term)
{
	const int tid = termTypeHandle();
	const QVariant termVar = QVariant(int(tid), term.constData());
	const QVariant payload = packList({ QVariant(from), QVariant(to),
	                                    QVariant(style), termVar });
	QVariant result;
	view.sendEditor(result, 0x756e, payload, QVariant()); // @005c56b4
}

// 0x005c5022(323B):[pos,len,flags,bytes(type=0xc)] → 0x7552(WT 30034)
void textViewWriteBytes(TextView &view, qint64 pos, qint64 len, int flags,
                        const QVariant &bytes)
{
	const QVariant payload = packList({ QVariant(pos), QVariant(len),
	                                    QVariant(flags),
	                                    bytes }); // QVariant(0xc,p,0)=QByteArray 元型构造(0x005c50e0)
	QVariant result;
	view.sendEditor(result, 0x7552, payload, QVariant()); // @005c5114
}

// 0x005c51aa(335B):[p1..p5] → 0x757e(WT 30078 indexOf)→ 结果 toList
QVariantList textViewIndexOf(TextView &view, const QVariant &p1,
                             const QVariant &p2, const QVariant &p3,
                             const QVariant &p4, const QVariant &p5)
{
	const QVariant payload = packList({ p1, p2, p3, p4, p5 });
	QVariant result;
	view.sendEditor(result, 0x757e, payload, QVariant()); // @005c529a
	return result.toList();
}
