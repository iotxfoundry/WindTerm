#pragma once

// PasteDialogBuild — Paste 对话框装配腿(0x006ca94a,1330B)。
//
// 出处:0x006ca94a(1330B,0021.c:58342,语料名 s_king__start_6ca94a ——
// **名不副实**,实为 Paste 页装配)真身。
//
// 宿主字段(实读):
//   +0x40 "Co&nvert CRLF and LF to CR" 复选 0xc9df57;
//   +0x48 "C&onvert tab to spaces:" 复选 0xc9df3f;
//   +0x50 QSpinBox;+0x58 "&Send Line By Line" 按钮(图标 king::start
//     theme_icon_load_svg)0xc9df7e;+0x60 按钮盒(0x400400,Send 按钮
//     以 0 角色并入);+0x68 标签;+0x70 QPlainTextEdit。
// 装配序:
//   HBox(btnRow)+ HBox(sendRow)+ VBox(col);标签 → edit → 两复选 → spin;
//   setPlainText(宿主 +0x38 初始文案)+ setLineWrapMode(0=NoWrap);
//   复选(+0x40)setChecked(**常量 1**,asm @006cabf7 — 非入参);
//   spin setValue(**4**,asm @006cac05)/setRange(**1,16**,asm @006cac13);
//   盒内加 Send 按钮(角色 0);Ok(0x400)tr("&Paste") 0xc9df91;
//   Cancel(0x400000)tr("&Cancel") 0xc8a1b4;
//   布局挂接(btnRow:0x48、0x50、stretch;sendRow:0x60;
//   col:0x68、0x70、btnRow、0x40、sendRow);setLayout(col);
//   FUN_0075c132(0.45, 0.8, app, this)尺寸 — cited;
//   singleShot(0, dlg, 槽 FUN_006ca438)@006cadb9(asm 0x6cada0 lea 槽函数)。
// **勘正(批 5xx)**:语料入参仅 dlg 一枚(ctor FUN_006caf18 单传 param_1;
//   crlfChecked/spinValue 均为装配内常量),旧签名 (dlg, initialText,
//   crlfChecked) 系误读。
void pasteDialogBuild(void *dlg); // 0x006ca94a(1330B)
