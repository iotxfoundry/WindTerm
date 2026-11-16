// 出处:0x0092be0a(698B,editor_undoBegin 真身)。

#include "Editor/Engine/UndoRecordNative.h"

#include <cstring>

namespace {

// ── 被调方(各有出处,本批只落调用面)────────────────────────────────
qint64 internalLineCount(void *ed);                       // 0x0092801a — cited
qint64 lineOfPosition(void *ed, qint64 pos);              // 0x00980684 — cited
qint64 charAt(void *ed, qint64 pos);                      // 0x009284aa — cited
void finishPreviousEdit(void *ed);                        // 0x009290f8 — cited
bool isProtectedDoc(void *ed);                            // 0x009290e8 — cited
void registerActionName(void *out, void *ed, const char *name, const int *kind); // 0x009cff30 — cited
void commitRecord(void *ed, void *record);                // 0x0092bd98 — cited
void notifyRecord(void *sink, void *record);              // 0x009b45a0 — cited

} // namespace

// 0x0092be0a(698B)真身。逐句见头注。
unsigned editorUndoBeginNative(void *ed, qint64 position, qint64 length, const char *text,
                               qint64 insertLength)
{
	// ① 前置门(顺序照语料:先补长度/查行界,再判 text 空)
	if (text == nullptr || length != -1) {
		if (insertLength < 1)
			return 0;
		if (internalLineCount(ed) < insertLength + position)
			return 0;
		if (length <= 0)
			return 0;
	} else {
		length = static_cast<qint64>(std::strlen(text));
		if (insertLength > 0) {
			if (internalLineCount(ed) < insertLength + position)
				return 0;
			if (length <= 0)
				return 0;
		} else {
			if (length < 1)
				return 0;
			if (internalLineCount(ed) < insertLength + position)
				return 0;
			if (text == nullptr)
				return 0;
		}
	}

	finishPreviousEdit(ed); // ②

	if (*reinterpret_cast<int *>(static_cast<char *>(ed) + 0x60) != 0) // ③ 可重入门
		return 0;
	*reinterpret_cast<int *>(static_cast<char *>(ed) + 0x60) = 1;

	if (!isProtectedDoc(ed)) { // ④
		const char *action = nullptr;
		if (insertLength == 0)
			action = "Insert Text"; // ⑤ 先判插入
		else if (length == 0)
			action = "Delete Text";
		else
			action = "Replace Text";
		int kind = 2;
		registerActionName(nullptr, ed, action, &kind);
	}

	// ⑥ 写记录(ed+0x170)
	char *const base = static_cast<char *>(ed);
	UndoRecordNative rec;
	rec.position = position;
	rec.stateF134 = *reinterpret_cast<int *>(base + 0x134);
	rec.length = length;
	rec.insertLength = insertLength;
	rec.text = text;

	const qint64 lines = internalLineCount(ed);
	rec.lineAtBegin = (position < lines) ? lineOfPosition(ed, position) : lines - 1;
	if (insertLength < 1) {
		rec.lineAtEnd = rec.lineAtBegin;
	} else {
		const qint64 l = internalLineCount(ed);
		rec.lineAtEnd = (insertLength + position < l) ? lineOfPosition(ed, insertLength + position)
		                                              : l - 1;
	}

	// CRLF 被劈开:在既有 "\r\n" 之间插 "\n"
	rec.splitsCrlf = (length > 0 && text[0] == '\n' && charAt(ed, position - 1) == '\r'
	                  && charAt(ed, position) != '\n');

	*reinterpret_cast<UndoRecordNative *>(base + 0x170) = rec;
	commitRecord(ed, base + 0x170);                              // ⑦
	notifyRecord(*reinterpret_cast<void **>(base + 0xe8), base + 0x170);
	return 1;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
qint64 internalLineCount(void *) { return 0; }                        // 0x0092801a — cited
qint64 lineOfPosition(void *, qint64) { return 0; }                   // 0x00980684 — cited
qint64 charAt(void *, qint64) { return 0; }                           // 0x009284aa — cited
void finishPreviousEdit(void *) { }                                    // 0x009290f8 — cited
bool isProtectedDoc(void *) { return false; }                          // 0x009290e8 — cited
void registerActionName(void *, void *, const char *, const int *) { }  // 0x009cff30 — cited
void commitRecord(void *, void *) { }                                   // 0x0092bd98 — cited
void notifyRecord(void *, void *) { }                                   // 0x009b45a0 — cited
} // namespace
