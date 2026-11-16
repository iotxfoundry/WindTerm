#pragma once

#include <QIcon>
#include <QString>

// IconCacheTree — 图标/名字缓存背后的 **B 树**(key = QString)。
//
// 出处(本批落地两条,同族其余已定位):
//   0x007597be(998B)`iconCache_lookupEntry5` —— **插入/查找**(带分裂)
//   0x0093d9e0(799B)`iconCache_removeEntry`  —— **删除**(末位换入)
//   0x00755a82(499B)`iconTheme_lookupBestSize` —— 尺寸树(另一套节点,见下)
//
// ── 名字 B 树节点布局(由 0x007597be 与 0x0093d9e0 两处互证)──
//   `+0x00` 叶标志(**1 = 叶**)
//   `+0x01` 一个字节(与父的键数比较用;不是键数)
//   `+0x02` 容量
//   `+0x03` **键数**(byte)
//   `+0x08` **父指针**
//   `+0x10` 键/值槽数组,**每槽 0x10 字节**,共 **26 槽**(26×0x10 = 0x1A0)
//   `+0x1B0` **子指针数组**(每项 8 字节)—— 从 0x10 + 0x1A0 = 0x1B0 起
//   ⇒ **头 0x10 字节 + 26 槽** 是这棵树的两个硬常量(此前记的
//     "+0x20 头 / +0x100 子表"是错的,本批以 0x10 头 / 0x1B0 子表为准)。
//
// ── 0x007597be(998B)插入/查找 ──
//   ① 根为空 → `operator_new(0x20)`:叶置 1、键数 0、容量置 1?? 、**父指针指向自己**;
//   ② 逐层下探:在 `+0x10` 的槽上对 key 二分(`operator<`,**区分大小写**),
//      得到插入位 `i`;非叶就进 `*(node + i*8 + 0x1B0)`;
//   ③ 到叶后:
//      · `i == 键数`(要追加到末尾)且**父的键数 == node[1]** → 走"父满"腿;
//      · `node[3] == node[2]`(**本节点满**)→ **分裂**(`splitHalf`)后重插;
//      · 否则就地插入并 `键数 = 键数 + 1`。
//   ⇒ 典型 B 树插入:下探 → 满了先分裂 → 再插。
//
// ── 0x0093d9e0(799B)删除 ──
//   传入"路径对象"(`p[0]` = 树数据,`p[1]` = 末级索引);
//   删除时**把最后一个子项整体拷进被删槽位**(两次 8 字节搬移,**步进 0x10**)
//   再把计数减一 —— **swap-remove**,O(1),不搬移整段。
//
// ── 0x00755a82(499B)尺寸树(⚠ 与上面**不是**同一套节点,勿混)──
//   `themeRoot+0x30` = 尺寸树根;节点:`+0x00` 标志、`+0x03` 子项数、
//   `+0x10` = 本层阈值(int)、`+0x20` 起 = **升序尺寸表**(步进 0x10)。
//   选择规则:**取不小于请求尺寸的最小一档**(不是"最接近"),找不到更大档取最后一档。
//
// ⇒ 四条可复用结论:
//   1. **名字缓存 = B 树(26 槽)**,删除是末位换入 ⇒ **遍历顺序不稳定**;
//   2. **尺寸选择是另一棵树**,规则是"向上取档";两者节点布局不同,别共用一个结构体;
//   3. B 树槽 **0x10 字节**、子表 **+0x1B0** —— 这两个数装配期要直接用;
//   4. `lookupEntry5` 与 `lookupEntry6`(996B)**不是**模板对:
//      前者用 QString + 0x1B0 子表,后者完全不碰这两样(另一个结构)。
//
// 同族已定位、未转写:lookupEntry3(903) · lookupEntry5(本轮已落) · lookupEntry6(996,异类) ·
//   removeChild(959) · splitHalf(948) · splitHalf2(948,**逐字节同构**) ·
//   iconlist_splitHalf(906) · iconFactory(769)。
//
// ⚠ 未复原:`node[1]`/`node[2]` 的准确语义、"父满"腿与分裂后的重插细节
//   (0x007584ce / 0x0075950e 两条子腿未转写)。

