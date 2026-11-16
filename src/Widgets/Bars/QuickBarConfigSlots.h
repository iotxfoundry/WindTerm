#pragma once

// QuickBarConfigSlots — QuickBar 三个布尔配置的**同构槽族**(各 190B)。
//
// 出处(三函数逐字同构,仅键名不同):
//   0x006cf858 s_quickbar_showMultipleGroups_6cf858
//     键 "quickbar.showMultipleGroups"(n=27)
//   0x006cf926 s_quickbar_showGroupTitle_6cf926
//     键 "quickbar.showGroupTitle"(n=23)
//   0x006cf9f5 s_quickbar_showCommandsInOrder_6cf9f5
//     键 "quickbar.showCommandsInOrder"(n=28)
//
// 逐句(三处一致):
//   checked = *(*(param_4+8))(bool 旗标实参);
//   app = qcoreapp_self_get();
//   QVariant(checked) → global_setting_set(app, QByteArray(键),
//     variant)(写全局设置面 — cited)。
void quickbarSetMultipleGroups(bool checked);    // 0x006cf858(190B)
void quickbarSetGroupTitle(bool checked);        // 0x006cf926(190B)
void quickbarSetCommandsInOrder(bool checked);   // 0x006cf9f5(190B)
