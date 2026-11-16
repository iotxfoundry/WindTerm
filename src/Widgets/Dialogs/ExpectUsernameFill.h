#pragma once

#include <QVariant>

// ExpectUsernameFill — Expect 页选中行回填腿(0x006c3eb6,1223B)。
//
// 出处:0x006c3eb6(1223B,0021.c:53883,语料名
// s_terminal_expect_username_6c3eb6)真身。
//
// 逐句:
//   行块 param_3 有效(x≥0, y≥0, 模型非空)→ FUN_006c0994(dlg,-1)
//     (写回前置,593B — cited);
//   param_2 无效 → enabled=0 收尾;
//   idx.data(0x100).toString() = uuid;FUN_006beff0(配置下标)— cited;
//   idx==-1 → enabled=0;
//   entry = 条目表[idx];kind = entry 内类别(局部 0x70):
//     kind==1(SSH):
//       s_PasswordEnabled_650fea(156B — cited);FUN_00651224("Public Key"
//         map 取,162B — cited);FUN_006510a4("Keyboard Interactive"
//         map 取,162B — cited);
//       +0x40 setText(用户名);密码位 0 → +0x48 clear();否则
//         filterline_setText(+0x48, 密码)(cited);+0x48 setEnabled(位);
//       FUN_0056672a(+0x50, 位, 0, 0)(三态钮 — cited);
//       expectDialog_saveRows(+0xb0, "Public Key" map)
//         / saveRows(+0xa0, "Keyboard Interactive" map)(批 357 已落);
//     kind==2(Account):
//       FUN_00650b86(用户 expect 串,65B:**缺省
//         "username:|login:"** — cited);
//       FUN_00650a84(密码 expect 串,65B:**缺省
//         "password:|password for \\S+:"** — cited);
//       串空 → global_setting_get("terminal.expect.username" /
//         "terminal.expect.password")— cited;仍空 → 上述缺省;
//       filterline_setText(+0x78, 串)+ FUN_0056501c(+0x78, 0, 1)(cited);
//   enabled = 1;FUN_006c3c0e(dlg, enabled)(653B 页使能腿 — cited)。
void expectUsernameFill(void *dlg, void *index, void *rowBlock); // 0x006c3eb6(1223B)
