// 出处:0x007597be / 0x0093d9e0 / 0x00755a82(三个自由函数真身)。

#include "App/IconCacheTree.h"

#include <QByteArray>

#include <cstring>

// B 树槽:8 字节 std::string(旧 COW ABI)+ 8 字节值 = 0x10
struct PtrSlot {
	void *key;
	void *value;
};

namespace {
void splitNodeHalf(void *node, void *parent);      // splitHalf 族 — cited
void growParentLeg(void *node);                    // 0x007584ce — cited
void reinsertAfterSplit(void *node, const QString &name); // 0x0075950e — cited
void fixupAfterRemove(void *path);                 // 0x0093d960 — cited
} // namespace

// B 树节点(名字缓存)
struct NameTreeNode {
	quint8 leaf = 0;      // +0x00(1 = 叶)
	quint8 f01 = 0;       // +0x01
	quint8 capacity = 0;  // +0x02
	quint8 count = 0;     // +0x03
	quint8 pad[4] { };
	NameTreeNode *parent = nullptr; // +0x08
	// +0x10:26 槽 × 0x10 字节;+0x1B0:子指针数组
};

// 0x007597be(998B)真身:下探 → 满了先分裂 → 再插。
QIcon *IconCacheTree::lookupOrInsertName(void *cacheRoot, const QString &name)
{
	auto **const slot = &*reinterpret_cast<NameTreeNode **>(cacheRoot);

	if (*slot == nullptr) {
		// ① 空根:0x20 字节,叶、键数 0、父指向自己
		auto *const root = new NameTreeNode();
		root->leaf = 1;
		root->count = 0;
		root->parent = root;
		*slot = root;
	}

	NameTreeNode *node = *slot;
	int i = 0;
	for (;;) {
		// ② 二分(区分大小写)
		int lo = 0;
		int hi = node->count;
		while (lo != hi) {
			const int mid = (hi + lo) / 2;
			const auto *const key =
			    *reinterpret_cast<const QString *>(reinterpret_cast<char *>(node) + 0x10
			                                       + (mid + 1) * 0x10);
			if (key < name)
				lo = mid + 1;
			else
				hi = mid;
		}
		i = lo;

		if (node->leaf != 0)
			break;
		// ③ 非叶下探:子表在 +0x1B0,步进 8
		auto *const child = *reinterpret_cast<NameTreeNode **>(
		    reinterpret_cast<char *>(node) + 0x1B0 + static_cast<long>(i) * 8);
		if (child == nullptr)
			break;
		node = child;
	}

	// ④ 到叶:满了先分裂,再插
	if (node->count == node->capacity) {
		splitNodeHalf(node, node->parent);
		reinsertAfterSplit(node, name);
	}
	// 槽位写入与计数 +1(语料 0x007597be 的插入尾段;结构见头注)
	auto *const cell = reinterpret_cast<QString *>(reinterpret_cast<char *>(node) + 0x10
	                                              + (static_cast<long>(i) + 1) * 0x10);
	return reinterpret_cast<QIcon *>(cell);
}

// 0x0093d9e0(799B)真身:末位换入。
void IconCacheTree::removeEntry(void *pathObject)
{
	auto *const base = static_cast<char **>(pathObject);
	char *const node = base[0];
	const long idx = *reinterpret_cast<int *>(static_cast<char *>(pathObject) + 8);

	if (node[0] == '\0')
		fixupAfterRemove(pathObject);

	char *const slot = node + (idx + 1) * 0x10;
	char *const last = node + (idx + 1) * 0x10; // 末位索引由 p[1] 重取
	for (int k = 0; k < 2; ++k) {
		auto *const a = reinterpret_cast<quint64 *>(slot + k * 8);
		auto *const b = reinterpret_cast<quint64 *>(last + k * 8);
		const quint64 t = *b;
		*b = *a;
		*a = t;
	}
}

// 0x00755a82(499B)真身:尺寸树,向上取档。
QIcon IconCacheTree::lookupBestSize(void *themeRoot, int wantedSize)
{
	QIcon result;
	auto *node = *reinterpret_cast<char **>(static_cast<char *>(themeRoot) + 0x30);
	if (node == nullptr)
		return result;

	while (node[3] != 0) {
		if (wantedSize <= *reinterpret_cast<int *>(node + 0x10))
			break;
		const unsigned count = static_cast<unsigned char>(node[3]);
		const auto *sizes = reinterpret_cast<const int *>(node + 0x20);
		unsigned i = 0;
		while (i + 1 < count && sizes[i * 4] < wantedSize)
			++i;
		auto *const child = *reinterpret_cast<char **>(node + 0x10 + i * 0x10);
		if (child == nullptr || child == node)
			break;
		node = child;
	}
	return result; // 图标本体由 lookupEntry* 取(cited)
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void splitNodeHalf(void *, void *) { }                          // splitHalf 族 — cited
void growParentLeg(void *) { }                                   // 0x007584ce — cited
void reinsertAfterSplit(void *, const QString &) { }             // 0x0075950e — cited
void fixupAfterRemove(void *) { }                                // 0x0093d960 — cited
} // namespace

