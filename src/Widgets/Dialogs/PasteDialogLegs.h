#pragma once

// PasteDialogLegs — Paste 对话框的公共小件三腿。
//
// 出处与要点:
//   0x006ca484(116B)行数统计 lineCount:
//     text.size()<1 → **1**;逐 UUTF-16 码元扫描:
//     '\r'(0xd)→ 行+1 且**吃掉后随 '\n'**(CRLF 一步);
//     '\n'(0xa)→ 行+1。
//     ⇒ CRLF 计 1 行,行数 = 分隔符数 + 1。
//   0x006ca4f8(503B)字数表刷新(timeout 槽):
//     document()->toPlainText() → lineCount → tr("&Text: %1 lines,
//     %2 characters") 0xc9df20 → +0x68 QLabel setText。
//   0x006ca36a(198B)统计定时器:+0x78 空则 new QTimer(标志位 |1)+
//     timeout → FUN_006ca4f8;start(+0x78)。
//   0x006ca438(75B)singleShot 槽:启定时器 + Ok(0x400)按钮 setFocus(7)。
//   0x006ca2de(131B)spin valueChanged(角色 2):fontMetrics
//     (+0x28 件字体)horizontalAdvance(' ')×值 → +0x70
//     QPlainTextEdit setTabStopDistance(**实参折叠 — 未回 asm**)。
//   0x006ca13a(161B)密码腿(MasterPasswordDialog accepted):
//     +0x40 text() → s_application_masterPassword_80542c(单例, 文本)
//     — cited;通过 → accept();失败 → FUN_006c9f66(401B 提示 — cited)
//     + selectAll + +0x40 setFocus(3)。
void pasteLineCount(const QString &text, int *outLines, int *outChars); // 0x006ca484(116B)
void pasteStatsTimerStart(void *dlg);                                   // 0x006ca36a(198B)
void pasteStatsInit(void *dlg);                                         // 0x006ca438(75B)
