#pragma once

// RowActionDispatcher — OneKey 行菜单动作分派(0x006c4b51,1038B)。
//
// 出处:0x006c4b51(1038B,0021.c:54340,语料名 view_handleRowAction)真身。
//
// 逐句(QMenu::triggered 闭包,param_2+0x10 = dlg):
//   action->data().toString() = 目标 uuid;
//   view = dlg 会话树(+0xb8);selectionModel->selectedRows();
//   FUN_006beff0(dlg, uuid)(232B:配置表按 +0x10 uuid 找下标)— cited;
//   未命中(idx==-1)→ FUN_00652c5a(onekey 单例, uuid)— cited;
//   命中 → 条目直取(+0xd0 列表);
//   逐选中行 QModelIndex:
//     idx.data() → s_session_protocol_810b5e(单例, …)(协议名)— cited;
//     条目 kind == 0:直接放行 → FUN_006c90c0(树, QModelIndex, 条目)
//       (690B:条目 → 右列表格模型行,QVariant 键值成对)— cited;
//     kind == 1(SSH):协议 == "SSH"(0xc9dc44)才放行;
//     kind == 2(Account):协议 != "SSH" 才放行;
//   (kind 协议不匹配的行**静默跳过**)。
void handleOneKeyRowAction(void *dlg, void *action); // 0x006c4b51(1038B)