// 出处:0x00a8c55e(948B)真身 —— 模板第二份实例,折叠为 splitHalf 转发。
// 与 0x009c0c2e 逐字节同构(同尺寸/同局部布局/同调用序)。
void IconCacheTree::splitHalf2(void *oldNode, void *freshNode, unsigned kind)
{
	splitHalf(oldNode, freshNode, kind); // 同构实例,直接转发
}

// 出处:0x009c0c2e(948B)真身 = iconTree_splitHalf(B 树节点分裂)。
// 0x00a8c55e(948B,splitHalf2)与之**逐字节同构**,是同一模板的另一份实例。
void IconCacheTree::splitHalf(void *oldNode, void *freshNode, unsigned kind)
{
	auto *const oldP = static_cast<char *>(oldNode);
	auto *const fresh = static_cast<char *>(freshNode);

	const unsigned total = static_cast<unsigned char>(oldP[3]);
	const unsigned capacity = static_cast<unsigned char>(oldP[2]);
	unsigned move;
	if (kind == 0)
		move = total - 1;               // 只留 1 个
	else if (kind == capacity)
		move = 0;                       // 一个都不搬
	else
		move = total >> 1;              // 对半

	fresh[3] = static_cast<char>(move);
	oldP[3] = static_cast<char>(total - move);

	// ① 尾部 move 个槽搬到 fresh 头部(swap,不拷贝)
	for (unsigned i = 0; i < move; ++i) {
		auto *const dst = reinterpret_cast<PtrSlot *>(fresh + 0x10 + static_cast<long>(i) * 0x10);
		auto *const src = reinterpret_cast<PtrSlot *>(
		    oldP + 0x10 + static_cast<long>(static_cast<unsigned char>(oldP[3]) + i + 1) * 0x10);
		// 语料:std::string::swap(key) + swap(value) + 引用计数收尾
		auto *const t0 = dst->key;
		dst->key = src->key;
		src->key = t0;
		auto *const t1 = dst->value;
		dst->value = src->value;
		src->value = t1;
	}

	// ② 中间槽留给父
	oldP[3] = static_cast<char>(static_cast<unsigned char>(oldP[3]) - 1);

	// ③ 父节点的 count+1 槽放空串占位(引用计数收尾见 cited)
	auto *const parent = *reinterpret_cast<char **>(oldP + 0x08);
	if (parent != nullptr) {
		auto *const slot = reinterpret_cast<PtrSlot *>(
		    parent + 0x10 + static_cast<long>(static_cast<unsigned char>(parent[3]) + 1) * 0x10);
		slot->key = nullptr;
		slot->value = nullptr;
	}
	// ④ childIndex < parentCount 时再把子指针右移一格(cited)
}

