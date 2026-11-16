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
//   HBox + HBox(按钮区)+ VBox;标签 → edit → 两复选 → spin;
//   setPlainText(初始)+ setLineWrapMode(0=NoWrap);
//   复选(0x40)setChecked(入参);spin setValue/setRange(1,…);
//   盒内加 Send 按钮;Ok(0x400)tr("&Paste") 0xc9df91;
//   Cancel(0x400000)tr("&Cancel") 0xc8a1b4;
//   布局挂接(0x48 → HBox、0x50 → HBox、stretch、0x60 → HBox;VBox:
//   0x68、0x70、HBox、0x40、HBox2);setLayout;
//   FUN_0075c132(0.45, 0.8, app, this)尺寸 — cited;
//   singleShot(0, FUN_006ca438)。
void pasteDialogBuild(void *dlg, void *initialText, bool crlfChecked); // 0x006ca94a(1330B)
