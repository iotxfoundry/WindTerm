// 出处:0x00a2b246(641B,editor_hitTest 真身)。

#include "Editor/Engine/EditorHitTest.h"

#include <cmath>

namespace {
qint64 xToColumn(void *ed, double x);                        // 0x00a22508 — cited
void   mapToPosition(double x, EditorRunNode *out, void *ed, long line, int col,
                     qintptr extra);                          // 0x00a1fbaa — cited
void   visibleRect(double *rect4, void *ed);                  // 0x00a1f7e2 — cited
qint64 textLengthOf(void *textObj);                           // editor_textLength — cited
qint64 lineCountOf(void *lineIndex);                          // 0x0092801a — cited
void   runNodeInit(EditorRunNode *out, qint64 a, qint64 b, qint64 c); // cited
constexpr qint64 kNoPosition = -1;
} // namespace

// 出处:0x00a2b246(641B)真身。三个偏移见头注(0xd04 行高 / 0xd7c 左留白 / 0x1098)。
EditorRunNode editorHitTest(double x, double y, void *ed, bool clampToVisible, int column,
                            qintptr extra)
{
	EditorRunNode out;
	auto *const base = static_cast<char *>(ed);
	const int lineHeight = *reinterpret_cast<int *>(base + 0xd04);
	const int leftMargin = *reinterpret_cast<int *>(base + 0xd7c);

	if (!clampToVisible) {
		x = static_cast<double>(xToColumn(ed, x)) - leftMargin;
		long line = static_cast<long>(std::floor(y / lineHeight));
		if (line < 0)
			line = 0;

		void *const textObj = *reinterpret_cast<void **>(base + 0x10a0);
		if (textLengthOf(textObj) <= line) {
			// 越界 → "末行之后"的空节点
			runNodeInit(&out, lineCountOf(*reinterpret_cast<void **>(base + 0x1098)), 0, 0);
			return out;
		}
		mapToPosition(x, &out, ed, line, column, extra);
		out.f1 = kNoPosition;
		return out;
	}

	double rect[4] { };
	visibleRect(rect, ed);
	// 控件有坐标变换(vtable +0x80 非默认)时按变换平移(cited)
	const bool inside = rect[0] <= x && x <= rect[2] && rect[1] <= y && y <= rect[3]
	                    && static_cast<double>(leftMargin) <= rect[0] && y >= 0.0;
	if (!inside) {
		out.value = kNoPosition;
		return out;
	}

	x = static_cast<double>(xToColumn(ed, x)) - leftMargin;
	long line = static_cast<long>(std::floor(y / lineHeight));
	if (line < 0)
		line = 0;
	void *const textObj = *reinterpret_cast<void **>(base + 0x10a0);
	if (textLengthOf(textObj) <= line) {
		out.value = kNoPosition;
		return out;
	}
	mapToPosition(x, &out, ed, line, column, extra);
	out.f1 = kNoPosition;
	return out;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
qint64 xToColumn(void *, double) { return 0; }                             // 0x00a22508 — cited
void mapToPosition(double, EditorRunNode *o, void *, long, int, qintptr) { if (o) o->value = 0; } // 0x00a1fbaa — cited
void visibleRect(double *r, void *) { r[0] = r[1] = r[2] = r[3] = 0; }      // 0x00a1f7e2 — cited
qint64 textLengthOf(void *) { return 0; }                                   // cited
qint64 lineCountOf(void *) { return 0; }                                    // 0x0092801a — cited
void runNodeInit(EditorRunNode *o, qint64 a, qint64 b, qint64 c)
{
	if (o != nullptr) {
		o->value = a;
		o->f1 = b;
		o->f2 = c;
	}
}
} // namespace
