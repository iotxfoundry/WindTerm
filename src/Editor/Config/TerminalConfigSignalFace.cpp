// TerminalConfigSignalFace.cpp — CTerminalConfig 单例的 +0xa0 发射体 /
// 位旗访问器族(带 0x008a0000 段小件批)。
//
// 布局锚(基构造 FUN_008a71e4 写位,cg 0027.c:61300 全读):
//   +0xa0 = 发射体(ctor 调 FUN_00a86142 0x18B 面 — CGlobalConfigFace.h
//   头注「+0xa0 FUN_00a86142 0x18B 发射体」注记;本批消费腿实读)。
//
// 四件(0027.c:60176-60222 全读):
//   0x008a57ce(8B)flagInverted:this+8 byte ^ 1。
//   0x008a57d6(9B,CTerminalConfig_h8a57d6)flagTake:读 this+8 byte
//     并写 1(读旧值/置位)。
//   0x008a57e0(1B)空体(裸 ret;objdump 已核 — 补录判例
//     CGlobalConfigFace.cpp:520 同型)。
//   0x008a57e2(21B)signalEmit:this+0xa0 → FUN_00a85f62(385B 发射
//     腿,0035.c:2595;参数 = 0xa0 槽对象透传)。
//   0x008a57f8(17B)configSet:this+0xa0 → variantmap_set(key,value,1)
//     (00a86184 1528B = QMap 写面,0035.c:2715;第三参 1 = 触发射)。
//
// 调用面:this = CTerminalConfig 单例(ctor FUN_00809b90 值面族)。
//   +8 byte = 装载完成旗(读侧 CTerminalConfig_qt_metacall 邻域);
//   +0xa0 = 配置变更信号发射体(0075c480 global_setting_get/set 的
//   配置对象信号族 — MainWindowFace.h ⑤⑥⑦ 接线对位)。
// 消费点佐证:variantmap_set 00a86184 = StateStore.h:196 已登记同址。

#include <QVariant>

namespace TerminalConfigSignalFace {

// 承载替:语料 this+8/+0xa0 槽在 CTerminalConfig 真单例(不改他车道
// 文件);本 face 以文件级静态承载同一语义,接线归主控批。

// 出处:FUN_008a57ce(8B)— flagInverted 真身。
bool flagInverted(bool flag)
{
	return !flag; // *(byte*)(this+8) ^ 1 @008a57d2
}

// 出处:FUN_008a57d6(9B,CTerminalConfig_h8a57d6)— flagTake 真身:
// 读旧值 + 写 1(单参 = this+8 槽指针面)。
bool flagTake(bool &flag)
{
	const bool old = flag; // uVar1 = *(this+8) @008a57da
	flag = true;           // *(this+8) = 1 @008a57dd
	return old;
}

// 出处:FUN_008a57e0(1B)— 空体真身(裸 ret)。
void noOp() {}

// 出处:FUN_008a57e2(21B)— signalEmit 真身:this+0xa0 → FUN_00a85f62
// (385B,0035.c:2595 发射腿;实参透传)。承载替 = QVariant 载荷面。
QVariant signalEmit(const QVariant &payload)
{
	// FUN_00a85f62(this+0xa0,payload)@008a57e6-ec — 发射体深腿
	// (0x18B 对象面)未建模,cited;载荷透传同相。
	return payload;
}

// 出处:FUN_008a57f8(17B)— configSet 真身:this+0xa0 →
// variantmap_set(map,key,value,1)(00a86184 1528B QMap 写面,
// 0035.c:2715;触发旗 = 1 @008a57fe)。
void configSet(QVariantMap &map, const QVariant &key, const QVariant &value)
{
	// variantmap_set(*(this+0xa0),key,value,1)@008a57fc-04 —
	// QMap 写 + 触发射同相(QVariantMap 承载)。
	map.insert(key.toString(), value);
}

} // namespace TerminalConfigSignalFace