namespace IconCacheTree {

// 0x009c0c2e(948B,与 0x00a8c55e **逐字节同构** = 同一模板两份实例):
// 把一个满节点对半分裂,中间槽留给父。三种搬运量取决于 kind。
void splitHalf(void *oldNode, void *freshNode, unsigned kind);

// 0x00a8c55e(948B)`iconTree_splitHalf2` —— 与上面**逐字节同构**的模板实例
// (同尺寸、同局部布局、同调用序)。此处以**转发**承接,不重复一份实现。
void splitHalf2(void *oldNode, void *freshNode, unsigned kind);

// 0x007597be(998B):按名字查;未命中则插入(B 树,满了先分裂)。
QIcon *lookupOrInsertName(void *cacheRoot, const QString &name);

// 0x0093d9e0(799B):路径对象指向的槽,末位换入删除。
void removeEntry(void *pathObject);

// 0x00755a82(499B):在尺寸树里按"向上取档"挑图标。
QIcon lookupBestSize(void *themeRoot, int wantedSize);

} // namespace IconCacheTree

// ═══ 第二轮:分裂腿(0x009c0c2e 948B)与 **std::string = 8 字节** 的定案 ═══
//
// ## 0x009c0c2e(948B)`iconTree_splitHalf` —— B 树节点分裂
//   `(old, fresh, kind)`;`kind` 决定搬走多少个槽:
//     `kind == 0`                → 搬 `count − 1` 个(分裂后新建的右兄弟只留 1 个?)
//     `kind == old->capacity`    → 搬 **0** 个
//     其余                       → 搬 `count >> 1`(**对半**)
//   随后:
//     ① 把 old 尾部 count 个槽**搬到** fresh 头部 —— 用 **`std::string::swap`**,
//        不是逐字节拷贝(键是引用计数字符串,swap 才不涨引用计数);
//     ② `old->count -= 1`(**中间那个槽留下、待上移到父**);
//     ③ 在 **父节点** 的 `count+1` 槽放一个**空串**占位,并把老值的引用计数减一;
//     ④ 若 `childIndex < parentCount`,再把子指针整体右移一格,给新兄弟腾位。
//   ⇒ **这就是 B 树的标准 split**:对半搬 + 提升中间键 + 插子指针。
//
// ## ⚠ **`std::string` 在本二进制里是 8 字节**(旧 COW ABI)
//   三处独立证据:
//     · 本函数里 `*(void**)slot = &DAT_011c5338`(空串单例)后 `std::string::swap`;
//       引用计数在 **`ptr − 8`**、容量在 `ptr − 0x10`,销毁走 `operator_delete(ptr − 0x18)`
//       —— 正是 **libstdc++ 旧 COW `_Rep`** 布局;
//     · B 树槽 **0x10 = 8(键) + 8(值)**,与"键是 std::string"完全吻合;
//     · `lexer_pushToken` 的 token 语料算出 **0x28 = 24 + 8 + 8**,当时记的
//       "40 ≠ 64"矛盾**由此结案**(此前按 `std::string` 是 32 字节估的)。
//   ⇒ **凡见到"步进 0x10、其中一个是字符串"的结构,先按 8 字节字符串算**;
//     凡是按 32 字节 string 推出的布局,一律要重算。
//
// ## 同族其余(已定位,本轮不落 —— 都是这棵 B 树的操作,零散写必互相矛盾)
//   0x0093a402(959B)`removeChild`:**节点合并**——把待删子节点的槽搬进父/兄弟,
//     再把父的子指针整体左移一格;搬槽同样用 swap + 手工 `refcount--`。
//   0x006ed5ec(903B)`lookupEntry3`、0x00924290(996B)`lookupEntry6`:**另一套结构**
//     (不碰 0x1B0 子表),待单独定。
//   0x005dea40(906B)`iconlist_splitHalf`:icon **列表**(非树)的对半切,同一思想不同容器。
//   0x007572ac(769B)`King::iconFactory`:按名字造图标,是这棵树的**上层入口**。
