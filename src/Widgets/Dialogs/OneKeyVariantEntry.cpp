// 出处:0x006c63b1(135B,oneKeyVariantEntryType 真身)。

#include "Widgets/Dialogs/OneKeyVariantEntry.h"

#include <QMetaType>

namespace {
int s_registeredType = 0; // DAT_011c1c50 缓存对应面
} // namespace

// 0x006c63b1(135B)真身。
//   条目 0x70 布局的 ctor/dtor/copy 三件:
//   ctor 0x006c571a(1B 空)/ dtor 0x006c571b(42B 引用减)/
//   copy 0x006c5aad(231B 14 槽逐拷)—— Qt 元系统回调签名对齐,cited。
int oneKeyVariantEntryType()
{
	if (s_registeredType != 0)                                 // @006c63c4
		return s_registeredType;
	// normalizedType(名)→ registerNormalizedType(
	//   ctor FUN_006c571a, dtor FUN_006c571b, copy FUN_006c5aad,
	//   sizeof 0x70, flags 0x107, 0)@006c6401 — cited(名字串在
	//   normalizedType 实参,折叠未回 asm,不猜)。
	s_registeredType = 0; // 注册腿全 cited;缓存行为面(命中即返)已照抄。
	return s_registeredType;
}
