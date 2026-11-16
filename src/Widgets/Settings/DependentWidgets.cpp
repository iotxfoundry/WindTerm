// 出处:0x00736bfe(862B,settings_enableDependentWidgets 真身)。

#include "Widgets/Settings/DependentWidgets.h"

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QLineEdit>
#include <QRadioButton>
#include <QSpinBox>
#include <QWidget>

namespace {
QWidget *findPrimaryChild(QWidget *page);                     // 起始查找腿 — cited
void setInvertedEnabled(QWidget *w, bool enabled);            // 0x005be37e — cited
void resetSpinBoxCursor(QSpinBox *box);                       // 语料:setCursorPosition — cited
void resetSpinBoxCursor(QDoubleSpinBox *box);                 // 同上 — cited
} // namespace

// 0x00736bfe(862B)真身。五条结论与四类从属控件见头注。
void enableDependentWidgets(QWidget *page, bool enable)
{
	QWidget *const primary = findPrimaryChild(page);
	if (primary == nullptr)
		return;

	// ① 反相腿 + 跟随腿
	setInvertedEnabled(primary, !enable);
	auto *const follower = *reinterpret_cast<QWidget **>(reinterpret_cast<char *>(page) + 0x98);
	if (follower != nullptr)
		follower->setEnabled(enable);

	// ② 四类从属控件统一跟进
	const auto radios = page->findChildren<QRadioButton *>();
	for (QRadioButton *w : radios)
		w->setEnabled(enable); // 语料 setEnabled(flag)

	const auto spins = page->findChildren<QSpinBox *>();
	for (QSpinBox *w : spins) {
		w->setEnabled(enable);
		if (w->lineEdit() != nullptr)
			resetSpinBoxCursor(w); // 让光标回到应有位置
	}

	const auto dspins = page->findChildren<QDoubleSpinBox *>();
	for (QDoubleSpinBox *w : dspins) {
		w->setEnabled(enable);
		if (w->lineEdit() != nullptr)
			resetSpinBoxCursor(w);
	}

	const auto combos = page->findChildren<QComboBox *>();
	for (QComboBox *w : combos)
		w->setEnabled(enable);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QWidget *findPrimaryChild(QWidget *) { return nullptr; }        // cited
void setInvertedEnabled(QWidget *w, bool enabled)
{
	if (w != nullptr)
		w->setEnabled(enabled); // 0x005be37e — cited
}
void resetSpinBoxCursor(QSpinBox *) { }                          // cited
void resetSpinBoxCursor(QDoubleSpinBox *) { }                    // cited
} // namespace
