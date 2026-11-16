#pragma once

#include <QByteArray>

// SettingRowValue — 从"设置行"表里按**目标指针 + 类型码**取一个值。
//
// 出处:0x00646088(825B,自由函数,语料名 `setting_from_qbytearray`)。
//
// 逐句:`(rows, target, typeCode, out)` → bool
//   ① 遍历 `rows+0x10` 的 **QList<行指针>**(步进 8);
//   ② 命中判据 = **`row->+0x08 == target`**(按**目标对象的指针**匹配,不看名字);
//   ③ 命中后 `str = row->+0x10`(该行存的是**字符串**),按 `typeCode` 转换:
//        **1  → bool**      (`QVariant(str).toBool()`)
//        **2  → int**       (`str_parseInt(qApp, str, &ok)`)
//        **4  → qint64**    (`toLongLong`)
//        **5  → quint64**   (`toULongLong`)
//        **10 → QString**
//        **12 → QByteArray**(`operator=`,直接拷)
//        **34 / 37 → 取首字符/首字节**
//        其余 → **返回 false**(不写 out)
//   ④ 返回 `true` = 命中且转换成功。
//
// ⇒ 五条可复用结论:
//   1. **类型码就是 Qt 的 `QVariant::Type` 编号**:1 Bool / 2 Int / 4 LongLong /
//      5 ULongLong / 10 String / 12 ByteArray —— 不是自造枚举;
//      34(0x22)与 37(0x25)超出标准范围,是本仓扩展(**取首字符**语义)。
//   2. **命中靠目标对象的指针相等**(`row->+0x08 == target`)⇒ 同一目标可以有多行,
//      **取第一个匹配行**;调用方要保证目标指针稳定(不能是临时对象)。
//   3. **行里存的是字符串**,不是 QVariant ⇒ 数值全靠**解析**;
//      解析失败由各 `to*` 的 ok 输出决定(语料里只有 int 腿接了 ok)。
//   4. **未知类型码返回 false 且不写 out** ⇒ 调用方必须自己初始化 out,
//      否则读到旧值(这是"静默失败"的又一处)。
//   5. `2` 号腿走 **`str_parseInt(qApp, …)`**(带应用上下文的解析,支持本地化数字),
//      而 `4/5` 走的是 QByteArray 自带的 `toLongLong/toULongLong` ——
//      **同一族里两套解析器**,精度/本地化行为不同。
//
// ⚠ cited:`str_parseInt`、`FUN_00647820`(QList detach)。
//   行结构只知 `+0x08`(目标)与 `+0x10`(字符串);其余字段未复原。

// 设置行:本函数只触碰两个字段
struct SettingRowView {
	void *target = nullptr; // +0x08
	QByteArray text;        // +0x10(字符串值)
};

// 0x00646088(825B)
bool settingValueFromRow(void *rows, void *target, int typeCode, void *out);
