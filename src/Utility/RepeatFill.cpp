// 出处:0x0060527c(147B,buffer_fill_repeat 真身)。

#include "Utility/RepeatFill.h"

namespace {
void appendGrow(RepeatOutBuffer *out, const char *from, const char *to); // cited
} // namespace

// 0x0060527c(147B)真身。快路径与增长回调见头注。
RepeatOutBuffer *repeatFill(RepeatOutBuffer *out, size_t count, const RepeatChunk *chunk)
{
	if (chunk->len == 1) {
		// 快路:逐字节写同一字节
		for (size_t i = 0; i != count; ++i) {
			size_t pos = out->len;
			const size_t next = pos + 1;
			if (out->capacity < next) {
				out->grow(out);           // 内部扩容
				pos = out->len;           // **必须回读**
			}
			out->len = pos + 1;
			out->data[pos] = chunk->data[0];
		}
	} else if (count != 0) {
		// 通用路:整段重复追加
		for (size_t i = 0; i != count; ++i)
			appendGrow(out, chunk->data, chunk->data + chunk->len);
	}
	return out;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void appendGrow(RepeatOutBuffer *, const char *, const char *) { } // cited
} // namespace
