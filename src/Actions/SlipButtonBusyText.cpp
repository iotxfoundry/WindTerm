// SlipButtonBusyText.cpp — SlipButton busy 文案腿(见头注出处)。

#include "Actions/SlipButtonBusyText.h"

#include "Actions/SlipButtonFace.h"
#include "Actions/SlipButtonBusy.h"

#include <QDateTime>

namespace {
inline char *base(SlipButtonFace *w) { return reinterpret_cast<char *>(w); }
inline QString *f38(SlipButtonFace *w) { return reinterpret_cast<QString *>(base(w) + 0x38); }
inline int *f34(SlipButtonFace *w) { return reinterpret_cast<int *>(base(w) + 0x34); }
} // namespace

// 出处:0x0056647e(543B)真身。
void slipButtonSetBusyText(SlipButtonFace *slip, const QString &text, int mode)
{
	*f38(slip) = text;  // *(+0x38) = param_2 @0056648x
	*f34(slip) = mode;  // *(+0x34) = param_3 @0056648x
	if (text.isEmpty()) {
		slip->setToolTip(QString()); // QWidget::setToolTip @0056649x
	} else {
		// "<pre>%1 <font color=\"red\">%2</font>"(0x23 字面)@005664ax
		// %2 = QDateTime::currentDateTime().toString("[yyyy-MM-dd HH:mm:ss]")
		//   (0x15 字面)@005664bx-dx
		const QString stamp = QDateTime::currentDateTime().toString(
		    QStringLiteral("[yyyy-MM-dd HH:mm:ss]"));
		slip->setToolTip(QStringLiteral(
		    "<pre>%1 <font color=\"red\">%2</font>").arg(text, stamp)); // @005664ex
	}
	slipButtonSetBusy(slip, false); // FUN_0056642a(.,0)@005664fx
	slip->update();                 // QWidget::update @0056650x
}

// 出处:0x005666c6(92B)真身。
void slipButtonClearBusyText(SlipButtonFace *slip)
{
	slipButtonSetBusyText(slip, QString(), 4); // shared_null + mode 4 @005666cx
}
