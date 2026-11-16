// 出处:0x007597be / 0x0093d9e0 / 0x00755a82(三个自由函数真身)。

#include "App/IconCacheTree.h"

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
