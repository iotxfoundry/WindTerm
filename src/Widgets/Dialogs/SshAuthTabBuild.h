#pragma once

// SshAuthTabBuild — 认证方法页装配(OneKey SSH 页 / TableItemDialog 共用)。
//
// 出处:0x006c6880(1728B,0021.c:55717,语料名 ssh_authTabBuild)真身。
//
// 宿主字段(实读):
//   +0x30 方法名 QString;+0x38 说明文本 QString;
//   +0x40 QDialogButtonBox(Ok|Cancel 0x400400);
//   +0x48 说明 QLabel;+0x50 首输入件;+0x58 次输入件。
//
// 三分支(方法名 == +0x30):
//   "Password"(==0 首查):&Expect: 0xc9daf4 / &Send: 0xc9dafd /
//     "Enter a string to wait for and a text to be sent." 0xc9db20;
//   "Keyboard Interactive":&Challenge: 0xc9db04 / &Response: 0xc9db10 /
//     "Enter a challenge and response." 0xc9db58;
//   "Public Key":&Identity file: 0xc8adb4 / &Passphrase: 0xc8adc4 /
//     "Select an identity file for the %1 system." 0xc9db78,拼
//     "<font color=\"darkorange\">%1</font>"(0xc8a19a/0xc9d328)后 arg;
//   其他名(**含 "Account"**)→ 三标签全空串。
// 件选(第二分支,与上面独立):
//   "Account" → 0x90 密码件 FUN_005657f6 — cited;
//   "Public Key" → 0x80 文器件 FUN_005628c0(1,…)— cited;
//   其余 → searchEdit_init(0x70)— cited;
//   次件恒 = FUN_005646ae(0x90)。
// 布局:QVBoxLayout + QFormLayout(setLabelAlignment(2)=AlignRight);
//   两行 addRow(标签对);vbox:+0x48 标签 + form + +0x40 按钮盒;
//   setLayout;tabOrder +0x50 → +0x58 → +0x40;
//   singleShot(0, FUN_006c5f8b:焦点 +0x50 + 校验腿 0x006c5e40);
//   FUN_0075c132(0.4, 0, app, this)尺寸收尾 — cited。
void sshAuthTabBuild(void *dlg, QLayout *layout); // 0x006c6880(1728B)
