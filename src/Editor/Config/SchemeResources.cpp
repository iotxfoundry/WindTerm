// 出处:0x0080a4de(1055B,自由函数 cfg_loadAppletFiles 真身)。

#include "Editor/Config/SchemeResources.h"

#include <QDir>
#include <QStringList>

#include <mutex>

// 以 loadSchemeResources 为唯一入口的装载互斥(语料:全局 pthread_mutex_t
// DAT_011be720,不是成员)。
static std::mutex &schemeLoadMutex()
{
	static std::mutex m;
	return m;
}

// ── 九个被调方(各有出处,本批只落调用面)────────────────────────────
static void loadLexerFile(SchemeResourceHost *ctx, const QString &file); // 0x009d61d6(476B)
static void parseImport(SchemeResourceHost *ctx, const QString &file);   // cfg_parseImport 0x009d4f56(941B)
static void parseCommands(SchemeResourceHost *ctx, const QString &file); // 0x009d534e(1411B)
static void parseComplete(SchemeResourceHost *ctx, const QString &file); // 0x009d43ee(2636B)
static void parseRegion(SchemeResourceHost *ctx, const QString &file);   // syntax_parseRegion 0x009dcdd6(1572B)
static void parseMarks(SchemeResourceHost *ctx, const QString &file);    // cfg_parseMarksSchema 0x009d1666(891B)
static void parseOutline(SchemeResourceHost *ctx, const QString &file);  // 0x009de1ce(3759B)
static void parsePairs(SchemeResourceHost *ctx, const QString &file);    // 0x009d7e6e(797B)
static void parseTools(SchemeResourceHost *ctx, const QString &file);    // 0x009d0860(19B)
static void parseIndentScheme(SchemeResourceHost *ctx, const QString &file); // syntax_parseScheme 0x009d3436(1732B)
static void parseSnippets(SchemeResourceHost *ctx, const QString &file);     // 0x009d1a4a

// 两个装载入口共用的主干:`dir.absolutePath() + '/' + dir.dirName()`
// ⇒ "<dir>/<name>",后接 ".ext" 即 "<dir>/<name>.<ext>"。
static QString schemeBasePath(const QString &dirPath)
{
	const QDir dir(dirPath);
	return dir.absolutePath() + QLatin1Char('/') + dir.dirName();
}

// 0x0080a4de(1055B)真身。逐句与四条结构性结论见头注。
bool loadSchemeResources(SchemeResourceHost *ctx)
{
	std::lock_guard<std::mutex> guard(schemeLoadMutex());

	if (ctx == nullptr || ctx->loaded) // +0x51 已装载门
		return false;

	const QDir dir(QString::fromUtf8(ctx->path.c_str()));
	// base = 目录绝对路径 + '/' + 目录名 ⇒ "<dir>/<name>" 主干
	const QString base = schemeBasePath(QString::fromUtf8(ctx->path.c_str()));

	// ① 唯一通配装载:filters 语料为 0xffffffff(全位)
	const QStringList lexers = dir.entryList(
	    QStringList() << QStringLiteral("*.lexer"), QDir::Filters(0xffffffff));
	for (const QString &f : lexers)
		loadLexerFile(ctx, dir.absoluteFilePath(f));

	// ②~⑨ 八条后缀硬编码,顺序固定
	parseImport(ctx, base + QStringLiteral(".appletbar"));
	parseCommands(ctx, base + QStringLiteral(".command"));
	parseComplete(ctx, base + QStringLiteral(".complete"));
	parseRegion(ctx, base + QStringLiteral(".fold"));
	parseMarks(ctx, base + QStringLiteral(".mark"));
	parseOutline(ctx, base + QStringLiteral(".outline"));
	parsePairs(ctx, base + QStringLiteral(".pair"));
	parseTools(ctx, base + QStringLiteral(".tools"));

	ctx->loaded = true; // 失败也置位 ⇒ 不重试
	return true;
}

// 0x005dfc2c(2122B)真身:编辑器侧装载入口。顺序与清单见头注。
bool loadLexerResources(SchemeResourceHost *ctx)
{
	std::lock_guard<std::mutex> guard(schemeLoadMutex());

	if (ctx == nullptr || ctx->loaded) // 与另一入口**共用**同一 +0x51 门
		return false;

	const QDir dir(QString::fromUtf8(ctx->path.c_str()));
	const QString base = schemeBasePath(QString::fromUtf8(ctx->path.c_str()));

	// ① *.lexer 通配(filters = 0xffffffff,与另一入口同值)
	const QStringList lexers = dir.entryList(
	    QStringList() << QStringLiteral("*.lexer"), QDir::Filters(0xffffffff));
	for (const QString &f : lexers)
		loadLexerFile(ctx, dir.absoluteFilePath(f));

	// ②~⑨ 八条后缀,顺序固定
	parseComplete(ctx, base + QStringLiteral(".complete"));
	parseRegion(ctx, base + QStringLiteral(".fold"));
	parseIndentScheme(ctx, base + QStringLiteral(".indent")); // 本入口独有
	parseMarks(ctx, base + QStringLiteral(".mark"));
	parseOutline(ctx, base + QStringLiteral(".outline"));
	parsePairs(ctx, base + QStringLiteral(".pair"));
	parseSnippets(ctx, base + QStringLiteral(".snippet")); // 本入口独有
	parseTools(ctx, base + QStringLiteral(".tools"));

	ctx->loaded = true; // 失败也置位 ⇒ 不重试
	return true;
}

// ── cited 空实现 ────────────────────────────────────────────────────
static void loadLexerFile(SchemeResourceHost *, const QString &) { }  // 0x009d61d6 — cited
static void parseImport(SchemeResourceHost *, const QString &) { }    // 0x009d4f56 — cited
static void parseCommands(SchemeResourceHost *, const QString &) { }  // 0x009d534e — cited
static void parseComplete(SchemeResourceHost *, const QString &) { }  // 0x009d43ee — cited
static void parseRegion(SchemeResourceHost *, const QString &) { }    // 0x009dcdd6 — cited
static void parseMarks(SchemeResourceHost *, const QString &) { }     // 0x009d1666 — cited
static void parseOutline(SchemeResourceHost *, const QString &) { }   // 0x009de1ce — cited
static void parsePairs(SchemeResourceHost *, const QString &) { }     // 0x009d7e6e — cited
static void parseTools(SchemeResourceHost *, const QString &) { }     // 0x009d0860 — cited
static void parseIndentScheme(SchemeResourceHost *, const QString &) { } // 0x009d3436 — cited
static void parseSnippets(SchemeResourceHost *, const QString &) { }     // 0x009d1a4a — cited
