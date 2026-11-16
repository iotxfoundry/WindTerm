// 出处:0x005ebede(998B,scriptcmd_dispatchBuffer 真身)。

#include "App/JsBufferCommands.h"

#include <QVariant>

namespace {
// ── 被调方(各有出处,本批只落调用面)────────────────────────────
void *currentEditor(void *host);                       // 0x008cabee — cited
qint64 currentPosition(void *ed, int mode);            // 0x005ba06c — cited(-1)
qint64 selectionStart(void *ed, int mode);             // 0x005b9f38 — cited(-1)
qint64 charCount(void *ed);                            // 0x005b83b8 — cited
void insertAt(void *ed, qint64 pos, void *args);       // 0x005cb7d4 — cited
void replaceRange(void *ed, qint64 from, qint64 to, void *args); // 0x005cc7f6 — cited
void openDocument(QVariant *out, void *host, const QString *path, bool flag,
                  const QString *pos, void *extra);    // 0x008d43ba — cited
void connectOpenSlot(void *ed, void *host);            // 槽 0x005e95e6 — cited
void commonTail(void *host, const QString &name, void *args); // 0x008d1208 — cited
} // namespace

// 0x005ebede(998B)真身。四条命令与三条结论见头注。
void scriptCmdDispatchBuffer(void *host, const QString &name, void *args)
{
	if (name == QLatin1String("newBuffer")) {
		// 新缓冲腿:打开文档(第 5 实参字面 "Last"),再连打开槽
		const QString empty;
		const QString last = QStringLiteral("Last");
		QVariant doc;
		openDocument(&doc, host, &empty, true, &last, nullptr);
		void *const ed = doc.value<void *>();
		if (ed != nullptr)
			connectOpenSlot(ed, host);
	} else {
		void *const ed = currentEditor(host);
		if (ed != nullptr) {
			if (name == QLatin1String("insertText")) {
				const qint64 pos = currentPosition(ed, -1);
				insertAt(ed, pos, args);
			} else if (name == QLatin1String("replaceSelection")) {
				const qint64 end = currentPosition(ed, -1); // 末端 = 当前位置
				const qint64 start = selectionStart(ed, -1); // 起点 = 选区起点
				replaceRange(ed, start, end, args);
			} else if (name == QLatin1String("replaceBuffer")) {
				const qint64 len = charCount(ed);
				replaceRange(ed, 0, len, args); // 全量 [0, 字符数)
			}
		}
	}
	commonTail(host, name, args);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void *currentEditor(void *) { return nullptr; }                        // 0x008cabee — cited
qint64 currentPosition(void *, int) { return 0; }                      // 0x005ba06c — cited
qint64 selectionStart(void *, int) { return 0; }                       // 0x005b9f38 — cited
qint64 charCount(void *) { return 0; }                                 // 0x005b83b8 — cited
void insertAt(void *, qint64, void *) { }                              // 0x005cb7d4 — cited
void replaceRange(void *, qint64, qint64, void *) { }                  // 0x005cc7f6 — cited
void openDocument(QVariant *, void *, const QString *, bool, const QString *, void *) { } // 0x008d43ba — cited
void connectOpenSlot(void *, void *) { }                               // 0x005e95e6 — cited
void commonTail(void *, const QString &, void *) { }                   // 0x008d1208 — cited
} // namespace
