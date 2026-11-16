// CommandHistory.cpp — 命令历史序列化。

#include "Sessions/Core/CommandHistory.h"

#include <QDataStream>
#include <QIODevice>

// 出处:0x0078e196(982B)真身。段序与字段序见头注(三条易踩细节都写在那边)。
QByteArray commandHistorySerialize(const CommandHistoryData &h)
{
	QByteArray out;
	QDataStream s(&out, QIODevice::WriteOnly);

	// 头部
	s << qint32(-0x461819da); // magic;uint32 即 0xB9E7E626
	s << h.name.toUtf8();
	s << qint32(h.ints.size());

	// ① 整数表:每项只写 1 个 int
	for (const int v : h.ints)
		s << qint32(v);

	// ② 四个标量(**顺序固定**:0x18+4 → 0x28+0x14 → 0x20+0x14 → +0x0c)
	s << qint32(h.scalar18);
	s << qint32(h.scalar28);
	s << qint32(h.scalar20);
	s << qint32(h.scalar0c);

	// ③ 条目表:序号 → 串 → 四个 int(**0x14 在 0x10 之前**)
	for (int i = 0; i < h.entries.size(); ++i) {
		const CommandHistoryData::Entry &e = h.entries.at(i);
		s << qint32(i);
		s << e.text.toUtf8();
		s << qint32(e.f08);
		s << qint32(e.f0c);
		s << qint32(e.f14); // 先 0x14
		s << qint32(e.f10); // 后 0x10
	}

	// ④ 尾表:键 → **两个 int16**
	for (const CommandHistoryData::Tail &t : h.tails) {
		s << t.key.toUtf8();
		s << qint16(t.f18);
		s << qint16(t.f1a);
	}
	return out;
}
