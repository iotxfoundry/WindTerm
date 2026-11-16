#pragma once

#include <QMetaType>
#include <QString>

// OneKeyVariantEntry — OneKey 条目的 **QMetaType 注册面**。
//
// 出处:0x006c63b1(135B,0021.c:56225)真身:
//   DAT_011c1c50 缓存命中即返回(进程级注册一次);
//   QMetaType::registerNormalizedType(名(normalizedType),
//     ctor FUN_006c571a / dtor FUN_006c571b(42B)/ copy FUN_006c5aad(231B),
//     **sizeof = 0x70**, flags 0x107, 0)。
//
// 条目对象布局(FUN_006c5aad copy 逐字段 0x70 = 14×8 实读):
//   +0x00 名 QString、+0x10 uuid QString、+0x20 期字段、+0x28 期望载荷…
//   共 14 个 8 字节槽(QVariant 族引用计数各槽独立)。
//
// 小件族(同容器周边,皆 ≤50B):
//   0x006c569e(16B)== 槽指针比较;0x006c56ae/c5/ec/703(23B)槽 advance;
//   0x006c571a(1B)ctor 空;0x006c571b/745(42B)dtor 引用减;
//   0x006c576f(40B)begin;0x006c5797(53B)end;
//   0x006c57cc(35B)copy 槽;0x006c57ef(92B)next 跳桶;
//   0x006c584b/858(13B)槽 delete;0x006c5870(146B)qHash find;
//   0x006c5902(64B)size;0x006c5942(54B)advance n;
//   0x006c5978(92B)count 遍历;0x006c59d4/f1/a12/a41(…29-51B)迭代面。
int oneKeyVariantEntryType(); // 0x006c63b1(135B)
