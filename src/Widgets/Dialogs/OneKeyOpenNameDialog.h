#pragma once

// OneKeyOpenNameDialog — 行编辑入口(0x006bedc0,342B)。
//
// 出处:0x006bedc0(342B,0021.c:51185)真身。
//
// 逐句:
//   宿主 +200(C8)为 0(**锁定态**)→ 直接返回;
//   view = FUN_006bed62() — cited;currentItem() 空 → 返回;
//   row = currentRow();
//   NameDialog(tr("OneKey")) — FUN_006bd7f6(319B,批 347 已落 Face);
//   connect(dialog, finished, 闭包 FUN_006c1996(225B)):accepted →
//     FUN_006bf0d8(行→配置下标)— cited → 条目 +0 名 = lineEdit 文本
//     (FUN_006bd94e — cited)→ FUN_006c168e(dlg)(树刷新 — cited)→
//     currentItem->data(0).toString() 同步(@006c1a5c vtable setData 0);
//   FUN_006bd960(dialog, …)(553B 对话框初值填充)— cited;
//   dialog->exec()(vtable +0x1a0 @006beef1)。
//
// 行结构事实(供其他 lane):NameDialog 的闭包结构体 0x38:
//   +0x10 dialog,+0x18 row(int),+0x20 view,+0x28 dlg,+0x30 currentItem。
void oneKeyOpenNameDialog(void *dlg); // 0x006bedc0(342B)
