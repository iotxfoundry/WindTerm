#pragma once

#include <QString>

// PasswordAcceptLeg — PasswordDialog 确认腿(0x006ca13a,161B)。
//
// 出处:0x006ca13a(161B,0021.c:57960)真身:
//   text = FUN_006ca128(18B:+0x40 text())— cited;
//   ok = s_application_masterPassword_80542c(单例, text)— cited;
//   ok → QDialog::accept();
//   否则 → FUN_006c9f66(401B 提示刷新 — cited)
//     + +0x40 selectAll + setFocus(3)。
//
// 结构事实(PasswordDialogFace 补充):+0x58/+0x60 两入参 QString
//   (ctor 0x006c9e70 引用计数持有);+0x40 密码框;+0x68 行数标签。
void passwordAccept(void *dlg); // 0x006ca13a(161B)
