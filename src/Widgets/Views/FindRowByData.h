#pragma once

#include <QVariant>

// FindRowByData — 按**自定义角色**从选中项里取数据并分派(视图层小工具)。
//
// 出处:0x0055487c(933B,自由函数,语料名 `view_findRowByData`)。
// 实参:`(view, kind, src?)` —— `kind` ∈ {0,1,2}。
//
// 逐句:
//   ① 取一个**索引列表**(`view->vtable[+0x2c8]()`,即"当前选中的索引"),
//      逐个处理;
//   ② 每项:`payload = index->+0x10`;`value = payload->vtable[+0x90](index, **0x102**)`
//      ⇒ **角色 0x102(= UserRole+2)** 是本仓"行数据"的固定角色号
//      (与 `ItemDecoratorScript` 的 0x101/0x107 同一族,但**不是同一个**)。
//   ③ 按 `kind` 分派:
//        **0** → `FUN_008c52fa(value)` 取某对象,再 `FUN_0091abec(对象, value)`;
//        **1** → `dynamic_cast` 成编辑器类,再 `s_text_trimTrailingWhitespaceOnSave_5e2382`
//                (语料名误导,实为"取文本"一类的取值器);
//        **2** → `dynamic_cast` 成另一类,**把 value 转 int** 后交给
//                `FUN_00695796(单例 DAT_011c1a00, 对象, 行号)`。
//
// ⇒ 四条可复用结论:
//   1. **三个 kind 对应三种"选中项"语义**:0 = 文件/条目、1 = 可编辑文本、2 = 行号;
//      三者取的是**同一个角色 0x102**,只是解释方式不同。
//   2. **角色号是本仓约定**,不是 Qt 标准 Role:
//      0 = 显示、**0x101 = 副标题**、**0x102 = 行数据**、**0x107 = 附加数据**。
//   3. 索引列表来自 **vtable +0x2c8**,即"选中索引"由视图自己提供,
//      本函数不区分 selectedRows 还是 selectedIndexes。
//   4. 整个函数**只读不写**:不改模型、不改选中。
//
// ⚠ cited:0x008c52fa / 0x0091abec / 0x00695796、`dynamic_cast` 的两个目标类
//   (0119e610 / 011a8310,类名未复原)、vtable +0x2c8 的取值器。

enum class RowPickKind { FileEntry = 0, Text = 1, LineNumber = 2 };

// 0x0055487c(933B)
void forEachSelectedRowData(void *view, RowPickKind kind, void *src);
