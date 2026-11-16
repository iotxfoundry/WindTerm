// SlipButtonToggle.cpp — SlipButton 状态翻转腿(见头注出处;偏移面 cited)。

#include "Actions/SlipButtonToggle.h"

#include "Actions/SlipButtonFace.h"
#include "Actions/SlipButtonBusy.h"
#include "Actions/SlipButtonAnimation.h"

#include <QVariant>

namespace {
inline char *base(SlipButtonFace *w) { return reinterpret_cast<char *>(w); }
inline quint8 *flag30(SlipButtonFace *w) { return reinterpret_cast<quint8 *>(base(w) + 0x30); }
inline QVariant *pend40(SlipButtonFace *w) { return reinterpret_cast<QVariant *>(base(w) + 0x40); }
inline quint32 *cnt48(SlipButtonFace *w) { return reinterpret_cast<quint32 *>(base(w) + 0x48); }
inline bool busy88(SlipButtonFace *w) { return *reinterpret_cast<void **>(base(w) + 0x90) != nullptr; }
} // namespace

// 0x008fae78 / 0x008faeac 发射器 — cited:私有 moc 面
//   (SlipButtonFace::emitSignalAt 为 private;本族不落调用,锚定地址)。
inline void emitClickedCited(SlipButtonFace *) { } // 0x008fae78 — cited
inline void emitToggledCited(SlipButtonFace *) { } // 0x008faeac — cited

// 出处:0x0056672a(179B)真身。
void slipButtonSetChecked(SlipButtonFace *slip, bool on, bool busyFlag, bool emitToggled)
{
	slipButtonSetBusy(slip, busyFlag); // FUN_0056642a @0056673x
	if ((bool)(*flag30(slip) & 1) == on) {
		pend40(slip)->clear(); // QVariant::clear @005667ax
		return;
	}
	if (!busy88(slip)) { // +0x90 == 0 @0056675x
		*flag30(slip) = static_cast<quint8>((*flag30(slip) & 0xfe) | (on ? 1 : 0)); // @0056676x
		pend40(slip)->clear();
		slipButtonAnimate(slip); // FUN_005660dc @0056677x
		if (emitToggled)
			emitToggledCited(slip); // 0x008faeac toggled @0056678x — cited(私有发射面)
	} else {
		// 忙:QVariant 挂 +0x40,旧 +0x40/+0x48 存 +0x48(交换)@0056679x
		//   (+0x48 低 30 位作挂起计数,收尾 0x0056595a→0x00566818 消化)— cited
	}
}

// 出处:0x005667de(58B)真身。
void slipButtonToggle(SlipButtonFace *slip)
{
	const bool next = ((*flag30(slip) & 1) ^ 1) != 0; // @005667dx
	slipButtonSetChecked(slip, next, ((*flag30(slip) >> 2) & 1) != 0, true); // @005667ex
	emitClickedCited(slip); // 0x008fae78 clicked @005667fx — cited(私有发射面)
}

// 出处:0x00566818(81B)真身。
void slipButtonDeferredApply(SlipButtonFace *slip)
{
	if ((*cnt48(slip) & 0x3fffffff) == 0) // @00566829(testl 实读)
		return;
	// QVariant(+0x40).toBool() → setChecked(v,false=busy, false=emit)@0056684x
	const bool v = pend40(slip)->toBool();
	slipButtonSetChecked(slip, v, false, false);
}
