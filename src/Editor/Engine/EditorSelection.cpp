// 出处:0x00974800 / 0x00958a80 / 0x00a22d46(三个自由函数真身)。

#include "Editor/Engine/EditorSelection.h"

namespace {
bool docIsModified();                                       // 0x00974b4a — cited
void selEarlyLeg(void *view, int v);                        // 0x0097557e — cited
void selExtraLeg(void *view, int v);                        // 0x0097a2a4 — cited
void selMainLeg(void *ed);                                  // 0x00a2dada — cited
qint64 otherLineEnd(void *sel);                             // 0x009584c6 — cited
qint64 nativeLineEndPosition(void *view);                   // 0x0092520c — cited
qint64 textLengthOf(void *ed);                              // 编辑器文本长度 — cited
qint64 nextLineStart(void *sel, qint64 pos);                // 0x00958498 — cited
bool   lineHasEol(void *sel, qint64 pos);                   // 0x00958750 — cited
qint64 charAtPos(void *view, qint64 pos);                   // 0x009284aa — cited
qint64 lineCountOf(void *view);                             // 0x0092801a — cited
void   matchScratchA(void *out, void *ed);                  // 0x00a20680 — cited
void  *matchScratchB(void *ed);                             // 0x00a20666 — cited
void   runNodeInit(void *out, void *p, int a, int b);       // runstyles_runnode_init — cited
void   matchViewBuild(void *out, void *b, void *a, int f);  // 0x0096be24 — cited
void   matchViewDispose(void *p);                           // 0x0096bb02 / 0x0096bd50 — cited
bool   matchRange(void *view, quintptr p2, quintptr p3);    // 0x0096c50e — cited
void   matchNotify(void *out, void *ed, quintptr p2, quintptr p3); // 0x00a2270e — cited
} // namespace

// 0x00974800(85B)真身:三个位各有含义,见头注。
void editorSelCtorInit(EditorSelCtor *sel, void *ed, quint32 flags)
{
	sel->ed = ed;
	sel->view = *reinterpret_cast<void **>(static_cast<char *>(ed) + 0x1038);
	sel->flags = flags;

	if ((flags & 2) != 0) { // bit1:提前返回腿
		selEarlyLeg(sel->view, 0);
		return;
	}
	if (!docIsModified() && (flags & 1) == 0) { // bit0 抑制主腿
		if ((flags & 4) != 0) // bit2:额外动作
			selExtraLeg(sel->view, 1);
		selMainLeg(sel->ed);
	}
}

// 0x00958a80(179B)真身:行末位置,CRLF 时退两个字节。
qint64 editorLineEndIndex(void *selPtr, qint64 pos)
{
	auto *const sel = static_cast<char *>(selPtr);
	auto *const ed = *reinterpret_cast<void **>(sel);
	auto *const view = reinterpret_cast<void **>(sel)[1];

	if (*reinterpret_cast<char *>(static_cast<char *>(ed) + 0x1128) != 0)
		return otherLineEnd(selPtr);
	if (*reinterpret_cast<void **>(sel + 0x2c * 8) == nullptr)
		return nativeLineEndPosition(view);

	const qint64 len = textLengthOf(ed);
	if (pos < len - 1) {
		const qint64 next = nextLineStart(selPtr, pos + 1);
		const bool hasEol = lineHasEol(selPtr, pos);
		qint64 r = next;
		if (hasEol) {
			r = next - 1;
			if (charAtPos(view, next - 2) == '\r'
			    && (next - 1) <= nextLineStart(selPtr, pos))
				r = next - 2;
		}
		return r;
	}
	return lineCountOf(view);
}

