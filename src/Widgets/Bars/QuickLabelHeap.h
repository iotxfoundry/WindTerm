#pragma once

typedef void *JsonEntry; // jsoncpp Value* 条目(quickbar 数组元素;指针面 cited)

// QuickLabelHeap — quick.label 最小堆(quickbar 排序腿)。
//
// 出处(真身,0017.c):
//   0x0056a942 s_quick_label_56a942(1282B)— sift-up:parent(label)< 新值则下移
//     parent;"quick.label"(缺省空串)QString::operator< 比较;
//   0x0056a70a s_quick_label_56a70a(528B)— pop 腿:尾元素与首比较下移;
//   0x0056ae95 s_quick_label_56ae95(606B)— pop_heap 尾部段;
//   0x0056b11d s_quick_label_56b11d(3102B)— intro/quick 混合整段排序(0x10 阈值
//     小段插排;json 面同上)— cited(排序骨架 std:: 委托)。
//
// 节点存储:**5 qword/元素**(0x0056e540 侧 lVar15*5 步进实读),label 键取
// "quick.label"。指针面(jsoncpp Value)未建模 — cited。

// 0x0056a942(1282B)真身(结构级;json 键面 cited)。
void quickLabelHeapPushUp(void *heapBase, long hole, long count, JsonEntry value);
// 0x0056a70a(528B)真身(结构级)。
void quickLabelHeapPopAdjust(void **head);
// 0x0056ae95(606B)— cited(std:: pop_heap 尾段;std 委托域)。
// 0x0056b11d(3102B)— cited(std:: sort 混合骨架;std 委托域)。
