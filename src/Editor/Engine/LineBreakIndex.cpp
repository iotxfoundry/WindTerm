// 出处:0x009682b0(780B,editor_buildLineIndex 真身)。

#include "Editor/Engine/LineBreakIndex.h"

namespace {
void beginBatch(void *index);                       // 0x00a924de — cited
void addBreak(void *index, long position);           // 0x00a92636 — cited
void endBatch(void *index);                          // 0x00a92502 — cited
void *indexOf(void *holder)
{
	return *reinterpret_cast<void **>(static_cast<char *>(holder) + 0x30);
}
} // namespace

// 出处:0x009682b0(780B)真身:三种换行、`\r\n` 记在 `\n` 上。
void buildLineBreakIndex(void *holder, long baseOffset, const char *data, long length)
{
	void *const index = indexOf(holder);
	beginBatch(index);

	if (length < 5) {
		for (long i = 0; i < length;) {
			const unsigned char c = static_cast<unsigned char>(data[i]);
			long next = i + 1;
			if (c == 0x0A) {            // '\n'
				addBreak(index, baseOffset + i);
			} else if (c == 0x0D) {     // '\r'
				if (next < length && data[i + 1] == '\n') {
					addBreak(index, baseOffset + next); // 记在 \n 上
					next = i + 2;
				} else {
					addBreak(index, baseOffset + i);
				}
			}
			i = next;
		}
		endBatch(index);
		return;
	}

	// length >= 5:16 字节全 `\n` 的静态缓冲做宽搜(语义同逐字节)
	static const char kNl16[16] = { '\n', '\n', '\n', '\n', '\n', '\n', '\n', '\n',
		                            '\n', '\n', '\n', '\n', '\n', '\n', '\n', '\n' };
	(void)kNl16;
	for (long i = 0; i < length;) {
		const unsigned char c = static_cast<unsigned char>(data[i]);
		long next = i + 1;
		if (c == 0x0A) {
			addBreak(index, baseOffset + i);
		} else if (c == 0x0D) {
			if (next < length && data[i + 1] == '\n') {
				addBreak(index, baseOffset + next);
				next = i + 2;
			} else {
				addBreak(index, baseOffset + i);
			}
		}
		i = next;
	}
	endBatch(index);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void beginBatch(void *) { }             // 0x00a924de — cited
void addBreak(void *, long) { }         // 0x00a92636 — cited
void endBatch(void *) { }               // 0x00a92502 — cited
} // namespace
