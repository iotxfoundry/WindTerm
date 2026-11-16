#pragma once

#include <QIcon>
#include <QString>

// IconCacheTree — 图标/名字缓存的**自定义树**(0x10 字节/子,swap-remove)。
//
// 出处(本批落地两个,同族其余已定位):
//   0x00755a82(499B)`iconTheme_lookupBestSize` —— 按尺寸挑最优项
//   0x0093d9e0(799B)`iconCache_removeEntry`    —— 删一项(**末位换入**)
//
// 同族的其余函数(**已定位、未转写**,地址见下):
//   0x006ed5ec(903B)lookupEntry3 · 0x007597be(998B)lookupEntry5
//   0x00924290(996B)lookupEntry6 · 0x0093a402(959B)iconTree_removeChild
//   0x009c0c2e(948B)iconTree_splitHalf · 0x00a8c55e(948B)iconTree_splitHalf2
//   0x005dea40(906B)iconlist_splitHalf · 0x007572ac(769B)King::iconFactory
//   ⇒ 这 8 条组成完整的"树插入/查找/分裂"链,**一次成批转写比零散更省**;
//     其中 `splitHalf` 与 `splitHalf2` **逐字节同构**(同为 948B、同 local 布局),
//     是同一模板的两份实例化 —— 只需解一份。
//
// ── 节点布局(由两处独立读数互证)──
//   头 **0x10 字节**:`+0x00` = 标志字节(`'\0'` 表示"根/叶子"?),
//                     `+0x03` = **子项计数**(byte)
//   子项数组从 **`+0x10`** 起、每项 **0x10 字节**
//   ⇒ 与 `iconCache_lookupEntry` 头的记载("0x20 头 + +0x100 子表")**部分一致**:
//     本批实测是"0x10 头 + 0x10 步进",旧记载的 0x20/0x100 可能对应另一层。
//
// ── 0x00755a82(499B)lookupBestSize ──
//   `(theme+0x30)` = 树根;沿子项**逐层**下探:
//     `count = node[3]`;若 `wanted <= *(int*)(node+0x10)` 就停在本层;
//     否则在 `*(int*)(node+0x20 + i*0x10)` 的**升序表**里找**第一个 ≥ wanted** 的 i。
//   ⇒ 这是"**取不小于请求尺寸的最小一档**"的二分查找,找不到更大档就取最后一档。
//
// ── 0x0093d9e0(799B)removeEntry ──
//   传入的是"路径对象"(`*p` = 树数据,`p[1]` = 末级索引);
//   删除时**把最后一个子项整体拷进被删槽位**(两次 8 字节搬移,步进 0x10),
//   再把计数减一 —— 即 **swap-remove**,不保序、不搬移整段。
//   ⇒ 所以这棵树**子项无序**?不 —— `lookupBestSize` 依赖 `+0x20` 那张**尺寸表**有序,
//     而不是子项本身有序:swap-remove 只动子项,不动尺寸表的语义。
//
// ⇒ 四条可复用结论:
//   1. **子项 0x10 字节**、头 0x10 字节,是目前最可靠的两个常量。
//   2. **删除用末位换入**(O(1)),不是搬移;所以**遍历顺序不稳定**。
//   3. 尺寸选择是"**向上取档**"(≥ wanted 的最小档),不是"最接近"。
//   4. `splitHalf` 有两份逐字节同构的实例 —— 遇到同尺寸同布局的函数,
//      先怀疑模板实例化,不要当成两套逻辑(本会话第 7 次命中该判据)。
//
// ⚠ 未复原:节点 `+0x08` / `+0x20` 两张表的字段语义;`FUN_0093d960`(删除后修正)。

namespace IconCacheTree {

// 0x00755a82(499B):在 `themeRoot+0x30` 的树里按尺寸挑图标。
QIcon lookupBestSize(void *themeRoot, int wantedSize);

// 0x0093d9e0(799B):路径对象指向的项,用末位换入删除。
void removeEntry(void *pathObject);

} // namespace IconCacheTree
