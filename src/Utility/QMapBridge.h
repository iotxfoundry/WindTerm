#pragma once

#include <QMap>
#include <QString>
#include <QVariant>

#include <map>
#include <string>

// QMapBridge — `QMap<QString,QVariant>` 与 `std::map<std::string,std::string>`
// 之间的桥接。
//
// 出处:0x00a8991e(998B,自由函数,语料名 `convert_qmapToStdMap`)。
//
// 逐句(实读):
//   `lVar5 = *param_3`(QMap 的 d 指针);
//   遍历:`lVar4 = d->+0x20`,循环条件 `lVar4 != d + 8`
//         —— 即 **QMap 的红黑树中序**;步进用 `QMapNodeBase::nextNode()`
//         (`+0x08` 是 header 节点,所以终点是 `d + 8` 而非 0)。
//   每节点:
//     · **值**取 `QVariant::toString()` → `QString::toUtf8()`;
//     · 键同样走 toString/toUtf8;
//     · 空串特判:`toUtf8()` 结果为空指针时**换成 `DAT_011c5338`**
//       (一个全局空 std::string,避免 malloc 空串);
//     · 插入 `std::map`。
//
// ⇒ 三条可复用事实:
//   1. **这是 std::string 世界的入口**:WindTerm 内部一律 QString/QVariant,
//      但外部库(boost/yaml-cpp/jsoncpp/std)接口都是 std::string,
//      本函数是专门的边界转换点。
//   2. **QMap 的中序终点是 `d + 8`**,不是 `nullptr` —— 因为 `+0x08` 是
//      header 节点。写 `while (n)` 会漏掉/多走一个节点。
//   3. **空串复用全局空 std::string**(`DAT_011c5338`)而不是每个都新建 ——
//      这是 libstdc++ 的 SSO/COW 惯用法,零长度串不分配。
//
// ⚠ 值的类型转换只确认到 `toString()`,**未确认是否所有 value 都当字符串**;
//   若某些 value 是 int/bool,`toString()` 会做字符串化(行为差异在
//   `QVariant::toString` 的转换规则里,不在本函数)。

std::map<std::string, std::string>
qmapToStdMap(const QMap<QString, QVariant> &src);
