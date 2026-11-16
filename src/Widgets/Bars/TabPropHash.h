#pragma once

#include <QHash>
#include <QString>

class QTabBar;

// TabPropHash — 把 QTabBar 的标签页建成 "键 → 索引" 的哈希。
//
// 出处(两个自由函数,真身):
//   0x005a6fbe(213B)`tabEntryKey()`        —— 取第 i 页的键
//   0x005a7408(991B)`tabbar_buildPropHash()` —— 遍历建哈希(跳过一页)
//
// ── 0x005a6fbe(213B)tabEntryKey ──
//   `lVar1 = tabBar->+0x70`;若 `(size = end - begin) <= index` → **返回空串**
//   `out = 条目表[index]`(每项 8 字节,是个 QString)
//   若 `withSuffix` 且 **条目 +0x10 非空** → `out.append(":" + 该指针所指)`(见 ⚠)
//
// ── 0x005a7408(991B)tabbar_buildPropHash ──
//   `n = QTabBar::count()`
//   `for (i = 0; i < n; ++i)`:若 `i == skipIndex` → 跳过
//       key = tabEntryKey(bar, i, /*withSuffix=*/true)
//       插入 QHash(key → i)
//   返回 (QByteArray, QHash) 一对
//
// ⇒ 两条用途推论:
//   1. `skipIndex` 的存在说明调用方要的是**"除我之外"**的哈希 ——
//      典型用于"按名字找下一页 / 去重插入"(插入前先看别人占没占这个名字)。
//   2. 键里带 `":"` 后缀段,是为了**同名不同来源的页也能区分**。
//
// ⚠ 后缀段的具体内容未复原:语料里 `":"` 之后 append 的是条目 `+0x10` 指针
//   所指数值,该指针的语义(图标名?UUID?)在 FUN_005a6fbe 内未见赋值点,
//   故此处只落 `":" + suffix` 的形状,不猜 suffix 含义(cited)。
//   同理:**键是 QString,值为 int(页索引)** 这一点由插入点实读确认。

QString tabEntryKey(const QTabBar *bar, int index, bool withSuffix); // 0x005a6fbe
QHash<QString, int> tabbarBuildPropHash(const QTabBar *bar, int skipIndex); // 0x005a7408
