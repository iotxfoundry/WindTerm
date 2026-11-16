// 出处:0x005b1c08(3727B,s_MenuItemWidget_5b1c08 真身)。

#include "Widgets/Bars/MenuItemWidget.h"

#include <QIcon>
#include <QLabel>
#include <QMenu>
#include <QToolButton>
#include <QWidget>

namespace {
void *loadThemeSvg(void *theme, const QString &name);      // theme_icon_load_svg — cited
QString iconNameOf(void *item);                             // 0x005ab180 — cited
QVariantList tabListActions(void *item);                    // 0x005b2f50 — cited
void  makeTabListButton(void *item, const char *name, QMenu *menu); // 0x005ac790 — cited
void  refreshWidgetStyle(void *theme, QLabel *label, int mode);      // cited
void  closeClickedSlot();                                   // 0x005b2bbd — cited
} // namespace

// 出处:0x005b1c08(3727B)真身:五个 objectName + TextLabel 末尾 "\t"。
MenuItemWidget::MenuItemWidget(void *theme, void *item, QObject *parent, quintptr arg3)
    : QWidgetAction(parent)
{
	Q_UNUSED(arg3);

	// ① 三个子件(各 0x30)
	setObjectName(QStringLiteral("MenuItemWidget"));
	m_icon = new QLabel();
	m_icon->setObjectName(QStringLiteral("IconLabel"));
	m_text = new QLabel();
	m_text->setObjectName(QStringLiteral("TextLabel"));
	m_close = new QToolButton();
	m_close->setObjectName(QStringLiteral("CloseButton"));

	// ③ 关钮:固定图标 + tooltip + autoRaise + 默认隐藏
	m_close->setIcon(QIcon(QStringLiteral("king::close")));
	m_close->setToolTip(QStringLiteral("Close")); // tr("Close")
	m_close->setAutoRaise(true);
	m_close->hide();

	// ④ TextLabel = <图标名> + "\t"(末尾制表位是刻意加的)
	m_text->setText(iconNameOf(item) + QLatin1Char('\t'));

	// ⑤ IconLabel 固定尺寸(宽按名长度算,语料 setFixedSize)
	m_icon->setFixedSize(0, 0);

	// ⑧ 默认项:动态属性 + 样式刷新(不是 setChecked)
	setProperty("default", true);
	refreshWidgetStyle(theme, m_text, 1);

	// TabListButton / TabListMenu
	auto *const menu = new QMenu();
	menu->setObjectName(QStringLiteral("TabListMenu"));
	menu->addActions(tabListActions(item));
	menu->setDefaultAction(nullptr);
	makeTabListButton(item, "TabListButton", menu);

	(void)loadThemeSvg;
	(void)closeClickedSlot;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void *loadThemeSvg(void *, const QString &) { return nullptr; }
QString iconNameOf(void *) { return QString(); }
QVariantList tabListActions(void *) { return QVariantList(); }
void makeTabListButton(void *, const char *, QMenu *) { }
void refreshWidgetStyle(void *, QLabel *, int) { }
void closeClickedSlot() { }
} // namespace
