// PaletteColorList.cpp — 调色板颜色串解析。

#include "Widgets/Palette/PaletteColorList.h"

// 0x0094c542(992B)真身。逐句见头注。
// 说明:语料里容器是 shared_ptr<vector<E>> 且出参是 shared_ptr;此处按
//       调用方语义落 QVector<QColor> 出参,shared_ptr 包装属容器实现细节
//       (且其控制块 vtable 被 Ghidra 误标成 DynamicLibraryImpl_vt12,
//        实为 std::_Sp_counted_ptr 模板实例)。
void paletteParseColorList(QVector<QColor> &out, const QString &commaSeparated)
{
	out.clear();

	// ② KeepEmptyParts + CaseSensitive(实参 (0,1) 实读)
	const QStringList parts =
	    commaSeparated.split(QLatin1String(","), Qt::KeepEmptyParts, Qt::CaseSensitive);

	for (const QString &part : parts) {
		QColor c;
		c.setNamedColor(part.trimmed()); // ③
		if (!c.isValid())
			continue;                    // ④ 无效静默丢弃
		out.append(c);
	}
}
