#pragma once

class QString;

// FilterPaneConnect — TableItemDialog 的接线腿(0x006c644c,1062B)。
//
// 出处:0x006c644c(1062B,0021.c:55612,语料名 filterPane_connectSignals)真身。
//
// 逐句:
//   view = +0x50:
//     dynamic_cast → 0119cf30 类:其 FUN_008fa97a 信号 → 闭包 FUN_006c5fc9
//       (117B:+0x70=1 标记 + FUN_0056200c 清理 — cited);
//     dynamic_cast → 01195a90 类:其 FUN_008f12ba 信号 → FUN_006c5e40
//       (校验腿,PMF 壳 FUN_006c5d50);
//   +0x50 QLineEdit::textChanged → FUN_006c5e40(PMF FUN_006c5d50);
//   +0x58 QLineEdit::textChanged → FUN_006c5e40(同上);
//   +0x40 按钮盒 accepted → QDialog::accept(PMF 0x1b9,壳 FUN_006b2420);
//   +0x40 按钮盒 rejected → QDialog::reject(PMF 0x1c1,同壳)。
void filterPaneConnectSignals(void *dlg); // 0x006c644c(1062B)