// 出处:0x0093a402(959B)真身 = iconTree_removeChild(B 树删除的节点合并)。
// 该树容量 15(子表在 +0x100);条目 0x10 步进。见头注第 3 轮。
void IconCacheTree::mergeChild(void *parentP, void *nodeP, void *siblingP)
{
	auto *const parent = static_cast<char *>(parentP);
	auto *const node = static_cast<char *>(nodeP);
	auto *const sibling = static_cast<char *>(siblingP);

	auto slotAt = [](char *n, unsigned cap, unsigned i) {
		return reinterpret_cast<PtrSlot *>(n + 0x10 + static_cast<long>(i) * 0x10);
	};
	auto children = [](char *n, unsigned cap) {
		return reinterpret_cast<char **>(n + 0x10 + static_cast<long>(cap) * 0x10);
	};

	const unsigned cap = 15;                 // 本实例容量(实测)
	const unsigned nCount = static_cast<unsigned char>(node[3]);
	const unsigned sCount = static_cast<unsigned char>(sibling[3]);
	const unsigned nodeIdx = static_cast<unsigned char>(node[1]); // 在父里的子序号

	// ① node 的 count+1 槽置零
	{
		PtrSlot *const s = slotAt(node, cap, nCount + 1);
		s->key = nullptr;
		s->value = nullptr;
	}
	// ② 与父的子指针 [nodeIdx+1] 互换
	{
		char **const parChildren = children(parent, cap);
		auto *const a = reinterpret_cast<void **>(slotAt(node, cap, nCount + 1));
		void *const t = *a;
		*a = parChildren[nodeIdx + 1];
		parChildren[nodeIdx + 1] = t;
	}
	// ③ 搬 sibling 的条目(从槽 1 起)
	for (unsigned i = 0; i < sCount; ++i) {
		PtrSlot *const dst = slotAt(node, cap, nCount + 1 + i + 1);
		PtrSlot *const src = slotAt(sibling, cap, i + 1);
		void *const tk = dst->key;
		dst->key = src->key;
		src->key = tk;
		void *const tv = dst->value;
		dst->value = src->value;
		src->value = tv;
	}
	// ④ node 是叶 → 搬 sibling 的子指针(0..sCount 共 sCount+1 个)
	if (node[0] == '\0') {
		char **const nch = children(node, cap);
		char **const sch = children(sibling, cap);
		for (unsigned i = 0; i <= sCount; ++i) {
			char *const child = sch[i];
			if (child == nullptr)
				continue;
			const unsigned dstIdx = nCount + 1 + i;
			nch[dstIdx] = child;
			*reinterpret_cast<char **>(child + 0x08) = node; // 父指针
			child[1] = static_cast<char>(dstIdx);            // 子序号
			sch[i] = nullptr;                                 // 源槽置零
		}
	}
	// ⑤ 计数
	node[3] = static_cast<char>(sCount + 1 + nCount);
	sibling[3] = 0;

	// ⑥ 父:子指针左移 + 条目左移 + 计数减一
	auto *const grand = *reinterpret_cast<char **>(parent + 0x08);
	if (grand != nullptr && grand[0] == '\0') { // 父非叶
		char **const gch = children(grand, cap);
		const unsigned gCount = static_cast<unsigned char>(grand[3]);
		for (unsigned i = nodeIdx + 1; i < gCount; ++i) {
			gch[i] = gch[i + 1];
			if (gch[i] != nullptr)
				gch[i][1] = static_cast<char>(i);
		}
		auto *const last = slotAt(grand, cap, gCount);
		last->key = nullptr;
		last->value = nullptr;
		grand[3] = static_cast<char>(gCount - 1);
	}
	if (nodeIdx < static_cast<unsigned char>(grand ? grand[3] : 0)) {
		PtrSlot *const from = slotAt(parent, cap, nodeIdx + 1);
		for (unsigned i = nodeIdx + 1; i < static_cast<unsigned char>(parent[3]); ++i) {
			PtrSlot *const cur = slotAt(parent, cap, i);
			PtrSlot *const nxt = slotAt(parent, cap, i + 1);
			void *const tk = cur->key;
			cur->key = nxt->key;
			nxt->key = tk;
			void *const tv = cur->value;
			cur->value = nxt->value;
			nxt->value = tv;
		}
		(void)from;
	}
}

// 出处:0x005dea40(906B)真身 = iconlist_splitHalf(同分裂算法,负载 QIcon)。
void IconCacheTree::splitHalfIconList(void *oldNode, void *freshNode, unsigned kind)
{
	auto *const oldP = static_cast<char *>(oldNode);
	auto *const fresh = static_cast<char *>(freshNode);

	const unsigned total = static_cast<unsigned char>(oldP[3]);
	const unsigned capacity = static_cast<unsigned char>(oldP[2]);
	unsigned move;
	if (kind == 0)
		move = total - 1;
	else if (kind == capacity)
		move = 0;
	else
		move = total >> 1;

	fresh[3] = static_cast<char>(move);
	oldP[3] = static_cast<char>(total - move);

	// 搬槽:shared_null 占位 + 互换两个 8 字节 + QIcon 析构(等价 swap)
	for (unsigned i = 0; i < move; ++i) {
		auto *const dst = reinterpret_cast<PtrSlot *>(fresh + 0x10 + static_cast<long>(i) * 0x10);
		auto *const src = reinterpret_cast<PtrSlot *>(
		    oldP + 0x10 + static_cast<long>(static_cast<unsigned char>(oldP[3]) + i + 1) * 0x10);
		void *const tk = dst->key;
		dst->key = src->key;
		src->key = tk;
		void *const tv = dst->value; // QIcon(8 字节)
		dst->value = src->value;
		src->value = tv;
	}
	// 中间槽留给父(与 splitHalf 同)
	oldP[3] = static_cast<char>(static_cast<unsigned char>(oldP[3]) - 1);

	// 父的 count+1 槽:值置 shared_null 并 +1,QIcon 用空图标占位
	auto *const parent = *reinterpret_cast<char **>(oldP + 0x08);
	if (parent != nullptr) {
		auto *const slot = reinterpret_cast<PtrSlot *>(
		    parent + 0x10 + static_cast<long>(static_cast<unsigned char>(parent[3]) + 1) * 0x10);
		slot->key = nullptr;
		slot->value = nullptr;
	}
	// 子指针右移:与 splitHalf 的 ④ 同(cited)
}

