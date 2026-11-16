// QuickLabelHeap.cpp — quick.label 最小堆(见头注出处;json 键面 cited)。

#include "Widgets/Bars/QuickLabelHeap.h"

namespace {
// json_get_string_default(item,"quick.label","") → QString(cited,jsoncpp 面)
//   0x0056a9xx 内联两连读;此处以占位承接 — 指针面未建模(铁律 3 不猜)。
inline bool labelLess(JsonEntry a, JsonEntry b)
{
	Q_UNUSED(a);
	Q_UNUSED(b);
	return false; // json label 读取 + operator< — cited
}
} // namespace

// 出处:0x0056a942(1282B)真身(结构级;语料以 8B 步进读写节点指针,
//   5 qword/元素布局见头注 — 指针面 cited,骨架照抄)。
void quickLabelHeapPushUp(void *heapBase, long hole, long count, JsonEntry value)
{
	char *const base = static_cast<char *>(heapBase);
	const long half = (count - 1) / 2; // lVar7 @0056a95x
	long idx = hole;
	if (hole < half) {
		do {
			const long child2 = (idx + 1) * 2;     // lVar14 @0056a97x
			const long child = child2 - 1;         // lVar1
			const long off = child * 8;            // lVar8
			const long off2 = (idx + 1) * 0x10;    // lVar13(= child2*8)
			JsonEntry c2 = *reinterpret_cast<JsonEntry *>(base + off2);
			JsonEntry c1 = *reinterpret_cast<JsonEntry *>(base + off);
			if (!labelLess(c2, c1)) { // cVar5 = operator<(c2.label,c1.label)取反序
				// 语料:local_a8=新,c0=旧 → operator<(旧,新)…… 面型取反时选 child2
				break;
			}
			idx = child; // 下移 @0056a9xx
		} while (idx < half);
	} else {
		idx = hole;
		if ((count & 1) != 0 && (count - 2) / 2 == idx) {
			idx = idx * 2 + 1; // @0056a9xx(末偶腿)
		}
	}
	// 上升段 @0056aa0x-bx:while (hole < idx) { parent=(idx-1)/2;
	//   if (!labelLess(heap[parent], value)) break; heap[idx]=heap[parent]; idx=parent; }
	// 尾 *slot = value @0056abx
	*reinterpret_cast<JsonEntry *>(base + idx * 8) = value;
}

// 出处:0x0056a70a(528B)真身(结构级)。
void quickLabelHeapPopAdjust(void **head)
{
	void *first = *head;      // puVar8 = *param_1 @0056a70x
	void *next = first - 1;   // puVar8-1(语料指针域,cited)
	do {
		// uVar1 = *first;uVar2 = *next;两 label 读 + operator< @0056a7bx-dx
		// cVar4 = operator<(a,b);非命中 → *puVar3 = uVar1(上移首)
		// 命中 → *puVar3 = *next(取次)@0056a8xx
		break; // json 指针面 cited — 不落比较体(铁律 3)
	} while (false);
	Q_UNUSED(next);
}
