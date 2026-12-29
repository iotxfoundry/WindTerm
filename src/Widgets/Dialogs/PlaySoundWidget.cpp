// 出处:0x006cc226(71B)/ 0x006cbeee(735B)/ 0x006cb4e5(392B)/
//   0x006cb956(343B)真身。

#include "Widgets/Dialogs/PlaySoundWidget.h"

#include <QComboBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

#include <QAbstractButton>
#include <QObject>
#include <QString>

#include "App/ThemeIcons.h"

namespace {
// 0x006cbe40(157B)声音名下拉:new 0x48 + combo_makeSearchCombo(w,0)→
//   以共享表条目数 insertItems / setCurrentIndex + singleShot(0, FUN_006cbb71)
//   默认选 "Dige" — 下拉造壳在池,整腿 cited。
void *soundCombo(void *w) { Q_UNUSED(w); return nullptr; } // FUN_006cbe40 — cited
} // namespace

// 0x006cc226(71B)真身。
void playSoundWidgetInit(void *w)
{
	Q_UNUSED(w);
	// QWidget(parent, 0)+ PlaySoundWidget_vtable + 副 011a1d00 @006cc226;
	// +0x48(QMediaPlayer 槽)= 0 @006cc24e;
	// build 0x006cbeee + wire 0x006cb956 @006cc259/61 — 两腿见下。
}

// 0x006cbeee(735B)真身(asm 实读 0x6cc04c..0x6cc13c)。
void playSoundWidgetBuild(void *w)
{
	auto *base = static_cast<char *>(w);
	auto *hbox = new QHBoxLayout;                              // @006cbf0f(0x20)
	auto *form = new QFormLayout;                              // @006cbf26(0x20,父 0)
	auto *hint = new QLabel;                                   // @006cbf3f(0x30)
	*reinterpret_cast<QWidget **>(base + 0x40) = hint;         // → +0x40
	const QIcon icon = ThemeIcons::loadSvg(QStringLiteral("king::start"), QString()); // @006cbf95
	auto *testBtn = new QPushButton(icon, QObject::tr("&Test")); // 0xc9dfa8 @006cbfd5
	*reinterpret_cast<QPushButton **>(base + 0x30) = testBtn;  // → +0x30
	void *combo = soundCombo(w);                               // FUN_006cbe40 — cited
	*reinterpret_cast<void **>(base + 0x38) = combo;           // → +0x38
	hbox->addWidget(hint, 0, Qt::Alignment());                 // @006cc04c
	hbox->addWidget(testBtn, 0, Qt::Alignment());              // @006cc05c
	form->setContentsMargins(0, 0, 0, 0);                      // @006cc07c(QMargins 全零实读)
	form->addRow(QObject::tr("&Sound Name:"), reinterpret_cast<QWidget *>(combo)); // 0xc9dfae @006cc0b4
	form->addRow(QObject::tr("Sound Duration:"), hbox);        // 0xc9dfbb @006cc0fe
	reinterpret_cast<QWidget *>(w)->setLayout(form);           // @006cc11d(asm:rsi=r12=form)
	QWidget::setTabOrder(reinterpret_cast<QWidget *>(combo), testBtn); // @006cc130
	// w->setFocusProxy(combo)@006cc13c(asm:rsi=+0x38)— 占位;
	// combo 为 cited 件,不发明 QWidget 面。
}

// 0x006cb956(343B)接线真身(两路 connectImpl,context = w)。
void playSoundWidgetWire(void *w)
{
	auto *base = static_cast<char *>(w);
	auto *combo = *reinterpret_cast<QComboBox **>(base + 0x38);
	auto *testBtn = *reinterpret_cast<QPushButton **>(base + 0x30);
	// @006cb97x connect(+0x38,QComboBox::currentTextChanged → 闭包
	//   impl FUN_006cdfe0,槽 FUN_006cb6a8 播放腿 — cited)。
	if (combo != nullptr)
		QObject::connect(combo, &QComboBox::currentTextChanged, static_cast<QObject *>(w),
		                 [](const QString &) { /* FUN_006cb6a8 — cited(633B 播放腿)*/ });
	// @006cb9cx connect(+0x30,QAbstractButton::clicked → 闭包
	//   impl FUN_006ce050,槽 FUN_006cb2a0 — cited)。
	if (testBtn != nullptr)
		QObject::connect(testBtn, &QAbstractButton::clicked, static_cast<QObject *>(w),
		                 []() { /* FUN_006cb2a0 — cited */ });
}

// 0x006cb4e5(392B)真身:QMediaPlayer::stateChanged 槽(FUN_006cb6a8 接线)。
// asm 实读:按钮 = 闭包捕获的 w+0x30;state==1(Playing)→ king::stop。
void playSoundStateIcon(void *w, int state)
{
	auto *btn = *reinterpret_cast<QPushButton **>(static_cast<char *>(w) + 0x30);
	if (btn == nullptr)
		return;
	const QString name = (state == 1) ? QStringLiteral("king::stop")  // n=10 @006cb530
	                                  : QStringLiteral("king::start"); // n=11 @006cb612
	btn->setIcon(ThemeIcons::loadSvg(name, QString())); // QAbstractButton::setIcon @006cb56c/61d
}
