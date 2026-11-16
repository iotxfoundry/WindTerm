// 出处:0x00580112(90B,view_updateTitleWrap 真身)。

#include "Widgets/Views/ViewTitleWrap.h"

#include <QString>

namespace {
void updateTitleLeg(void *view, const QString &temp, void *arg); // 0x005800b0 — cited
} // namespace

// 0x00580112(90B)真身。
void viewUpdateTitleWrap(void *view, void *arg)
{
	const QString empty;            // 语料:QString() 空串作哨兵
	updateTitleLeg(view, empty, arg);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void updateTitleLeg(void *, const QString &, void *) { } // 0x005800b0 — cited
} // namespace