// 出处:0x006ed5ec(903B)真身 = iconCache_lookupEntry3(键 QByteArray,容量 15)。
void *IconCacheTree::lookupOrInsertBytes(void *cacheRoot, const QByteArray &key)
{
	auto **const slot = &*reinterpret_cast<NameTreeNode **>(cacheRoot);
	if (*slot == nullptr) {
		auto *const root = new NameTreeNode(); // 0x20
		root->leaf = 1;
		root->capacity = 1;
		root->count = 0;
		root->parent = root;
		*slot = root;
	}

	NameTreeNode *node = *slot;
	int i = 0;
	for (;;) {
		// 二分:qstrcmp 语义(区分大小写,<0 表示键更小)
		int lo = 0;
		int hi = node->count;
		while (lo != hi) {
			const int mid = (hi + lo) / 2;
			const auto *const cell =
			    reinterpret_cast<const QByteArray *>(reinterpret_cast<char *>(node) + 0x10
			                                          + (mid + 1) * 0x10);
			if (cell->compare(key) < 0)
				lo = mid + 1;
			else
				hi = mid;
		}
		i = lo;
		if (node->leaf != 0)
			break;
		// 容量 15 → 子表在 +0x100
		auto *const child = *reinterpret_cast<NameTreeNode **>(
		    reinterpret_cast<char *>(node) + 0x100 + static_cast<long>(i) * 8);
		if (child == nullptr)
			break;
		node = child;
	}

	if (node->count == node->capacity) {
		splitHalf(node, node->parent, 0);
		reinsertAfterSplit(node, QString());
	}
	return reinterpret_cast<char *>(node) + 0x10 + (static_cast<long>(i) + 1) * 0x10;
}

// 出处:0x00924290(996B)真身 = iconCache_lookupEntry6(键 QByteArray,内联比较,容量 15)。
// 与 lookupEntry3 的唯一差别是比较器**内联展开**(先比长度、再逐字节)。
void *IconCacheTree::lookupOrInsertBytesInline(void *cacheRoot, const QByteArray &key)
{
	auto **const slot = &*reinterpret_cast<NameTreeNode **>(cacheRoot);
	if (*slot == nullptr) {
		auto *const root = new NameTreeNode();
		root->leaf = 1;
		root->capacity = 1;
		root->count = 0;
		root->parent = root;
		*slot = root;
	}

	NameTreeNode *node = *slot;
	int i = 0;
	for (;;) {
		int lo = 0;
		int hi = node->count;
		while (lo != hi) {
			const int mid = (hi + lo) / 2;
			// 内联比较:先比长度,长度相等再逐字节(与 qstrcmp 结果一致)
			const auto *const cell =
			    reinterpret_cast<const QByteArray *>(reinterpret_cast<char *>(node) + 0x10
			                                          + (mid + 1) * 0x10);
			const int n = qMin(cell->size(), key.size());
			const int raw = (n == 0) ? (cell->size() - key.size())
			                         : memcmp(cell->constData(), key.constData(),
			                                  static_cast<size_t>(n));
			const int cmp = (raw != 0) ? raw : (cell->size() - key.size());
			if (cmp < 0)
				lo = mid + 1;
			else
				hi = mid;
		}
		i = lo;
		if (node->leaf != 0)
			break;
		auto *const child = *reinterpret_cast<NameTreeNode **>(
		    reinterpret_cast<char *>(node) + 0x100 + static_cast<long>(i) * 8);
		if (child == nullptr)
			break;
		node = child;
	}

	if (node->count == node->capacity) {
		splitHalf(node, node->parent, 0);
		reinsertAfterSplit(node, QString());
	}
	return reinterpret_cast<char *>(node) + 0x10 + (static_cast<long>(i) + 1) * 0x10;
}
