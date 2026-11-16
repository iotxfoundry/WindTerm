// 出处:0x0098abea(576B,editor_freeSearchState 真身)。

#include "Editor/Engine/SearchStateFree.h"

#include <QList>
#include <QStringMatcher>

namespace {
constexpr long kSearchStateOffset = 0x120; // ed+0x24*8
constexpr long kSearchStateSize = 0xB0;
constexpr long kMatcherSize = 0x418;
} // namespace

// 出处:0x0098abea(576B)真身:释放顺序与两个 QList 的不同处置见头注。
void freeSearchState(void *ed)
{
	auto *const base = static_cast<char *>(ed);
	char *const state = *reinterpret_cast<char **>(base + kSearchStateOffset);
	if (state == nullptr)
		return;

	// 四个独立堆对象
	for (long off : { 0x98L, 0x78L, 0x60L, 0x48L }) {
		void *const p = *reinterpret_cast<void **>(state + off);
		if (p != nullptr)
			delete[] static_cast<char *>(p);
	}

	// +0x40:QList<QStringMatcher*> —— 逐项析构(QStringMatcher 各 0x418)
	auto *const matchers = *reinterpret_cast<QList<QStringMatcher *> **>(state + 0x40);
	if (matchers != nullptr) {
		if (matchers->isDetached() || matchers->size() >= 0) {
			for (QStringMatcher *m : *matchers) {
				if (m != nullptr) {
					m->~QStringMatcher();
					delete[] reinterpret_cast<char *>(m); // 0x418
				}
			}
		}
		delete matchers;
	}

	// +0x18:QList —— 只 dispose(值类型,元素无析构)
	void *const plainList = *reinterpret_cast<void **>(state + 0x18);
	if (plainList != nullptr)
		delete[] static_cast<char *>(plainList);

	// +0x00:旧 COW std::string(引用计数 −1,归零才删)
	auto **const strSlot = reinterpret_cast<void **>(state);
	if (*strSlot != nullptr) {
		int *const ref = reinterpret_cast<int *>(static_cast<char *>(*strSlot) - 8);
		if (--(*ref) < 1)
			operator delete(static_cast<char *>(*strSlot) - 0x18);
	}

	delete[] state; // 0xB0
	*reinterpret_cast<char **>(base + kSearchStateOffset) = nullptr;
	(void)kSearchStateSize;
	(void)kMatcherSize;
}
