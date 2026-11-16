#pragma once

// OneKeyConfirm — OneKey 对话框确认腿(0x006c0c3e,1512B)。
//
// 出处:0x006c0c3e(1512B,0021.c:52327,语料名 s_session_oneKey_6c0c3e)真身。
//
// 逐句:
//   FUN_006c0994(dlg, -1)(表单写回)— cited;
//   FUN_00656802(单例, +0xd0)(配置表刷盘 — cited);
//   model = +0xb8 树模型(FUN_0058c75c — cited);空 → accept 收尾;
//   行数 ≤0 → 跳过扫描;
//   逐行 i:item(i, 0)/item(i, 1)双 data(0x100).toString()
//     (**uuid 列 0、载荷列 1 两个值都取**);
//   QString→utf8→std::string(Ghidra 内联 SSO 块,@006c0dff..0x0e5b);
//   **空载荷门**:两列皆空 → 跳过写(@006c0ebb..0x0ed9);
//   json_value_assign_stdstring / copy_ctor(空时 DAT_00d38120);
//   FUN_00810c4e(会话单例, uuid, **"session.oneKey"**, 载荷, 0)
//     → 命中置 local_9d;
//   收尾:local_9d(有写)→ FUN_00806958(单例)(保存触发 — cited);
//   qApp topLevelWidgets 遍历 → 每窗 findChildren("OneKeyComboBox")
//     → s_session_oneKey_652d46(866B 刷新 — cited);
//   FUN_0069eab0 — cited;QDialog::accept()。
void oneKeyConfirm(void *dlg); // 0x006c0c3e(1512B)
