#pragma once

class QStandardItem;
class QIcon;
class QString;

// OneKeyStandardItem — 标准项工厂(onekey 两棵树的项构造器)。
//
// 出处:0x006bdebc(191B,0021.c:50609)真身。
//   QStandardItem(icon, text);
//   param_4 == 0 → flags &= ~2(**去 selectable**);非 0 → flags |= 2;
//   data(3, text) + data(0x100, uuid)。
// 列 3 = Qt::UserRole-1 之外的**语料自定角色 3**(同 ItemDecoratorScript 族
//   的 0x101/0x102/0x107 前的低位号);0x100 = UUID 角色(0x006c12d0 实读)。
QStandardItem *oneKeyMakeItem(const QIcon &icon, const QString &text,
                              const QString &uuid, bool selectable); // 0x006bdebc
