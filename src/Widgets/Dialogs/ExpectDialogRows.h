#pragma once

#include <QVariant>

// ExpectDialogRows — "自动应答/expect"对话框表格的**两个方向**:装载与写回。
//
// 出处:0x006c37b0(997B,自由函数,语料名 `expectDialog_saveRows`)。
//
// 表格形状:**第 0 列 = 名字(小写)、第 1 列 = 值**;配置键是
// **`<小写名>.path`** 与 **`<小写名>.pass`** 两个成对出现的键。
//
// 逐句(两个分支由宿主里的**两个指针槽**区分):
//   `if (dialog+0xb0 == which)` → **写回方向**(表格 → 映射)
//       rows = 表格行数;
//       逐行:`name = item(row,0)->text().toLower()`
//             `值 = map.value(name + ".path")` / `map.value(name + ".pass")`
//             再 `item->setData(0x100, …)` 与 `setItem(row, 1, …)`
//   `else if (dialog+0xa0 == which)` → **装载方向**(映射 → 表格)
//       map = `FUN_006c7280(data)`;`表格->setRowCount(map.size())`
//       逐键:第 0 列放**键名**、第 1 列放**键值**
//   收尾两句**两方向共用**:`resizeRowsToContents()` + `selectRow(0)`。
//
// ⇒ 四条可复用结论:
//   1. **名字一律转小写再拼键**(`toLower()` 在拼 `.path` 之前)——
//      所以配置里 `Foo.path` 与 `foo.path` 是同一个键(读侧也应按小写处理)。
//   2. **`.path` / `.pass` 是成对的两个键**,不是一条记录的两个字段 ——
//      在配置里它们是**平铺的两个字符串键**。
//   3. 第 0 列(名字)与第 1 列(值)的**列序固定**,两方向一致。
//   4. 行选中固定在第 0 行(`selectRow(0)`),装载后不保留原选择。
//
// ⚠ 两处未复原(已标 cited):
//   · `which` 是**指针身份比较**(`dialog+0xa0` / `dialog+0xb0`),
//     这两个槽的语义(当前表 / 备用表?)**未定**,此处按"哪张表"承接;
//   · `FUN_006c7280`(取映射)与 `s_text_pattern_6be908`(造表格项,第二实参是列号)。

void expectDialogRows(void *dialog, void *which, const QVariant &data);
