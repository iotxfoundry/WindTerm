#pragma once

// TitleLabelBuild — MasterPasswordDialog 标题区装配(0x006c97d0,1552B)。
//
// 出处:0x006c97d0(1552B,0021.c:57606,语料名 s_TitleLabel_6c97d0)真身。
//
// 宿主字段(实读):
//   +0x30 提示 QLabel(<b>%1</b> 拼合);+0x38 标题 QLabel("TitleLabel");
//   +0x40/+0x48 两 0x90 密码件(FUN_005646ae — cited);
//   +0x50 按钮盒(0x400400);+0x60 标题文本拼接串;+0x68 可见旗标。
// 装配序:
//   iconLabel(QLabel,objectName "IconLabel")+ 提示 QLabel
//     (tr("Enter your master &password to allow this:") 0xc9dee8);
//   style()->pixelMetric(0x53)(FUN_006c9889 前 vtable 调 — cited);
//   QVBoxLayout;标题 = "<font color=\"darkorange\">"(0xc8a19a)+ … +
//   "</font>"(0xc9d328)→ +0x38("TitleLabel" objectName);
//   副标题 = "<b>"(0xc8b38c)+ … + "</b>"(0xc8a9b4)→ +0x30;
//   两 0x90 密码件 → +0x40/+0x48(FUN_005646ae(3)— cited);
//   盒 0x400400 → +0x50;
//   提示 QLabel:setText(🔒 0xc9df13 四字节)+ setAlignment(0x84);
//   +0x38 setAlignment(0x84);iconLabel setBuddy(+0x40 提示目标);
//   +0x40 件占位 tr("Password") 0xc9d743(FUN_0058dac2 — cited);
//   +0x48 件占位 tr("Confirm Password") 0xc9d73b(同上);
//   VBox:iconLabel、+0x38、spacing、stretch、+0x30、spacing、+0x68?、
//   +0x40、+0x48、+0x50(@006c9c40..c94);setLayout;
//   **+0x68 == 0 → hide()**(尾门 @006c9ca0)。
void masterPasswordTitleBuild(void *dlg, QLayout *layout); // 0x006c97d0(1552B)
