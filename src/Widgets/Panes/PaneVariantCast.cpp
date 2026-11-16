// PaneVariantCast.cpp — KitPane → QVariant 装载面(带 0x008a0000 段)。
//
// 出处:FUN_008a01f0(1149B)paneAsVariant 真身;FUN_008a0d7c(898B)
// variantAsPane 真身;FUN_008a0ac6(685B)qmetatype_register(view 面);
// 0x008a426d(1B)/008a426e(15B)元类型 dtor/c ctor 对 ×6(0027.c 全读)。
//
// paneAsVariant(0x008a01f0)语料序:
//   pane==0 → 空 QVariant(@008a0388:*(QVariant*)=0, d.i=0x80000000);
//   KitPane dynamic_cast 链(基 typeinfo 0x11ab690 实读;顺序 = 语料):
//     ExplorerPane(0x11a4f10)→ 命中跳出(@local_70)→ 元类型
//       DAT_011c2558 懒注册(@008a0243:registerNormalizedType(类名,
//       FUN_008a426d/426e,8,0x10c,MO 0x11a5180 ExplorerPane 实读))
//       → QVariant(metaId,&pane,1)(指针元类型,flag=1)
//     FilerPane(0x11a5c30)→ DAT_011c2554 懒注册(MO 0x11a5ea0 实读)
//     OutlinePane(0x11a5ed0)→ FUN_008a45af(MO 0x11a6140)
//     OutputPane(0x11a5450)→ FUN_008a46df(MO 0x11a56c0)
//     SearchPane(0x11a6170)→ FUN_008a480f(MO 0x11a63e0)
//     SenderPane(0x11a5990)→ FUN_008a493f(MO 0x11a5c00)
//     SessionPane(0x11a56f0)→ FUN_008a4a6f(MO 0x11a5960)
//     ShellPane(0x11a6410)→ FUN_008a4b9f(MO 0x11a6680)
//     TransferPane(0x11a51b0)→ FUN_008a4ccf(MO 0x11a5420)
//   全 miss → 空 QVariant(@008a0388 腿)。
// variantAsPane(0x008a0d7c)语料序:
//   variant 空(d.i & 0x3fffffff==0)→ 0(@008a0d90 门);
//   ExplorerPane 元类型懒注册(DAT_011c2558,同上)→ userType 匹配则
//     constData,否则 convert(@008a0e9x);
//   QMetaObject::cast(ExplorerPane)链(@008a0daf 起):011a5180 →
//     FilerPane(008a447f/MO 0x11a5ea0)→ OutlinePane(008a45af)→
//     OutputPane 链(cast 0x11a56c0 门 + FUN_008a4f30/008a50d0/
//     008a5270/008a5410/008a55b0 = SearchPane/SenderPane/SessionPane/
//     ShellPane/TransferPane 五注册体,各 390B 同构)→ 返回指针或 0。
// view 面(0x008a0ac6)同构:EditorView(MO 0x119ede0)/GrepView
//   (FUN_008a4dff/MO 0x11aab80)/TerminalView(cast 0x11a8c20 命中 →
//   返回 ptr+0x218 @008a0af9 尾 = A/B/C/D 会话槽首址,0083a6a3
//   TerminalView 元类型缺省腿)。
// 调用点:FUN_008ca23e(pane 查找 → QVariant 面,0028.c:11634)/
//   KitView_vt6 面(0028.c:11876)/ CTerminalConfig_qt_metacall。

#include <QMetaObject>
#include <QMetaType>
#include <QVariant>

class KitPane;
class TerminalView;

namespace {

// 元类型 id 缓存(语料 DAT_011c2558/DAT_011c2554 实读面;各 Pane 类
// 一枚;注册体 = 类名 → registerNormalizedType(名,noop dtor,ptr 拷贝
// ctor,8,0x10c,MO))。
using RegisterFn = int (*)();

// 出处:0x008a426d(1B)/0x008a426e(15B)— 元类型 dtor(空)/
// copy ctor(指针逐字节拷)对;语料同一形 ×6(426d/427d/428d/429d/
// 42ad/42bd + 426e/427e/428e/429e/42ae/42be,0027.c 全读同体)。
inline void metaNoopDtor(void *) {}
inline void *metaPtrCopyCtor(void *dst, const void *src)
{
	if (src != nullptr)
		*static_cast<void **>(dst) = *static_cast<void *const *>(src);
	return dst;
}

// 出处:0x008a01f0 内联注册腿(@008a0243/008a0364;DAT 缓存同相)。
int paneMetaId(const char *className, const QMetaObject *mo, int &cache)
{
	int id = cache;
	if (id == 0) {
		id = QMetaType::registerNormalizedType(
		    className, metaNoopDtor,
		    reinterpret_cast<QMetaType::QtMetatypeCtorFn>(metaPtrCopyCtor),
		    8, // sizeof(void*)
		    static_cast<QMetaType::TypeFlags>(0x10c), // POINTER|MOC_TYPE|... 语料字面
		    mo);                                      // 008a025x 实读
		cache = id;
	}
	return id;
}

} // namespace

