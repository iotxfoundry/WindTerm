// 出处:0x009d3436(1732B,syntax_parseScheme 真身)。

#include "Editor/Config/SyntaxScheme.h"

#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

#include <vector>

// 承载 `.indent` 方案的宿主(字段只有 +0x0f8 在本函数里被用到)。
struct SyntaxSchemeHost {
	void *f8 = nullptr; // +0x0f8 → 当前 scheme node(0x78 字节)
};

namespace {

// ── 被调方(各有出处,本批只落调用面,均 cited)────────────────────
bool yamlLoadFile(const QString &path, QVariant &out);                   // 0x00aee7e0 族
void parseMasks(SyntaxSchemeHost *ctx, const QVariant &value, int kind); // 0x009d2b46
void *schemeKeywords(SyntaxSchemeHost *ctx, const QVariant &scope,
                     const std::string &key);                            // 0x009d1ff6
QString decodeEscapes(const QVariant &v);                                // 0x00af06e0
bool isObject(const QVariant &v);                                        // 0x00aef800
void initNode(void *node);                                               // 0x00a0dbb4
void initTrigger(void *node);                                            // 0x00a0d700
void *compilePattern(const QString &pattern, int flags);                  // 0x009d0fb0
void resolveScope(QString *out, SyntaxSchemeHost *ctx, const QVariant &scope); // 0x009d0874
void registerTriggerName(void *table, void *sharedName);                  // 0x009dfa1c

// node 内的两处结构:+0x18 = delimiter 结构指针;+0x38/+0x40/+0x48 = trigger 表;
// +0x58 = 按名登记表;+0x20/+0x28 = 掩码表(供 delimiter.block 匹配)。
struct NodeView {
	char *base;
	void *node() const { return base; }
	char *delimiter() const { return *reinterpret_cast<char **>(base + 0x18); }
	std::vector<void *> &triggerTable() const
	{
		return *reinterpret_cast<std::vector<void *> *>(base + 0x38);
	}
};

} // namespace

// 0x009d3436(1732B)真身。YAML schema 全文见头注。
bool syntaxParseScheme(SyntaxSchemeHost *ctx, const QString &yamlPath)
{
	QVariant yaml;
	if (!yamlLoadFile(yamlPath, yaml))
		return false;

	// 造新 node(0x78 字节)并**整体替换** ctx+0xf8;旧 node 走 vtable[1]
	// (= deleting dtor)释放 ⇒ 重复解析是换代,不是增量合并。
	auto *const fresh = static_cast<char *>(operator new(0x78));
	initNode(fresh);
	void *const old = ctx->f8;
	ctx->f8 = fresh;
	if (old != nullptr)
		(*reinterpret_cast<void (**)(void *)>(*static_cast<void **>(old)))[1](old);

	// ① 六个掩码族 —— 种类号写死(没有 5)
	const QVariantMap root = yaml.toMap();
	parseMasks(ctx, root.value(QStringLiteral("masks")), 1);
	parseMasks(ctx, root.value(QStringLiteral("statements")), 3);
	parseMasks(ctx, root.value(QStringLiteral("streams")), 4);
	parseMasks(ctx, root.value(QStringLiteral("blocks")), 2);
	parseMasks(ctx, root.value(QStringLiteral("branches")), 6);
	parseMasks(ctx, root.value(QStringLiteral("tags")), 7); // 键名 0xceed96 = "tags"

	// ② delimiter(对象;缺失/非对象 → 整段跳过)
	const QVariant delimiterValue = root.value(QStringLiteral("delimiter"));
	if (isObject(delimiterValue)) {
		const QVariantMap delimiter = delimiterValue.toMap();
		const NodeView view { fresh };
		char *const delim = view.delimiter();

		// `delimiter.block`:在 node+0x20..+0x28 的掩码表里找
		//   `(item->type & 0x700000) == 0x200000` 且 名字匹配(0x0098fdec) 的
		//   **第一项**,命中后写 `*delim->f10 = item->type & 0xfffff` 并 break。
		//   ⚠ 该腿的两个子调用(掩码表遍历 / 名字比较)未转写 —— cited。
		(void)delimiter.value(QStringLiteral("block"));

		// `delimiter.statement`(对象)
		const QVariant statementValue = delimiter.value(QStringLiteral("statement"));
		if (isObject(statementValue)) {
			const QVariantMap statement = statementValue.toMap();
			// lineBreak → delim+0x00(经转义解码 0x00af06e0)
			*reinterpret_cast<qulonglong *>(delim) =
			    decodeEscapes(statement.value(QStringLiteral("lineBreak"))).toULongLong();
			// this / next / subline → 关键字查表,分别落 +0x18 / +0x20 / +0x28
			std::string key = "this";
			*reinterpret_cast<void **>(delim + 0x18) =
			    schemeKeywords(ctx, statementValue, key);
			key = "next";
			*reinterpret_cast<void **>(delim + 0x20) =
			    schemeKeywords(ctx, statementValue, key);
			key = "subline";
			*reinterpret_cast<void **>(delim + 0x28) =
			    schemeKeywords(ctx, statementValue, key);
		}
	}

	// ③ triggers:数组,逐项;**单项失败只跳过该项**
	const QVariantList triggers = root.value(QStringLiteral("triggers")).toList();
	for (const QVariant &t : triggers) {
		const QVariantMap item = t.toMap();
		const QString match = item.value(QStringLiteral("match")).toString();
		if (match.isEmpty())
			continue;

		auto *const trig = static_cast<char *>(operator new(0x18));
		initTrigger(trig);
		void *const pattern = compilePattern(match, 0x80a0); // flags 0x80a0
		if (pattern == nullptr) {
			delete trig; // 编译失败 → 丢弃该项
			continue;
		}
		*reinterpret_cast<void **>(trig + 0x10) = pattern;

		QString name;
		resolveScope(&name, ctx, item.value(QStringLiteral("scope")));

		// 项首字段 = append **之前**的表长(= 索引)
		const NodeView view { static_cast<char *>(ctx->f8) };
		std::vector<void *> &table = view.triggerTable();
		*reinterpret_cast<int *>(trig) = static_cast<int>(table.size());
		table.push_back(trig);

		// name 非空 → 造 0x20 字节的共享名并按名登记(+0x58 表)
		void *shared = nullptr;
		if (!name.isEmpty()) {
			shared = new char[0x20];
			*reinterpret_cast<QString *>(shared) = name;
		}
		registerTriggerName(*reinterpret_cast<void **>(view.node() + 0x58), shared);
	}
	return true;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
bool yamlLoadFile(const QString &, QVariant &) { return false; }          // 0x00aee7e0 族 — cited
void parseMasks(SyntaxSchemeHost *, const QVariant &, int) { }            // 0x009d2b46 — cited
void *schemeKeywords(SyntaxSchemeHost *, const QVariant &, const std::string &) { return nullptr; } // 0x009d1ff6 — cited
QString decodeEscapes(const QVariant &) { return QString(); }             // 0x00af06e0 — cited
bool isObject(const QVariant &v) { return v.type() == QVariant::Map; }    // 0x00aef800 — cited
void initNode(void *) { }                                                 // 0x00a0dbb4 — cited
void initTrigger(void *) { }                                              // 0x00a0d700 — cited
void *compilePattern(const QString &, int) { return nullptr; }            // 0x009d0fb0 — cited
void resolveScope(QString *, SyntaxSchemeHost *, const QVariant &) { }    // 0x009d0874 — cited
void registerTriggerName(void *, void *) { }                              // 0x009dfa1c — cited
} // namespace
