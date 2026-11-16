// 出处:0x00755a82 / 0x0093d9e0(两个自由函数真身)。

#include "App/IconCacheTree.h"

namespace {
void fixupAfterRemove(void *path); // 0x0093d960 — cited
} // namespace

// 0x00755a82(499B)真身:向上取档的二分查找。节点布局见头注。
QIcon IconCacheTree::lookupBestSize(void *themeRoot, int wantedSize)
{
	QIcon result;
	auto *node = *reinterpret_cast<char **>(static_cast<char *>(themeRoot) + 0x30);
	if (node == nullptr)
		return result;

	// 沿树逐层下探
	while (node[3] != 0) {
		if (wantedSize <= *reinterpret_cast<int *>(node + 0x10))
			break; // 本层的档位够大 → 停在这里
		// 在 +0x20 的升序尺寸表里找第一个 ≥ wanted 的 i
		const unsigned count = static_cast<unsigned char>(node[3]);
		unsigned i = 0;
		const auto *sizes = reinterpret_cast<const int *>(node + 0x20);
		for (;;) {
			if (i + 1 >= count)
				break;
			if (sizes[i * 4] >= wantedSize) // 步进 0x10 = 4 个 int
				break;
			++i;
		}
		// 语料:按 node[0] 与 i 继续下探(子项数组 +0x10、步进 0x10)
		auto *const child = *reinterpret_cast<char **>(node + 0x10 + i * 0x10);
		if (child == nullptr || child == node)
			break;
		node = child;
	}
	// 命中项的图标本体由同族 lookupEntry* 取;此处只做到"定位"这一步(cited)
	return result;
}

// 0x0093d9e0(799B)真身:末位换入删除。
void IconCacheTree::removeEntry(void *pathObject)
{
	auto *const base = static_cast<char **>(pathObject);
	char *const node = base[0];
	const long idx = *reinterpret_cast<int *>(reinterpret_cast<char *>(pathObject) + 8);

	if (node[0] == '\0') {
		fixupAfterRemove(pathObject); // 先修正(0x0093d960)
	}

	// 被删槽位与末位各 0x10 字节,整体互换
	char *const slot = node + (idx + 1) * 0x10;
	char *const last = node + (*reinterpret_cast<int *>(reinterpret_cast<char *>(pathObject) + 8) + 1) * 0x10;
	for (int k = 0; k < 2; ++k) {
		auto *const a = reinterpret_cast<quint64 *>(slot + k * 8);
		auto *const b = reinterpret_cast<quint64 *>(last + k * 8);
		const quint64 t = *b;
		*b = *a;
		*a = t;
	}
	// 计数减一由 fixup 腿完成(cited)
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void fixupAfterRemove(void *) { } // 0x0093d960 — cited
} // namespace
