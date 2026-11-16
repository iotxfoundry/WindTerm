// 出处:0x0058f3e6(895B,statusButton_setState 真身)。

#include "Widgets/Controls/StatusButton.h"

#include <QAbstractButton>
#include <QWidget>

// 0x0058f3e6(895B)真身。四态与颜色规则见头注。
void StatusButton::setState(void **host, const QVariant &stateIn)
{
	auto *const button = static_cast<QAbstractButton *>(host[0]);

	// ① 宿主 +0xa0 为 0 ⇒ 状态强制归零
	QVariant state = stateIn;
	if (*reinterpret_cast<void **>(static_cast<char *>(host[1]) + 0xa0) == nullptr)
		state = QVariant(0);

	// ② 四态文案
	QString text;
	if (state == 1)
		text = QStringLiteral("Changed");
	else if (state == 2)
		text = QStringLiteral("Mismatched");
	else if (state == 3)
		text = QStringLiteral("Unknown");
	else
		text = QStringLiteral("Known");

	// ③ 一律大写
	button->setText(text.toUpper());

	// ④ 颜色:只有 1 是红
	button->setStyleSheet(
	    QStringLiteral("QToolButton { color: %1; }")
	        .arg(QLatin1String((state == 1) ? "red" : "green")));
}
