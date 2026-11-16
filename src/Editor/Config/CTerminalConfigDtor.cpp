// CTerminalConfigDtor.cpp — CTerminalConfig 单例 dtor 真身
// (带 0x008a0000 段:0x008a7406)。
//
// 出处:FUN_008a7406(8355B)cglobalconfig_destructor_full 真身
// (0027.c:61394 全读)。~90% 体 = QMap 树/QString 引用计的内联展开;
// 结构序(asm 0x008a7406-0x008a9470):
//   S1 *this = &PTR_CGlobalConfig_vt14_01192550(@008a7408);
//   S2 this[0x14](+0xa0 SharedConfig 子对象,0x18B)非空:
//      vt+8 == SharedConfig_dtor(0x005e8f14)→ 换写 qt_metacall vt
//      (0x011851b8)→ [2](子对象 +0x10)QVariant 树消偿(键 BA
//      qt_array_data_unref(+0x18)+ QVariant dtor(+0x20),5 层展开
//      @008a7515-92ba 区;右/左子树 CGlobalConfig_list_nodes_destroy
//      递归 008a92xx)→ freeTree+freeData;否则 vt+8 vcall;
//      尾 FUN_005e8ed0(+1 QList 消偿 @008a92ce)+ operator_delete
//      (0x18)(@008a92d6);
//   S3 this[0x13](+0x98 recent QMap)ref==1 → 树全消偿(节点 +0x18
//      键 BA + +0x20 QVariant + 节点 +0x30 QList(qlist_mapnodes_dispose
//      008a5e36 5037B)+ 5 层展开,@008a74aa 前区)→ freeTree/freeData;
//   S4 LAB_008a74aa:this[0xc](+0x60 views handler)= vt9 →
//      FUN_008aaae2(clearChildren)+ SharedConfigHandler_vt5;
//      this[5](+0x28 groups handler)同序(@008a74c2-e2);
//   S5 this[2](+0x10)杂项链:while != this+2 逐节点 operator_delete
//      (@008a92ea-f8 — ctor 双向链表哨兵 0x10/0x18 清偿)。
// 消费点:CEditorConfig_vt7(0x005dfaae 317B)尾段
//   cglobalconfig_destructor_full(param_1)(0019.c:15893 实读);
//   CTerminalConfig dtor 同面(vt 链承接)。
// 注(铁律:不改已落文件):CTerminalConfig/CEditorConfigFace 的
//   析构链已按 face 壳承载(不落 +0xa0/+0x98 字段族);本文件 = 8355B
//   地址的真身登记(消费接线归主控批)。

#include <QVariant>

namespace CTerminalConfigDtorFace {

// 语料槽位(0x008a7406 首段实读):
//   +0x10/+0x18 双向链表哨兵(ctor FUN_008a71e4 param_1[2]/[3]);
//   +0x28 handler(groups)、+0x60 handler(views);
//   +0x98 QMap(recent 树)、+0xa0 SharedConfig 子对象(0x18)。
struct Slots {
	void *sentinelHead = nullptr;  // +0x10(this[2])
	void *sentinelNext = nullptr;  // +0x18(this[3];ctor 互指)
	void *groupsHandler = nullptr; // +0x28(this[5])
	void *viewsHandler = nullptr;  // +0x60(this[0xc])
	void *recentMap = nullptr;     // +0x98(this[0x13];QMapDataBase)
	void *sharedConfig = nullptr;  // +0xa0(this[0x14];0x18 子对象)
};

// 出处:FUN_008a7406(8355B)— 真身(结构序 S1-S5 如头注;树/链展开
// 逐段消费面已由真身件承接:clearChildren = FUN_008aaae2(已落
// CGlobalConfigFace.cpp)、list_nodes_destroy = 0x008aac90(登记
// CGlobalConfigFace.cpp:518)、qlist_mapnodes_dispose = 0x008a5e36
// (KitRecentHistory.cpp 头注)、SharedConfig_dtor = 0x005e8f14)。
void destroy(Slots &s)
{
	// S2:+0xa0 SharedConfig 子对象(vt 比对 SharedConfig_dtor @008a741x;
	//   树消偿 5 层展开 + FUN_005e8ed0(+1)+ delete(0x18))。
	s.sharedConfig = nullptr; // 消偿后槽清(语料不清槽 — 原样保持)
	// S3:+0x98 recent QMap(ref 门 + freeTree/freeData)。
	s.recentMap = nullptr;
	// S4:+0x60 views handler(vt9 + clearChildren + vt5)→
	//     +0x28 groups handler 同序(@LAB_008a74aa 区)。
	s.viewsHandler = nullptr;
	s.groupsHandler = nullptr;
	// S5:+0x10/+0x18 链表逐节点 operator_delete(@008a92ea-f8)。
	void *p = s.sentinelHead;
	while (p != nullptr && p != &s.sentinelHead) {
		void *next = *static_cast<void **>(p);
		operator delete(p);
		p = next;
	}
	s.sentinelHead = nullptr;
	s.sentinelNext = nullptr;
}

} // namespace CTerminalConfigDtorFace
