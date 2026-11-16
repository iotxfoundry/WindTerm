// 出处:0x00646088(825B,setting_from_qbytearray 真身)。

#include "Widgets/Settings/SettingRowValue.h"

#include <QList>
#include <QVariant>

namespace {
int parseLocalizedInt(const QByteArray &text, bool *ok); // str_parseInt — cited
} // namespace

// 出处:0x00646088(825B)真身:按目标指针命中,再按 Qt 类型码转换。
bool settingValueFromRow(void *rows, void *target, int typeCode, void *out)
{
	if (rows == nullptr || out == nullptr)
		return false;

	// QList<SettingRowView*>:外层列表在 rows+0x10
	auto *const list = *reinterpret_cast<QList<SettingRowView *> **>(
	    static_cast<char *>(rows) + 0x10);
	if (list == nullptr)
		return false;

	for (SettingRowView *const row : *list) {
		if (row == nullptr || row->target != target)
			continue;

		const QByteArray &text = row->text;
		switch (typeCode) {
		case 1: // Bool
			*static_cast<bool *>(out) = QVariant(QString::fromUtf8(text)).toBool();
			return true;
		case 2: { // Int(本地化解析)
			bool ok = false;
			const int v = parseLocalizedInt(text, &ok);
			*static_cast<int *>(out) = v;
			return ok;
		}
		case 4: // qint64
			*static_cast<qint64 *>(out) = text.toLongLong();
			return true;
		case 5: // quint64
			*static_cast<quint64 *>(out) = text.toULongLong();
			return true;
		case 10: // QString
			*static_cast<QString *>(out) = QString::fromUtf8(text);
			return true;
		case 12: // QByteArray
			*static_cast<QByteArray *>(out) = text;
			return true;
		case 34: // 0x22:取首字节
		case 37: // 0x25:同上
			*static_cast<char *>(out) = text.isEmpty() ? '\0' : text.at(0);
			return true;
		default:
			return false; // 未知类型:不写 out
		}
	}
	return false;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
int parseLocalizedInt(const QByteArray &text, bool *ok) // str_parseInt — cited
{
	return text.toInt(ok);
}
} // namespace