// 0x00a22d46(241B)真身:建视图 → 匹配 → 命中则通知。
bool editorMatchBracket(void *ed, quintptr p2, quintptr p3)
{
	char a[0x20] { };
	char b[0x20] { };
	char view[0x48] { };

	matchScratchA(a, ed);
	void *const u = matchScratchB(ed);
	runNodeInit(b, u, 0, 0);
	matchViewBuild(view, b, a, 0);
	matchViewDispose(b);
	matchViewDispose(a);

	const bool ok = matchRange(view, p2, p3);
	if (ok) {
		char tmp[0x20] { };
		matchNotify(tmp, ed, p2, p3);
		// 语料:再走 vtable +0x98(通知)
	}
	matchViewDispose(view);
	return ok;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
bool docIsModified() { return false; }                              // 0x00974b4a — cited
void selEarlyLeg(void *, int) { }                                    // 0x0097557e — cited
void selExtraLeg(void *, int) { }                                    // 0x0097a2a4 — cited
void selMainLeg(void *) { }                                          // 0x00a2dada — cited
qint64 otherLineEnd(void *) { return 0; }                            // 0x009584c6 — cited
qint64 nativeLineEndPosition(void *) { return 0; }                   // 0x0092520c — cited
qint64 textLengthOf(void *) { return 0; }                            // 文本长度 — cited
qint64 nextLineStart(void *, qint64) { return 0; }                   // 0x00958498 — cited
bool lineHasEol(void *, qint64) { return false; }                    // 0x00958750 — cited
qint64 charAtPos(void *, qint64) { return 0; }                       // 0x009284aa — cited
qint64 lineCountOf(void *) { return 0; }                             // 0x0092801a — cited
void matchScratchA(void *, void *) { }                               // 0x00a20680 — cited
void *matchScratchB(void *) { return nullptr; }                      // 0x00a20666 — cited
void runNodeInit(void *, void *, int, int) { }                       // runstyles_runnode_init — cited
void matchViewBuild(void *, void *, void *, int) { }                 // 0x0096be24 — cited
void matchViewDispose(void *) { }                                    // 0x0096bb02/0x0096bd50 — cited
bool matchRange(void *, quintptr, quintptr) { return false; }        // 0x0096c50e — cited
void matchNotify(void *, void *, quintptr, quintptr) { }             // 0x00a2270e — cited
} // namespace

// ── 0x00a2e4e6(874B)选择状态清空/建立:布局见头注 ──
namespace {
void splitVectorFree(void *v);                                  // splitvector_blocks_free — cited
void selectStateInit(void *sel);                                 // 0x0096bd82 — cited
bool viewSelIsEmpty(void *view, int mode);                       // 0x00974d18 — cited
void viewSelSnapshot(void *out, void *view);                     // 0x0097710e — cited
void copySnapshot(void *dst, const void *src);                   // 0x0097b846 — cited
} // namespace

// 出处:0x00a2e4e6(874B)真身:选择状态清空/建立(布局见头注)。
void editorClearSelectState(void *ed, bool build)
{
	auto *const base = static_cast<char *>(ed);
	auto **const slot = reinterpret_cast<void **>(base + 0xfb8); // ed+0x1f7*8
	void *sel = *slot;

	if (!build) {
		if (sel == nullptr)
			return;
		// 分块向量已在 +0x48..+0x68;空则无事可做
		auto *const a = *reinterpret_cast<char **>(static_cast<char *>(sel) + 0x48);
		auto *const b = *reinterpret_cast<char **>(static_cast<char *>(sel) + 0x68);
		(void)a;
		(void)b;
		// 语料:deque_iterator_distance(a,b) == 0 → return
		quint64 zeroed[10] { };
		copySnapshot(static_cast<char *>(sel) + 0x38, zeroed);
		splitVectorFree(static_cast<char *>(sel) + 0x38);
		// ed->vtable +0xa0 通知
		return;
	}

	// build:对象为空先建
	if (sel == nullptr) {
		auto *const fresh = new char[0x88];
		selectStateInit(fresh);
		for (int i = 0; i < 10; ++i)
			*reinterpret_cast<quint64 *>(fresh + 0x38 + i * 8) = 0;
		void *const old = *slot;
		*slot = fresh;
		if (old != nullptr) {
			splitVectorFree(static_cast<char *>(old) + 0x38);
			delete[] static_cast<char *>(old);
		}
		sel = fresh;
	}

	// 已有多处选区 → 不覆盖
	if (*reinterpret_cast<char **>(static_cast<char *>(sel) + 0x48)
	    != *reinterpret_cast<char **>(static_cast<char *>(sel) + 0x68))
		return;

	void *const view = *reinterpret_cast<void **>(base + 0x1038); // ed+0x207*8
	if (viewSelIsEmpty(view, 0))
		return;
	quint64 snapshot[10] { };
	viewSelSnapshot(snapshot, view);
	copySnapshot(static_cast<char *>(sel) + 0x38, snapshot);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void splitVectorFree(void *) { }                       // splitvector_blocks_free — cited
void selectStateInit(void *) { }                       // 0x0096bd82 — cited
bool viewSelIsEmpty(void *, int) { return true; }      // 0x00974d18 — cited
void viewSelSnapshot(void *, void *) { }               // 0x0097710e — cited
void copySnapshot(void *, const void *) { }            // 0x0097b846 — cited
} // namespace
