// 出处:0x00a248f4(770B,editor_checkAutoFormat 真身)。

#include "Editor/Engine/AutoFormatCheck.h"

#include <QByteArray>

namespace {
void   editorSelMake(void *sel, void *ed, const char *action, int a, int kind); // 0x00963aa0 — cited
bool   precondition(void *lineIndex, qint64 v);        // 0x00930ec0 — cited
qint64 selectionCount(void *view);                     // 0x00975682 — cited
void  *textRange(void *view, qint64 i, int mode);      // scintilla_get_text_range — cited
qint64 rangeBegin(void *range);                        // 0x0096bfe0 — cited
qint64 rangeEnd(void *range);                          // 0x0096bfea — cited
qint64 lineOf(void *lineIndex, qint64 pos);             // 0x0092522a — cited
qint64 lineStart(void *lineIndex, qint64 line);         // 0x00925200 — cited
qint64 lineEnd(void *lineIndex, qint64 line);           // 0x0092520c — cited
qint64 styleOfLine(void *lineIndex, qint64 line, int base); // 0x0092d7d6 — cited
bool   hasMarkAt(void *lineIndex, qint64 pos);          // 0x0092d76e — cited
qint64 markOf(void *lineIndex, qint64 line);            // 0x00928404 — cited
void  *rangeNodeA(void *range);                        // 0x0096bfc8 — cited
void  *rangeNodeB(void *range);                        // 0x0096bfce — cited
bool   posCmp(void *node, const void *other);           // editor_posCmp — cited
void   runNodeInit(void *out, qint64 a, qint64 b, qint64 c); // cited
void   runNodeDispose(void *node);                      // 0x0096bb02 — cited
constexpr int kStyleBase = 200;                         // 语料硬编码
} // namespace

// 出处:0x00a248f4(770B)真身:动作名 "Auto Format"、常量 (0,2)、魔数 200。
void checkAutoFormat(void *ed)
{
	auto *const base = static_cast<char *>(ed);
	void *const lineIndex = *reinterpret_cast<void **>(base + 0x1098);
	if (!precondition(lineIndex, -1))
		return;

	char sel[0x10] { };
	editorSelMake(sel, ed, "Auto Format", 0, 2); // 第 4 实参是 0(不是 0xc)

	void *const view = *reinterpret_cast<void **>(base + 0x1038);
	const qint64 n = selectionCount(view);
	for (qint64 i = 0; i < n; ++i) {
		void *const range = textRange(view, i, 0);
		if (range == nullptr)
			continue;
		const qint64 from = lineOf(lineIndex, rangeBegin(range));
		const qint64 to = lineOf(lineIndex, rangeEnd(range));

		if (from == to) {
			const qint64 ls = lineStart(lineIndex, from);
			const qint64 le = lineEnd(lineIndex, from);
			if (ls == le) { // 空行 → 补样式
				const qint64 style = styleOfLine(lineIndex, from, kStyleBase);
				qint64 node[3] { };
				runNodeInit(node, ls, style, 0);
				if (void *const a = rangeNodeA(range)) {
					auto *const dst = static_cast<qint64 *>(a);
					dst[0] = node[0];
					dst[1] = node[1];
					dst[2] = node[2];
				}
				if (void *const b = rangeNodeB(range)) {
					auto *const dst = static_cast<qint64 *>(b);
					dst[0] = node[0];
					dst[1] = node[1];
					dst[2] = node[2];
				}
				runNodeDispose(node);
			}
		} else if (hasMarkAt(lineIndex, rangeBegin(range))) {
			// 跨行 → 保证首行标记存在(不改文本)
			qint64 node[3] { };
			runNodeInit(node, markOf(lineIndex, from), 0, 0);
			if (posCmp(rangeNodeA(range), node)) {
				if (void *const a = rangeNodeA(range)) {
					auto *const dst = static_cast<qint64 *>(a);
					dst[0] = node[0];
					dst[1] = node[1];
					dst[2] = node[2];
				}
			}
			runNodeDispose(node);
		}
	}
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void editorSelMake(void *, void *, const char *, int, int) { }   // 0x00963aa0 — cited
bool precondition(void *, qint64) { return false; }              // 0x00930ec0 — cited
qint64 selectionCount(void *) { return 0; }                      // 0x00975682 — cited
void *textRange(void *, qint64, int) { return nullptr; }         // cited
qint64 rangeBegin(void *) { return 0; }                          // 0x0096bfe0 — cited
qint64 rangeEnd(void *) { return 0; }                            // 0x0096bfea — cited
qint64 lineOf(void *, qint64) { return 0; }                      // 0x0092522a — cited
qint64 lineStart(void *, qint64) { return 0; }                   // 0x00925200 — cited
qint64 lineEnd(void *, qint64) { return 0; }                     // 0x0092520c — cited
qint64 styleOfLine(void *, qint64, int) { return 0; }            // 0x0092d7d6 — cited
bool hasMarkAt(void *, qint64) { return false; }                 // 0x0092d76e — cited
qint64 markOf(void *, qint64) { return 0; }                      // 0x00928404 — cited
void *rangeNodeA(void *) { return nullptr; }                     // 0x0096bfc8 — cited
void *rangeNodeB(void *) { return nullptr; }                     // 0x0096bfce — cited
bool posCmp(void *, const void *) { return false; }              // editor_posCmp — cited
void runNodeInit(void *out, qint64 a, qint64 b, qint64 c)
{
	auto *const p = static_cast<qint64 *>(out);
	if (p != nullptr) {
		p[0] = a;
		p[1] = b;
		p[2] = c;
	}
}
void runNodeDispose(void *) { }                                  // 0x0096bb02 — cited
} // namespace
