// FindEngineLegs.cpp — 引擎链真身(批519)。
// 宿主/索引契约与出处总表见 FindEngineLegs.h;信号名 = KitWindow
// smeta 0x011ab660 串表实读(6 viewClosing / 7 viewClosed / 11 viewRemoved)。
#include "Editor/Engine/FindEngineLegs.h"

#include <QByteArray>
#include <QMetaObject>
#include <QMetaType>

#include "Windows/Kit/KitGroupFace.h"
#include "Widgets/Views/GrepView.h"

namespace {

// 出处:0x007701b2(1B `ret`)/0x005ec528(1B `ret`)元类型 dtor noop
//   实读;ctor 对 0x007701b3/0x005ec529(15B,`if (src) *dst = *src;`
//   指针逐字节拷,两处语料实读同体);0x00554362/0x00554363 同族。
inline void engineMetaNoopDtor(void *) {}
inline void *engineMetaPtrCopyCtor(void *dst, const void *src)
{
	if (src != nullptr)
		*static_cast<void **>(dst) = *static_cast<void *const *>(src);
	return dst;
}

// 出处:0x008a0746-008a07f8 / FUN_0083a6a3(285B,0026.c:28657)注册腿
//   通用形:名 = smeta className;size 8 = sizeof(void*);flags 0x10c
//   语料字面;静态 id 缓存 = 语料 DAT_011c1e10/DAT_011c1e0c/DAT_011c1e08/
//   DAT_011c13c0 同相。同构落地面见 PaneVariantCast.cpp paneMetaId。
int engineMetaId(const QMetaObject *mo, int &cache)
{
	int id = cache;
	if (id == 0) {
		id = QMetaType::registerNormalizedType(
		    QByteArray(mo->className()), engineMetaNoopDtor,
		    reinterpret_cast<QMetaType::QtMetatypeCtorFn>(engineMetaPtrCopyCtor),
		    8, // sizeof(void*)
		    static_cast<QMetaType::TypeFlags>(0x10c),
		    mo);
		cache = id;
	}
	return id;
}

} // namespace

// 0x008a067e(798B,0027.c:56973)真身;cast 腿分段见注。
// 空 QVariant 语料形态 = *(QVariant*)=0 + d 位 0x80000000(@008a081c;
//   0x008c5c16 close() 引擎腿同形 @008c5cee-40)→ 以 QVariant() 承载。
QVariant engineViewVariant(const KitView *view)
{
	if (view == nullptr)
		return QVariant(); // @008a081c
	// 语料序 dynamic_cast(源型 0x011925c8 = KitView):
	// EditorView 腿(0x119e610,+0x100 hint;MO 0x119ede0,DAT_011c1e10)
	//   @008a06ax — EditorView 面未入库(RTTI '10EditorView' od 实读)
	//   → cited(铁律 3,不强翻)。
	// GrepView 腿(0x11aa3d0,+0x100 hint;MO 0x11aab80,DAT_011c1e0c)
	//   @008a06c8-dx:
	if (GrepView *grep = dynamic_cast<GrepView *>(const_cast<KitView *>(view))) {
		static int s_grepView = 0; // DAT_011c1e0c
		const int id = engineMetaId(&GrepView::staticMetaObject, s_grepView);
		return QVariant(id, &grep, 1); // QVariant::QVariant(metaId,&ptr,1)
	}
	// TerminalView 腿(0x11a8310,+0x218 hint;id = FUN_0083a6a3,
	//   MO 0x11a8c20,DAT_011c1e08)@008a070x — 本仓 TerminalView 面与
	//   KitView 面无继承相接,dynamic_cast 不可表达 → cited(+0x218
	//   会话槽腿另见 PaneVariantCast.cpp viewMetaOrSessionSlot)。
	return QVariant(); // 全 miss → 空 QVariant @008a081c
}

// FUN_0089e148(350B,0027.c:55633)真身:组指针按 KitGroup smeta
//   (0x011ab360;KitGroupFace.h RTTI/class 实读)注册的指针元类型包装。
QVariant engineGroupVariant(void *group)
{
	if (group == nullptr)
		return QVariant(); // *(QVariant*)=0 + 0x80000000 @0089e15x
	static int s_kitGroup = 0;  // DAT_011c13c0
	const int id = engineMetaId(&KitGroupFace::staticMetaObject, s_kitGroup);
	return QVariant(id, &group, 1); // QVariant::QVariant(metaId,&ptr,1) @0089e174
}

// FUN_0091b2a4(42B,0030.c:11530)— 语料体:
//   QMetaObject::activate(kitWindow,&PTR_staticMetaObject_011ab660,6,
//   {nullptr,&view})。KitWindowFace 无 Q_OBJECT/signals 段(13 信号仅
//   注释契约)→ smeta 无源可引,发射体 cited;索引契约 6 = viewClosing
//   (串表实读),face 声明后回填。
void kitWindowEmitViewClosing(QObject *kitWindow, const QVariant &view)
{
	Q_UNUSED(kitWindow);
	Q_UNUSED(view);
}

// FUN_0091b2ce(42B,0030.c:11545)— 同族:activate(...,7,{nullptr,&view});
//   7 = viewClosed(串表实读)→ cited,face 声明后回填。
void kitWindowEmitViewClosed(QObject *kitWindow, const QVariant &view)
{
	Q_UNUSED(kitWindow);
	Q_UNUSED(view);
}

// FUN_0091b376(47B,0030.c:11605)— 同族:activate(...,0xb,
//   {nullptr,&view,&group});0xb = viewRemoved(串表实读;第二参 =
//   FUN_0089e148 组包装或空 QVariant @008c5cee)→ cited,face 声明后回填。
void kitWindowEmitViewRemoved(QObject *kitWindow, const QVariant &view,
                              const QVariant &group)
{
	Q_UNUSED(kitWindow);
	Q_UNUSED(view);
	Q_UNUSED(group);
}
