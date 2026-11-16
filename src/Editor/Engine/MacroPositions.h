#pragma once

#include <QString>

// MacroPositions — 编辑发生后**平移已记录的位置**(宏/录制/触发器条件里的位置)。
//
// 出处:0x00967588(872B,自由函数,语料名 `macro_parseCondPos`)。
//
// 宿主字段(实读):
//   +0x10 → `QList<QVariantMap>`(每个元素带 `condition` / `position` 两个键)
//   +0x18 / +0x1c → 两个计数
//   +0x20 → **缓存的当前位置**
//
// 逐句(`(host, limitPos, delta)` = 在 limitPos 处发生了长度 delta 的编辑):
//   ① **空门**:`host+0x18 < 1 && host+0x1c < 1` ⇒ `host+0x20 = -1`;直接返回。
//   ② **倒序遍历**列表(从末尾往前,`i = size-1 … 0`):
//        `cond = entry["condition"].toInt()`
//        **只有 `cond == 1` 或 `cond == 2` 的位置才跟着动**(`cond-1 < 2`)
//        `pos = entry["position"].toLongLong()`
//        `if (limitPos < pos)`:
//            `pos += delta`
//            **删除时的下限夹紧**:`if (delta < 0 && pos < limitPos) pos = limitPos`
//            写回 `entry["position"] = pos`
//   ③ 收尾:`delta >= 1` 时先**重算**缓存位置(0x00967576),
//      再 `if (limitPos < host+0x20) host+0x20 += delta`。
//
// ⇒ 四条可复用结论:
//   1. **只平移"严格在编辑点之后"的位置**(`limitPos < pos`)——
//      编辑点本身及之前的不动。
//   2. **只有 condition ∈ {1,2} 的项参与平移**;其余 condition 值原样保留。
//      所以 `condition` 不是布尔,而是**三态以上的选择子**(1/2 = 跟随文本)。
//   3. **删除(delta<0)有下限夹紧**,保证位置不会跑到编辑点之前 ——
//      删除导致的重叠区被压到 `limitPos`,不是负数也不会越界。
//   4. **倒序遍历**是刻意的:一边改 `position` 一边遍历,
//      从后往前改不会影响尚未处理的项(值本身没变,但避免了对"前方"的重新定位)。
//
// ⚠ 三处 cited:`FUN_005a0620`(QList detach)、`FUN_00967576`(重算缓存位置)、
//   键名比较走 `qmap_lower_bound_find`(QMap 查找)。
//   `condition` 的**其余取值语义**未复原。

void shiftRecordedPositions(void *host, qint64 limitPos, qint64 delta);
