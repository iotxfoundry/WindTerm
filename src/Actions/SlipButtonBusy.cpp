// SlipButtonBusy.cpp — SlipButton busy 旋转腿(见头注出处;偏移面 cited)。

#include "Actions/SlipButtonBusy.h"

#include "Actions/SlipButtonFace.h"

#include <QTimeLine>

namespace {
inline char *base(SlipButtonFace *w) { return reinterpret_cast<char *>(w); }
inline quint8 *flag30(SlipButtonFace *w) { return reinterpret_cast<quint8 *>(base(w) + 0x30); }
inline int *f50(SlipButtonFace *w) { return reinterpret_cast<int *>(base(w) + 0x50); }
inline QTimeLine **tl98(SlipButtonFace *w) { return reinterpret_cast<QTimeLine **>(base(w) + 0x98); }
} // namespace

// 出处:0x005662a0(386B)真身。
void slipButtonBusyStart(SlipButtonFace *slip)
{
	if (*tl98(slip) != nullptr) // @005662ax
		return;
	auto *tl = new QTimeLine(1000, slip); // 0x3e8 @005662c8-d7
	*tl98(slip) = tl;
	tl->setFrameRange(0, 0x3c);           // edx=0x3c @005662de-e8
	tl->setDirection(QTimeLine::Forward); // esi=0 @005662f4
	tl->setLoopCount(0);                  // esi=0 @00566302
	tl->setUpdateInterval(0x10);          // @00566310-15
	QObject::connect(tl, &QTimeLine::frameChanged, slip, [slip](int frame) {
		// 闭包 0x005658e2(55B):+0x50 = frame*6;update @005658f8-0x
		*f50(slip) = frame * 6;
		slip->update();
	});
	QObject::connect(tl, &QTimeLine::finished, slip, [slip]() {
		slipButtonOnDestroyedBusy(slip); // 闭包 0x00565919(已落 SlipButtonAnimation)
	});
	tl->start(); // @0056631x
}

// 前置声明承接(0x00565919 实体在 SlipButtonAnimation.cpp)。
void slipButtonOnDestroyedBusy(SlipButtonFace *slip);

// 出处:0x0056642a(84B)真身。
void slipButtonSetBusy(SlipButtonFace *slip, bool busy)
{
	if (((*flag30(slip) >> 1) & 1) == (busy ? 1 : 0)) // @0056642x
		return;
	*flag30(slip) = static_cast<quint8>((*flag30(slip) & 0xfd) | ((busy ? 1 : 0) << 1)); // @0056643x
	if (!busy) {
		if (*tl98(slip) != nullptr)
			(*tl98(slip))->stop(); // vt+0x20 = QTimeLine::stop @0056644x
		*tl98(slip) = nullptr;
		slip->update(); // @0056645x
		return;
	}
	slipButtonBusyStart(slip); // FUN_005662a0 @0056646x
}
