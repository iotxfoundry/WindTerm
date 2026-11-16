// 出处:0x00a84ade(1556B,xpr_compileStr 真身:特征扫描 + 选项位翻译)。

#include "Utility/RegexFeatures.h"

#include <QRegularExpression>

// 输出结构:字节 0 = 特征位;+4/+8 = 两个 int;+0x18 = 指针结果。
struct RegexCompileResult {
	quint8 features = 0;
	quint8 pad[3] { };
	qint32 f4 = 0;
	qint32 f8 = 0;
	qint32 pad2 = 0;
	void *f18 = nullptr;
};

namespace {

// 两个"引擎变体"地址(.data.rel.ro;真实类名未复原)
void *const kEngineA = reinterpret_cast<void *>(0x011bf020);
void *const kEngineB = reinterpret_cast<void *>(0x011bf0e0);
void *const kCharsetId = reinterpret_cast<void *>(0x011befa0);

// ── 被调方(各有出处,本段只落调用面)────────────────────────────────
bool searchPattern(const std::string &text, const char *regex, int a, int b); // 0x00a85960 — cited
void compileEngine(void *out, const std::string &pattern, int a, int b, unsigned bits,
                   unsigned extra);                                            // 0x00a81c4a — cited
bool compileOk(void *out);                                                     // 0x00a81584 — cited
void *compileResultPtr(void *out);                                             // 0x00a815ec — cited
void compileFree(void *out);                                                   // 0x00a81926 — cited

// 慢路:把 `\\` 合并成 `\`
std::string collapseEscapedBackslashes(const std::string &s)
{
	std::string out;
	out.reserve(s.size());
	for (size_t i = 0; i < s.size(); ++i) {
		if (s[i] == '\\' && i + 1 < s.size() && s[i + 1] == '\\') {
			out.push_back('\\');
			++i; // 吃掉第二个反斜杠
		} else {
			out.push_back(s[i]);
		}
	}
	return out;
}

bool contains(const std::string &s, const char *token)
{
	return s.find(token) != std::string::npos;
}

} // namespace

// 0x00a84ade(1556B)真身。特征位与选项位表见头注。
void regexFeaturesScan(RegexCompileResult *out, const std::string &pattern, int opts,
                       void *engine, void *charset)
{
	if (engine == kEngineA || engine == kEngineB) {
		// 选项位翻译
		unsigned bits;
		if (charset == kCharsetId) {
			bits = 0x2000000;
		} else {
			bits = 0;
			if (opts & 0x0020)
				bits |= 0x00004;
			if (opts & 0x0080)
				bits |= 0x02000;
			if (opts & 0x0004)
				bits |= 0x00020;
			if ((opts & 0x0008) == 0) // **取反**
				bits |= 0x00400;
			if (engine == kEngineB)
				bits |= 0x20000;
		}
		if (opts & 0x0001)
			bits |= 0x00008;
		const unsigned extra = (opts & 0x10000) ? 4u : 0u;
		if (engine == kEngineB)
			bits |= 0x80000;

		char compiled[0x28] { };
		compileEngine(compiled, pattern, 1, 1, bits, extra);
		if (compileOk(compiled)) {
			// 低 5 位 = 编译结果 bits1..5
			out->features = static_cast<quint8>(out->features & 0xe0);
			out->f4 = 0;  // 语料:*(int*)(+4) = local_44
			out->f8 = 0;  // 语料:*(int*)(+8) = local_40
			out->f18 = compileResultPtr(compiled);
		}
		compileFree(compiled);
		return;
	}

	// 慢路:先合并 `\\` → `\`,再在标准化结果上找特征 token
	const std::string normalized = collapseEscapedBackslashes(pattern);

	if (searchPattern(normalized, "\\\\(\\\\?<\\w+>\\\\)", 0, 0)) // 原文如此
		out->features |= 0x01;
	if (searchPattern(normalized, "\\\\([rnR]|x0[aAdD])", 0, 0))
		out->features |= 0x02;

	if (contains(normalized, "\\A") || contains(normalized, "\\B"))
		out->features |= 0x04;
	if (contains(normalized, "\\G") || contains(normalized, "\\Z"))
		out->features |= 0x08;
	if (contains(normalized, "\\K"))
		out->features |= 0x10;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
bool searchPattern(const std::string &text, const char *regex, int, int)
{
	return QRegularExpression(QString::fromUtf8(regex))
	    .match(QString::fromStdString(text))
	    .hasMatch(); // 0x00a85960 — cited(此处以 QRegularExpression 承接)
}
void compileEngine(void *, const std::string &, int, int, unsigned, unsigned) { } // 0x00a81c4a — cited
bool compileOk(void *) { return false; }                                          // 0x00a81584 — cited
void *compileResultPtr(void *) { return nullptr; }                                // 0x00a815ec — cited
void compileFree(void *) { }                                                      // 0x00a81926 — cited
} // namespace
