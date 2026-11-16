// CGlobalConfigBaseCtor.cpp — CGlobalConfig 基构造真身登记
// (带 0x008a0000 段:0x008a71e4)。
//
// 出处:FUN_008a71e4(503B)— 基构造真身(0027.c:61300 全读;
// CEditorConfig ctor 005df8ae 39B / CTerminalConfig ctor 00809b90
// 432B 首句同址 — CGlobalConfigFace.h 头注判例)。
// 语料序(asm 0x008a71e4-0x008a73f5):
//   S1 *this = &PTR_CGlobalConfig_vt14_01192550;
//   S2 this[2]/[3](+0x10/+0x18)互指哨兵:this[3] = this+2、
//      this[2] = this+2(@008a71e8-f0;链表哨兵环);
//   S3 this[4](+0x20)= 0(@008a71f4);
//   S4 ushort 位清:local_48 & 0xf000(@008a720x — Qt QObject flags 位);
//   S5 FUN_008aabae(this+5,+0x28 groups handler:QVariant 槽缺省拷)
//      → this[5] = &PTR_SharedConfigHandler_vt9_01192530(@008a7251
//      调用点覆写 vt9;BA 引用清偿 @008a7364-82);
//   S6 FUN_008aabae(this+0xc,+0x60 views handler)→ this[0xc] =
//      vt9 同序(@008a72a9-e2);
//   S7 this[0x13](+0x98)= FUN_008ace72(QMapDataBase::shared_null
//      换写,@008a73xx 区 — RecentListAccessors.h 判例);
//   S8 this[0x14](+0xa0)= FUN_00a86142 发射体 0x18B 面
//      (@008a73xx;CGlobalConfigFace.h 头注「+0xa0 FUN_00a86142」)。
// 消费点:FUN_005df8ae(CEditorConfig ctor)@0019.c:15734 全读;
//   FUN_00809b90(CTerminalConfig ctor)@0025.c:43201;
//   析构对偶 = FUN_008a7406(CTerminalConfigDtor.cpp 五段序)。
// 注(铁律:不改已落文件):CGlobalConfigFace 构造已按 face 壳承载
//   (不落 +0x10/+0x18/+0x98/+0xa0 字段族);本文件 = 503B 地址的
//   真身登记(SlotLayout + construct 面),接线归主控批。

namespace CGlobalConfigBaseCtorFace {

// 语料槽位(0x008a71e4 写位实读;0x8 步进索引 = 字节偏移/8):
//   [0] vptr、[2]/[3] 链表哨兵(+0x10/+0x18)、[4] +0x20 旗、
//   [5] +0x28 groups handler、[0xc] +0x60 views handler、
//   [0x13] +0x98 recent QMap、[0x14] +0xa0 发射体、[0x15] +0xa8 QList。
struct Slots {
	void *sentinel = nullptr;   // [2]+[3]:ctor 互指 this+0x10
	quint32 flags0x20 = 0;      // [4]
	void *groupsHandler = nullptr; // [5](vt9 覆写 @008a7251)
	void *viewsHandler = nullptr;  // [0xc](vt9 覆写 @008a72e2)
	void *recentMap = nullptr;     // [0x13](shared_null @008ace72)
	void *emitter0xa0 = nullptr;   // [0x14](FUN_00a86142 0x18B)
	void *entriesList = nullptr;   // [0x15](shared_null,子类 ctor)
};

// 出处:FUN_008a71e4(503B)— construct 真身(S1-S8 如头注;handler
// 构造 = FUN_008aabae(187B,已落 CGlobalConfigFace.cpp 注记面)+ 调用点
// vt9 覆写;+0x98 = FUN_008ace72;+0xa0 = FUN_00a86142 发射体)。
void construct(Slots &s, void *self)
{
	s.sentinel = static_cast<char *>(self) + 0x10; // S2:this[3] = this+2
	s.flags0x20 = 0;                               // S3
	// S5/S6 handler 构造(FUN_008aabae ×2 + vt9 覆写):
	s.groupsHandler = nullptr; // 构造后非空(承载替 — 真树归 face 域)
	s.viewsHandler = nullptr;
	s.recentMap = nullptr;     // S7:shared_null 换写
	s.emitter0xa0 = nullptr;   // S8:FUN_00a86142 产物(未建模,cited)
	s.entriesList = nullptr;   // 子类 ctor 腿([0x15] shared_null)
}

} // namespace CGlobalConfigBaseCtorFace
