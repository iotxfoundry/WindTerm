// 出处:0x0069c3c8 / 0x0069c6b6(两个自由函数真身)。

#include "Widgets/Settings/TriggerCommandConfig.h"

#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

namespace {
bool yamlLoadFile(const QString &path, QVariant &out);   // 0x00aee7e0 族 — cited
bool decodeBool(const QVariant &v);                      // 0x00af06e0 — cited
void insertEntry(void *list, const TriggerCommandEntry &e, bool replace); // 0x0069fcb0/0x0069fcec — cited
bool findEntryByUuid(void *list, const QString &uuid);   // 0x005aa082 — cited
} // namespace

// 0x0069c3c8(697B)真身:**类型名 → 类型码**,注意 7 是空位。
QMap<QString, int> commandTypeCodes()
{
	static const struct {
		const char *name;
		int code;
	} kTable[] = {
		{ "Event: after connection", 1 },
		{ "Event: after disconnection", 2 },
		{ "Event: before connection", 3 },
		{ "Event: before disconnection", 4 },
		{ "Custom link", 5 },
		{ "Custom menu", 6 },
		{ "Highlight text", 8 }, // ← 从 6 直接跳 8(7 空位)
		{ "Play sound", 9 },
		{ "Run command", 10 },
		{ "Send text", 11 },
		{ "Show tooltip", 12 },
	};

	QMap<QString, int> out;
	for (const auto &row : kTable)
		out.insert(QString::fromLatin1(row.name), row.code);
	return out;
}

// 0x0069c6b6(1480B)真身。schema 与三要素门见头注。
bool configParseCommandList(void *ctx, const QString &path, bool replace)
{
	QVariant doc;
	if (!yamlLoadFile(path, doc))
		return false;

	const QVariantList items = doc.toList();
	if (items.size() <= 0)
		return false;

	const QMap<QString, int> codes = commandTypeCodes();

	for (const QVariant &raw : items) {
		const QVariantMap item = raw.toMap();

		// ① 类型名 → 码(查不到 = 0)
		const int code = codes.value(item.value(QStringLiteral("type")).toString(), 0);
		// ②③
		const QString name = item.value(QStringLiteral("name")).toString();
		const QString uuid = item.value(QStringLiteral("uuid")).toString();

		// ④ 三要素门:任一缺失 → 整条丢弃
		if (code == 0 || name.isEmpty() || uuid.isEmpty())
			continue;

		// ⑤ 去重 / 替换
		if (!replace && findEntryByUuid(ctx, uuid))
			continue;

		TriggerCommandEntry e;
		e.type = code;
		e.name = name;
		e.uuid = uuid;
		// ⑥ 键值表
		e.targetSessions = item.value(QStringLiteral("targetSessions")).toMap();
		// ⑦ 列表
		e.targetSystems = item.value(QStringLiteral("targetSystems")).toStringList();
		// ⑧
		e.description = item.value(QStringLiteral("description")).toString();
		// ⑨ settings:原样保留 + 逐值 toBool 抽成 flags
		const QVariantMap settings = item.value(QStringLiteral("settings")).toMap();
		e.settings = settings;
		for (auto it = settings.constBegin(); it != settings.constEnd(); ++it)
			e.settingFlags.insert(it.key(), it.value().toBool());
		// ⑩ enabled(经转义解码)
		e.enabled = decodeBool(item.value(QStringLiteral("enabled")));

		insertEntry(ctx, e, replace); // 入库(ctx+0x28,QList,元素 0x48)
	}
	return true;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
bool yamlLoadFile(const QString &, QVariant &) { return false; }               // 0x00aee7e0 族 — cited
bool decodeBool(const QVariant &v) { return v.toBool(); }                       // 0x00af06e0 — cited
void insertEntry(void *, const TriggerCommandEntry &, bool) { }                  // 0x0069fcb0/0x0069fcec — cited
bool findEntryByUuid(void *, const QString &) { return false; }                  // 0x005aa082 — cited
} // namespace
