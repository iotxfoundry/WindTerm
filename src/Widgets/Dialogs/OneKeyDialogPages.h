#pragma once

#include <QList>
#include <QString>

class QStandardItemModel;

// OneKeyDialogPages — OneKey Manager 对话框的**逻辑腿**(列表 ⇄ 两棵模型)。
//
// 出处:本簇函数宿主 = OneKeyDialogFace(0x006c55c0 ctor;批 432 锚定)。
// 宿主字段偏移(语料实读):
//   +0xb8 会话树 QTreeView(006c4fa0 实写)
//   +0xc0 模型槽对象(006c12d0 尾:+0x18/+0x20 两模型槽,换前 deleteLater)
//   +0xd0 onekey 配置条目 QList(void* 条目)
// 条目布局(006509c8/00650a84/006beff0 三处实读):
//   +0x00 显示名 QString;+0x08 kind(1=SSH,2=Account);
//   +0x10 uuid QString;+0x18 expect 载荷 QString。
//
// 逻辑腿:
//   0x006c0006 空模型(首行 tr("None"))
//   0x006c12d0 两模型整树重建(kind==1→SSH / kind==2→Account;
//              其余 kind 条目**建而不挂**,原版泄漏,bug 原样保留)
//   0x006c1506 行复制(造项 → 插配置 → insertItem(row+1) →
//              setCurrentItem(0x13) → singleShot(FUN_006bde12) → 重建)

QStandardItemModel *oneKeyFreshModel(void *dlg);   // 0x006c0006(167B)
void oneKeyRebuildModels(void *dlg);               // 0x006c12d0(507B)
void oneKeyDuplicateRow(void *dlg, void *entry);   // 0x006c1506(209B)