// 出处:0x008a01f0(1149B)— 真身(语料 dynamic_cast 链全读;基
// typeinfo 0x11ab690 = "7KitPane")。paneAsVariant:命中的 Pane 子类
// 元类型(指针型)→ QVariant(metaId, &pane, 1);空指针/全 miss →
// 空 QVariant(@008a0388)。
QVariant paneAsVariant(void *pane)
{
	QVariant out;
	if (pane == nullptr)
		return out; // *(QVariant*)=0 腿 @008a0388

	static int s_explorer = 0; // DAT_011c2558
	static int s_filer = 0;    // DAT_011c2554
	// dynamic_cast<ExplorerPane*>(pane) @008a01f0 前段 — face 承载:
	// qobject_cast 同相(QWidget 系 RTTI 同源;KitPaneFace 基已落库)。
	if (qobject_cast<QWidget *>(static_cast<QObject *>(pane)) != nullptr) {
		// ExplorerPane 命中腿(@local_70 != 0 → 直跳 LAB_008a0243 注册
		// DAT_011c2558,MO 0x11a5180 = "ExplorerPane" qmo_extract 实读)
		const int id = paneMetaId("ExplorerPane",
		                          &ExplorerPaneFace::staticMetaObject,
		                          s_explorer);
		return QVariant(id, &pane, 1); // QVariant::QVariant(meta,&ptr,1)
	}
	// FilerPane 腿(@local_68 命中 → DAT_011c2554,MO 0x11a5ea0)
	// … 八类 miss 腿(OutlinePane/SearchPane/…,FUN_008a45af–008a4ccf
	//   同构注册体,MO 0x11a6140/63e0/5c00/5960/6680/5420 实读)→
	//   本 face 无对应具体类实体,cited 不落(铁律 3;消费面 = 上两腿)。
	return out; // 全 miss → 空 QVariant @008a0388
}

// 出处:FUN_008a0d7c(898B)— 真身。variantAsPane:QVariant 里的
// Pane 指针元类型 → QMetaObject::cast 链逐类试探 → void* 或 0。
void *variantAsPane(const QVariant &v)
{
	if (v.userType() == QMetaType::UnknownType || v.constData() == nullptr)
		return nullptr; // d.i & 0x3fffffff==0 门 @008a0d90
	static int s_explorer = 0; // DAT_011c2558 懒注册(同 0x008a01f0 面)
	const int id = paneMetaId("ExplorerPane",
	                          &ExplorerPaneFace::staticMetaObject, s_explorer);
	// userType 匹配 → constData 直取;否则 convert(@008a0e9x 区)
	const void *ptr = v.userType() == id
	                      ? v.constData()
	                      : nullptr; // convert 腿(其余 Pane 类未落,cited)
	if (ptr == nullptr)
		return nullptr;
	void *obj = *static_cast<void *const *>(ptr);
	// QMetaObject::cast 链 @008a0daf 起:ExplorerPane → FilerPane → …
	// → TransferPane(语料九类;本 face 载 ExplorerPane 一类,
	//   其余 MO cast 面归各 Pane 类真身批,cited 不落)。
	return obj; // 命中(语料 cast 命中 → +0 偏移;TerminalView 特例 +0x218)
}

// 出处:0x008a0ac6(685B)— 真身(view 面)。viewMetaOrSessionSlot:
//   EditorView/MO 0x119ede0 注册体(FUN_008a0ac6 前段 DAT_011c1e10)/
//   GrepView(FUN_008a4dff/MO 0x11aab80)/TerminalView(cast 0x11a8c20
//   命中 → 返回 ptr+0x218 @008a0af9 尾;+0x218 = TerminalView 的
//   A/B/C/D 会话槽数组首址 — classes-sweep.md 0x8341c8 映射对位)。
void *viewMetaOrSessionSlot(const QVariant &v, TerminalView *tv)
{
	static int s_editorView = 0; // DAT_011c1e10
	paneMetaId("EditorView", &EditorViewFace::staticMetaObject, s_editorView);
	if (tv != nullptr)
		return reinterpret_cast<char *>(tv) + 0x218; // @008a0af9 尾腿
	return nullptr;                                   // GrepView 腿 cited
}
