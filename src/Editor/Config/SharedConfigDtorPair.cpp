// SharedConfigDtorPair.cpp — SharedConfig(0x18B)dtor 对真身登记。
//
// 出处:FUN_00838f2e(2996B,语料名 TerminalViewConfig_metaObject —— 名不副实)
// 与 FUN_00839ae2(3009B,语料名 TerminalViewConfig_qt_metacast —— 名不副实):
// 两体均以 `*this = &PTR_SharedConfig_qt_metacall_011851b8` 开头,随后对
// +0x10(param_1[2])QMap 做 QVariant 树消偿(qt_array_data_unref(+0x18)
// + QVariant dtor(+0x20),5 层内联展开),deleting 体尾 operator_delete(_,0x18)
// ⇒ sizeof = 0x18。
// 同类判读:与 FUN_005e8f14(50B,CGlobalConfigFace.h 记 SharedConfig dtor)
// 同体异 TU —— 50B 体走 helper,本对把 QMap 树消偿内联(编译单元差异);
// CTerminalConfigDtor.cpp S2 步(0x008a7515-92ba 区)引用的正是同一
// 「换写 qt_metacall vt(0x011851b8)+ QVariant 树消偿」形态。
// SharedConfig 布局(CGlobalConfigFace.h 定案):{vt, QList@+0x08
// (FUN_005e8ed0 消偿), QMap@+0x10(qmap_freetree_variant_nodes 消偿)}。
//
// 铁律 6:6KB 均为 QMap/QString 析构内联展开,不逐句转写,只登记结构
// 与槽位(CTerminalConfigDtor.cpp 判例)。
#include <QList>
#include <QMap>
#include <QVariant>

namespace SharedConfigDtorFace {

// 语料槽位(0x00838f2e 首段实读):
//   +0x08 QList(FUN_005e8ed0 单参消偿);
//   +0x10 QMap<QString,QVariant>(节点:键 BA +0x18 引用消偿 + 值 QVariant
//   +0x20 析构;树递归由 5 层内联展开 + qmap_freetree_variant_nodes 收尾)。
struct Slots {
	QList<void *> m_list8;      // +0x08
	QMap<QString, QVariant> m_map10; // +0x10
};

// ~SharedConfig():0x00838f2e(2996B)真身 = vtable 换写 + m_map10 树全消偿 +
// m_list8 消偿;deleting:0x00839ae2(3009B)真身 = 同体 + operator_delete(_,0x18)。
// 以容器原生析构承载(成员析构即等价),消费接线归 CGlobalConfig/CTerminalConfig 链。

} // namespace SharedConfigDtorFace
