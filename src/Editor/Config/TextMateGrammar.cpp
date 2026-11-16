// 出处:0x009d5bac(1417B,tmgrammar_parse_scope 真身)。

#include "Editor/Config/TextMateGrammar.h"

#include <QRegularExpression>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

namespace {
bool yamlLoadFile(const QString &path, QVariant &out);            // 0x00aee7e0 族 — cited
void initNode(void *node, void *ctx);                             // 0x00a0edd6 — cited
void parseRefs(void *ctx, const QVariant &refs, void *dst);       // 0x009d593e — cited
QString keyOf(const QVariant &entry);                             // 0x00af6670 — cited
// 处理腿(经 std::function 注入,实参: 节点 / 名字 / pattern)
void parsePattern(void *fnState, void *node, const QString &name, const QVariant &pattern); // 0x009dc205 — cited
} // namespace

// 0x009d5bac(1417B)真身。四条结论见头注。
bool textMateParseScope(void *ctx, const QString &path)
{
	QVariant grammar;
	if (!yamlLoadFile(path, grammar))
		return false;

	// ② 两条"反斜杠奇偶"正则(同时编译,成对注入)
	QRegularExpression reDigit(QStringLiteral("(?<!\\\\)\\\\\\d|(?:\\\\\\\\)+\\\\\\d"));
	QRegularExpression reAnchor(QStringLiteral("(?<!\\\\)\\\\G|(?:\\\\\\\\)+\\\\G"));
	(void)reDigit;
	(void)reAnchor;

	// ③ 语法节点 0x88 字节
	auto *const node = static_cast<char *>(operator new(0x88));
	initNode(node, ctx);

	// ④ 节点名 = 文件名主干(分隔符用正则,兼容 / 与 \)
	const int dirIdx = path.lastIndexOf(QRegularExpression(QStringLiteral("[/\\\\]")));
	const int dotIdx = path.lastIndexOf(QLatin1Char('.'));
	const QString stem =
	    path.mid(dirIdx + 1, (dotIdx > dirIdx) ? dotIdx - dirIdx - 1 : QString::npos);
	*reinterpret_cast<QString *>(node + 0x20) = stem;

	const QVariantMap root = grammar.toMap();

	// ⑤ refs
	parseRefs(ctx, root.value(QStringLiteral("refs")), node + 0x78);

	// ⑥ scopeName → 节点首字段
	const QString scopeName = root.value(QStringLiteral("scopeName")).toString();
	*reinterpret_cast<QString *>(node) = scopeName;

	// ⑦ 顶层 patterns:伪装成 {"name": scopeName, "patterns": …}
	parsePattern(nullptr, node, scopeName, root.value(QStringLiteral("patterns")));

	// ⑧ repository:逐项走同一条处理腿
	const QVariantMap repository = root.value(QStringLiteral("repository")).toMap();
	for (auto it = repository.constBegin(); it != repository.constEnd(); ++it)
		parsePattern(nullptr, node, keyOf(it.value()), it.value());
	return true;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
bool yamlLoadFile(const QString &, QVariant &) { return false; }        // 0x00aee7e0 族 — cited
void initNode(void *, void *) { }                                        // 0x00a0edd6 — cited
void parseRefs(void *, const QVariant &, void *) { }                     // 0x009d593e — cited
QString keyOf(const QVariant &) { return QString(); }                    // 0x00af6670 — cited
void parsePattern(void *, void *, const QString &, const QVariant &) { } // 0x009dc205 — cited
} // namespace
