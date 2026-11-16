#pragma once

// OneKeyPageEnable — OneKey 页使能腿(0x006c3c0e,653B)。
//
// 出处:0x006c3c0e(653B,0021.c:54067)真身:
//   遍历 +0x38 QStackedWidget 全部页(count);
//   每页 qt_qFindChild(名 "**" → PTR_PTR_01199800 列表类)— cited;
//   命中列表:current 行 → 行条目:
//     行 == +0x70(SSH 表):双编辑清空 + FUN_0056672a(+0x50, 0, 0, 0)
//       + windowsTableSync(+0xa0)/ (+0xb0)(729B 已落);
//     行 == +0x68(Account 表):四编辑清空;
//     遍历页内 QWidget 子件(qt_qFindChildren)→ setEnabled(enabled);
//     密码位 0 → 编辑清空 + setEnabled(false);
//   页 setEnabled(enabled) 收尾。
void oneKeyPageEnable(void *dlg, bool enabled); // 0x006c3c0e(653B)
