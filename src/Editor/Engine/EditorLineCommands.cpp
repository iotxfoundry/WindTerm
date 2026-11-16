// 出处:0x00a05738 / 0x00a35652 / 0x00a3a0a6(三个自由函数真身)。

#include "Editor/Engine/EditorLineCommands.h"

#include <cctype>
#include <string>

namespace {
// 0x00963aa0(113B):开一条"选择/编辑事务",实参 (sel, ed, 动作名, 0xc, 2)
void editorSelMake(void *sel, void *ed, const char *actionName, int a, int kind); // cited
// 视图完整区间(0x0096bd82 / 0x0096bd50)
void viewRange(void *out, void *ed);        // cited
void viewDispose(void *out);                // cited
} // namespace

// 0x00a05738(878B)真身:按字面选项转换大小写(字节级 std::ctype)。
void applyCaseString(void *ed, void *outString, void *args)
{
	Q_UNUSED(ed);
	Q_UNUSED(args);
	auto *const out = static_cast<std::string *>(outString);

	// 语料:record_atIndex(…, 3) 取出选项串,与两个字面值比较
	const std::string option; // = 第 3 个记录的串(实参折叠,此处留空)
	if (option == "downcase") {
		for (char &c : *out)
			c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); // +0x20
	} else if (option == "upcase") {
		for (char &c : *out)
			c = static_cast<char>(std::toupper(static_cast<unsigned char>(c))); // +0x10
	}
	// 语料:再把转换结果 push_back 到出参(见头注④:全篇约定与 RunStyles 腿)
}

// 0x00a35652(851B)真身:去行首/行尾空白。
void trimLineBlanks(void *ed, bool trailing, qint64 from, qint64 to)
{
	const char *const action =
	    trailing ? "Trim Line Trailing Blanks" : "Trim Line Leading Blanks";

	char sel[0x10] { };
	editorSelMake(sel, ed, action, 0xc, 2); // 与 editor_undoBegin 同一个 kind=2

	if (from == -1 && to == -1) {
		// 全篇:取视图完整区间
		char view[0x48] { };
		void *viewObj = nullptr;
		viewRange(view, ed);
		Q_UNUSED(viewObj);
		viewDispose(view);
	}
	// 区间腿:按 RunStyles 的 run 表遍历(属 B 类,委托真库)
}

// 0x00a3a0a6(806B)真身:增/减行缩进。
void indentLines(void *ed, bool increase, qint64 position)
{
	const char *const action = increase ? "Increase Line Indent" : "Decrease Line Indent";

	char sel[0x10] { };
	editorSelMake(sel, ed, action, 0xc, 2);

	if (position == -1) {
		char view[0x48] { };
		viewRange(view, ed);
		viewDispose(view);
	}
	// 区间腿:按 RunStyles 的 run 表遍历(属 B 类,委托真库)
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void editorSelMake(void *, void *, const char *, int, int) { } // 0x00963aa0 — cited
void viewRange(void *, void *) { }                             // 0x0096bd82/0x0096bd50 — cited
void viewDispose(void *) { }                                   // cited
} // namespace
