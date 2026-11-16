// 出处:0x00693036(575B,King::MenuBar::MenuBar 真身)。

#include "Widgets/Bars/KingMenuBar.h"

#include <QMenu>
#include <QMenuBar>
#include <QWidget>

namespace {
void registerBarsAndPanes(QString *title, const QString *name); // cited
void iterateActions(void *it, void *ctx, void *list, void *arg); // 0x006926c2 — cited
QMenu *makeMenu(void *ctx, void *item, QWidget *parent);          // 0x00692a70 — cited
constexpr unsigned kMenuKind = 2;     // 低 4 位 == 2 → 菜单节点
constexpr unsigned kKindMask = 0xF;
} // namespace

// 出处:0x00693036(575B)真身:只挑 kind==2 的节点建菜单。
QMenuBar *createKingMenuBar(void *ctx, void *arg2, QWidget *parent)
{
	auto *const bar = new QMenuBar(parent); // 0x30
	bar->setObjectName(QStringLiteral("MenuBar"));

	QString title;
	registerBarsAndPanes(&title, nullptr); // 名字 "MenuBar"
	bar->setWindowTitle(title);

	void **const slot = static_cast<void **>(ctx);
	if (slot == nullptr || slot[0] == nullptr)
		return bar; // 空菜单栏

	// 遍历动作表(0x006926c2),对每项判 kind:
	//   (action->+0x20 所指 +0x10) & kKindMask == kMenuKind  → makeMenu → addMenu
	// ⚠ 遍历腿与"取项"两处未转写(cited);此处只落判据常量与调用面。
	(void)iterateActions;
	(void)makeMenu;
	(void)kMenuKind;
	(void)kKindMask;
	(void)arg2;
	return bar;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void registerBarsAndPanes(QString *title, const QString *)
{
	if (title != nullptr)
		*title = QStringLiteral("MenuBar"); // cited
}
void iterateActions(void *, void *, void *, void *) { }             // 0x006926c2 — cited
QMenu *makeMenu(void *, void *, QWidget *) { return nullptr; }      // 0x00692a70 — cited
} // namespace
