#pragma once

#include <QString>

// QuickCommandLabel — 快捷命令标签的**生成**(名字 + 颜色标签 + 随机挑一个)。
//
// 出处:0x0080a992(941B,自由函数,语料名 `quickcmd_makeLabel`)。
//
// 逐句:`(themeHost, group)` → 返回 `"<名>::session"` 或空串
//   ① `list = 取列表(themeHost, "session")`(QStringList,实参字面 "session");
//   ② **抽标签**:逐个元素,若其中 `-` 的位置 > 0 → 取 `-` 之后的部分作为 tag;
//   ③ `tags.removeDuplicates(); tags.sort();` —— **去重后排序**;
//   ④ 标签表空 → **返回空串**(不报错);
//   ⑤ 选 tag:
//        `group == "Quick"` → **固定用 `"deeppink"`**(字面实读);
//        其余               → `tag = tags[qHash(group) % tags.size()]`;
//   ⑥ `filtered = list.filter(tag)`(含该子串的项);
//   ⑦ `filtered` 非空 → `out = QString("%1::%2").arg(随机一项, "session")`;
//      空 → 返回空串。
//
// ⇒ 五条可复用结论:
//   1. **"Quick" 是特例组**:它的标签写死 `deeppink`,不参与哈希选择。
//   2. **名字是随机挑的**(`QRandomGenerator`),**不是第一个** ——
//      所以同一组每次调用标签可能不同。
//   3. **哈希选择用 `qHash(QString)`**:Qt5 的 qHash 带**进程随机种子**
//      ⇒ 非 Quick 组选中的 tag **每次启动可能不同**(同一次运行内稳定)。
//      这是"看起来随机但不该依赖"的典型,别写测试断言具体值。
//   4. 后缀 `"::session"` 是**固定常量**,与列表来源名同名 —— 即
//      `<名>::<来源>` 的二级命名约定。
//   5. 整条链**全程容错**:标签空、过滤空都只返回空串。
//
// ⚠ cited:`FUN_00756872`(取列表)、`QStringList::filter`/`removeDuplicates`/`sort`。
//   语料里 `-` 抽取的循环被 Ghidra 展开成跨元素的形式,此处按"逐项取 `-` 之后"
//   落 —— 与 `right()` 的实参互证,但**未回 asm 核**。

QString quickCommandLabel(void *themeHost, const QString &group);
