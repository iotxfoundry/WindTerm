// 出处:0x007ea84e(805B,palette_parseSchemeLine 真身)。

#include "Widgets/Palette/X11RgbColor.h"

#include <QByteArray>
#include <QColor>
#include <QList>

#include <cmath>

// 出处:0x007ea84e(805B)真身:X11 `rgb:r/g/b` + 命名色回退。
QColorLayout parseX11RgbLine(const QByteArray &line)
{
	QColorLayout out { };
	out.spec = 0;       // Invalid
	out.alpha = 0xFFFF; // 语料初值
	out.red = out.green = out.blue = 0;
	out.pad = 0;

	if (!line.startsWith("rgb:")) {
		// ② 命名色 / #RRGGBB 交给 Qt
		const QColor c(QString::fromLatin1(line));
		// 语料:直接 *param_1 = <QColor>(按 14 字节拷)
		out.spec = c.isValid() ? 1 : 0;
		out.alpha = static_cast<quint16>(c.alpha() * 0x101);
		out.red = static_cast<quint16>(c.red() * 0x101);
		out.green = static_cast<quint16>(c.green() * 0x101);
		out.blue = static_cast<quint16>(c.blue() * 0x101);
		return out;
	}

	// ③ 去掉 "rgb:" 后按 '/' 拆 3 段
	const QByteArray body = line.mid(4);
	const QList<QByteArray> parts = body.split('/');
	if (parts.size() != 3)
		return out; // 段数不对 → 保持无效

	unsigned comp[3] { };
	for (int i = 0; i < 3; ++i) {
		const QByteArray &p = parts.at(i);
		// base = 16^len;c = v*255/(base-1)
		const double base = std::pow(16.0, static_cast<double>(p.size()));
		bool ok = false;
		const int v = p.toInt(&ok, 16);
		if (!ok)
			return out;
		const unsigned c = static_cast<unsigned>((v * 0xff) / static_cast<int>(base - 1.0));
		if (c >= 0x100)
			return out; // ④ 任一越界 → 整条无效
		comp[i] = c;
	}

	// ④ 成功:spec=1、alpha=0xFFFF、各分量 ×0x101
	out.spec = 1;
	out.alpha = 0xFFFF;
	out.red = static_cast<quint16>(comp[0] * 0x101);
	out.green = static_cast<quint16>(comp[1] * 0x101);
	out.blue = static_cast<quint16>(comp[2] * 0x101);
	out.pad = 0;
	return out;
}
