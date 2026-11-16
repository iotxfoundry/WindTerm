// 出处:0x00ae8a10(225B,lexer_pushToken 真身)。

#include "Editor/Engine/LexerTokens.h"

namespace {
void growTokenVector(void *vec, const LexerToken &token); // 0x00aeda80 — cited
} // namespace

// 0x00ae8a10(225B)真身。容量判据与拷贝语义见头注。
void lexerPushToken(void *lexer, const std::string &name, const LexerSpan &span, quint64 extra)
{
	auto *const vec = reinterpret_cast<std::vector<LexerToken> *>(
	    static_cast<char *>(lexer) + 0x50);

	LexerToken token;
	token.f0 = span.f0; // span[0]
	token.f1 = span.f1; // span[1]
	token.f2 = span.f2; // span[2]
	token.name = name;  // 按值拷贝
	token.extra = extra;

	// 语料判据:end == capEnd − 0x28(只剩一个槽位才扩容)
	if (vec->size() == vec->capacity() - 1 && vec->capacity() != 0)
		growTokenVector(vec, token);
	else
		vec->push_back(token);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void growTokenVector(void *v, const LexerToken &t)
{
	static_cast<std::vector<LexerToken> *>(v)->push_back(t); // 0x00aeda80 — cited
}
} // namespace
