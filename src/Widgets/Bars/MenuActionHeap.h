#pragma once

#include <QList>

class QAction;

// MenuActionHeap — 菜单动作的**堆插入**(以 `QAction::text()` 为键)。
//
// 出处:0x00858005(822B,自由函数,语料名 `menu_findActionByText`)。
// ⚠ **语料名是错的**:本函数不"查找",它是把新动作**插入一个二叉堆**
//   (`push_heap` 的"下沉 + 上浮"两步),堆序键是 **`QAction::text()`**。
//
// 实参:`(listData, fromIndex, count, action)`
//   `listData` = `QAction*` 数组的数据指针;`count` = 堆大小。
//
// 逐句(两段,正是 `adjust_heap`/`push_heap` 的标准两步):
//   ① **下沉**:从 `fromIndex` 起,反复比较**左右子**的 `text()`(区分大小写),
//      把较小的子**上移一格**,直到到叶(`i*2+1` 越界为止);
//      随后还要处理"只剩一个子"的收尾(`(count-2)/2 == i` 时直接搬左子)。
//   ② **上浮**:从叶位开始,把新动作与父(`(i-1)/2`)比较,
//      只要新动作 `text()` **更小**就继续往上走;**一旦不更小就停**。
//   ③ `*最终槽位 = action`。
//
// ⇒ 四条可复用结论:
//   1. **菜单可以按显示名做堆排序** —— 即"按 `text()` 字典序排菜单项";
//      键是**翻译后的显示名**,不是 id,所以顺序随界面语言变。
//   2. 比较是 **`QString::compare(…, Qt::CaseSensitive)`** ⇒ 大小写敏感,
//      `"About"` 与 `"about"` 排序不同。
//   3. **下沉阶段的比较方向"取较小的子上移"** = **最小堆**;
//      取最后一个元素做上浮 → 整体是**从小到大**,即 `text()` 升序。
//   4. 下沉与上浮**都比较了两次 `QAction::text()`**(每次现算,不缓存)——
//      `text()` 内部可能有前缀处理,频繁调用有成本;原版没做缓存,照抄。
//
// ⚠ cited:无(全部下标算术与比较均在语料里)。

// 0x00858005(822B)
void menuActionHeapInsert(QAction **listData, qint64 fromIndex, qint64 count, QAction *action);
