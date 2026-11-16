// 出处:0x006cc226(71B)/ 0x006cbeee(735B)/ 0x006cb4e5(392B)真身。

#include "Widgets/Dialogs/PlaySoundWidget.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

#include <QObject>
#include <QString>

#include "App/ThemeIcons.h"

// 0x006cc226(71B)真身。
void playSoundWidgetInit(void *w)
{
	Q_UNUSED(w);
	// QWidget(parent, 0)+ PlaySoundWidget_vtable + 副 011a1d00 @006cc226;
	// +0x48(QMediaPlayer 槽)= 0 @006cc259;
	// build 0x006cbeee + wire 0x006cb956(两腿见下)— cited。
}

// 0x006cbeee(735B)真身。
void playSoundWidgetBuild(void *w, QLayout *layout)
{
	Q_UNUSED(w);
	Q_UNUSED(layout);
	auto *hbox = new QHBoxLayout;                              // @006cbf0f
	auto *form = new QFormLayout;                              // @006cbf26
	auto *hint = new QLabel;                                   // → +0x40 @006cbf3f
	// icon king::start(theme_icon_load_svg @006cbf95)+ tr("&Test")
	// 0xc9dfa8 → +0x30 按钮 @006cbfd5;
	// +0x38 = FUN_006cbe40(157B 声音下拉:combo_makeSearchCombo — cited +
	//   singleShot(0, FUN_006cbb71)默认 "Dige")@006cc0b4 前段;
	// form:tr("&Sound Name:")0xc9dfae @006cc0b4 /
	//   tr("Sound Duration:")0xc9dfbb @006cc0fe;
	// tabOrder(+0x38 → +0x30);焦点代理 = +0x38 @006cc11d — cited。
	Q_UNUSED(hint); Q_UNUSED(hbox); Q_UNUSED(form);
}

// 0x006cb4e5(392B)真身:QMediaPlayer::stateChanged 槽(FUN_006cb6a8 接线)。
void playSoundStateIcon(void *w, int state)
{
	Q_UNUSED(w);
	const QString name = (state == 1) ? QStringLiteral("king::stop")  // n=10 @006cb612
	                                  : QStringLiteral("king::start"); // n=11 @006cb561
	// 图标设回 +0x30 按钮(QAbstractButton::setIcon)@006cb61d — cited。
	Q_UNUSED(name);
}
