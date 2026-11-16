// SlipButtonAnimation.cpp — SlipButton 拨动动画族(见头注出处)。
// 宿主私有字段按语料偏移访问(布局属 SlipButtonFace,勿改)。

#include "Actions/SlipButtonAnimation.h"

#include "Actions/SlipButtonFace.h"

#include <QFontMetrics>
#include <QTimeLine>
#include <QTimer>

namespace {
// 偏移访问面(语料字段表见头注;/ = 读,ref = 写)。
inline char *base(SlipButtonFace *w) { return reinterpret_cast<char *>(w); }
inline quint32 flag48(SlipButtonFace *w) { return *reinterpret_cast<quint32 *>(base(w) + 0x48); }
inline int *frame54(SlipButtonFace *w) { return reinterpret_cast<int *>(base(w) + 0x54); }
inline QTimeLine **tl90(SlipButtonFace *w) { return reinterpret_cast<QTimeLine **>(base(w) + 0x90); }
inline void **f98(SlipButtonFace *w) { return reinterpret_cast<void **>(base(w) + 0x98); }
} // namespace

// 出处:0x005658b0(50B)真身。
void slipButtonOnFrameChanged(SlipButtonFace *slip, int frame)
{
	*frame54(slip) = frame; // *(this+0x54) = *args @005658b8
	slip->update();         // QWidget::update @005658bf
}

// 出处:0x0056595a(121B)真身。
void slipButtonOnFinished(SlipButtonFace *slip)
{
	slip->deleteLater();               // QObject::deleteLater @00565962
	*tl90(slip) = nullptr;             // *(this+0x90) = 0 @0056596x
	if ((flag48(slip) & 0x3fffffff) != 0) {
		QTimer::singleShot(0, slip, [slip]() {
			// 00566818(81B)singleShot 闭包真身:门过后
			//   FUN_0056672a(slip, QVariant(+0x40).toBool(), 0, 0) — cited
			//   (值腿未转写,门面照抄 @566829:testl 0x3fffffff,0x48)
			if ((flag48(slip) & 0x3fffffff) == 0)
				return;
			// FUN_0056672a(...)@56685x — cited(体未转写)
		});
	}
}

// 出处:0x00565919(65B)真身。
void slipButtonOnDestroyed(SlipButtonFace *slip)
{
	slip->deleteLater();   // QObject::deleteLater @0056591x
	*f98(slip) = nullptr;  // *(this+0x98) = 0 @0056592x
}

// 出处:0x005660dc(443B)真身。
void slipButtonAnimate(SlipButtonFace *slip)
{
	char *const d = reinterpret_cast<char *>(slip);
	// 门:d+9 & 0x80(QWidgetPrivate 可见位,d = *(this+0x28))@005660dc-0e4
	{
		const auto priv = *reinterpret_cast<quintptr *>(d + 0x28);
		if ((reinterpret_cast<const quint8 *>(priv)[9] & 0x80) == 0) {
			*frame54(slip) = -1; // @005660f1
			return;
		}
	}
	if (*tl90(slip) != nullptr) // @005660e6
		return;

	auto *tl = new QTimeLine(200, slip); // @005660f9-125(0xc8 = 200)
	*tl90(slip) = tl;

	const bool flag30bit0 = (*reinterpret_cast<const quint8 *>(d + 0x30) & 1) != 0; // @0056612c
	if (!flag30bit0) {
		tl->setFrameRange(2, *frame54(slip));   // esi=2, edx=+0x54 @00566139-141
		tl->setDirection(QTimeLine::Backward);  // esi=1 @0056614d-152
	} else {
		// 量字腿(00565d00 = fontHeightOf,SlipButtonFace 已落)后:
		//   ebp = *(d+0x28)+0x1c - +0x14 + 1 - fontHeight → setFrameRange(+0x54, ebp+2)
		//   @0056625f-27f;setDirection(Forward = 0)@0056628b。
		const auto priv = *reinterpret_cast<quintptr *>(d + 0x28);
		const auto r = reinterpret_cast<const qint32 *>(priv);
		const int h = r[7] - r[5] + 1;                     // +0x1c/+0x14 @00566263-269
		const QFontMetrics fm(slip->font());
		const int fh = fm.size(Qt::TextShowMnemonic, QStringLiteral("x"), 0, nullptr).height(); // 00565d00 @0056626f
		tl->setFrameRange(*frame54(slip), h - fh + 2);     // @0056627f
		tl->setDirection(QTimeLine::Forward);              // @0056628d
	}

	QObject::connect(tl, &QTimeLine::frameChanged, slip, [slip](int f) {
		slipButtonOnFrameChanged(slip, f); // 闭包 impl 0x005658b0 @0056617x
	});
	QObject::connect(tl, &QTimeLine::finished, slip, [slip]() {
		slipButtonOnFinished(slip); // 闭包 impl 0x0056595a @005661fx
	});
	tl->start(); // @0056624d
}
