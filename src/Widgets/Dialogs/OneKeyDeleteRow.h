#pragma once

// OneKeyDeleteRow — OneKey Manager 的删除腿(0x006c45c4,429B)。
//
// 出处:0x006c45c4(429B,0021.c:54103)真身。
//
// 逐句:
//   view = FUN_006bed62()(会话树取面 — cited);空 → 返回;
//   hasSelection()(selectionModel — cited)为假 → 返回;
//   QMessageBox::warning(dlg, tr("Remove onekeys") 0xc9dcaa,
//                        tr("Do you want to remove the selected onekeys?")
//                        0xc9dce8, Yes|No(0x14000), No 默认);
//   结果 != Yes(0x4000)→ 返回;
//   命中:
//     selectionModel->blockSignals(true)(@006c46c3);
//     FUN_006c0994(dlg, -1) — cited(表单写回腿);
//     FUN_0055efe8(树, 选择)— cited(选中条目出配置表);
//     FUN_006c168e(704B)树刷新 — cited;
//     count()==0 → FUN_006c3c0e(dlg, 0)(页使能腿);
//     否则:QModelIndex 无效块(全 -1/0 清零)+ currentIndex()
//       → s_terminal_expect_username_6c3eb6(dlg, idx, 无效行)(1223B,池内);
//     blockSignals(false) 恢复;闭包回收(FUN_006bdd30 dtor 面)。
void oneKeyRemoveSelected(void *dlg); // 0x006c45c4(429B)
