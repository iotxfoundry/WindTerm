#pragma once

// WindowsTableSync — 会话三平台表格同步腿(0x006c348e,729B)。
//
// 出处:0x006c348e(729B,0021.c:53520,语料名 s_session__windows_6c348e)真身。
//
// 宿主:+0xb0 主表(QTableWidget);param_2 = 目标表指针。
// 逐句:
//   表 != +0xb0 → clearContents();resizeRowsToContents();返回;
//   rowCount == 3:逐列(0..2)item(i)→ setData(0, 空串)(清显示);
//   else:
//     名单 {"Linux","macOS","Windows"}(三 fromAscii 实读,序如此);
//     clearContents();setRowCount(row);
//     逐列取名单[row] → 显示名:
//       "Linux" → 图标 "session::linux"(0xc9dc4e)
//       "macOS" → "session::apple"(0xc9dc5d)
//       "Windows" → "session::windows"
//       (theme_icon_load_svg;**macOS 的图标名是 apple**)。
//     QTableWidgetItem(icon, 名, 0)→ setItem(row, col, …);
//   resizeRowsToContents() 收尾(两腿共用)。
//
// 调用面:expectUsernameFill(0x006c3eb6)在 kind==1 腿里对 +0xa0/+0xb0
//   两表各调一次(写回场景);FUN_006c3c0e(页使能)也引用。
void windowsTableSync(void *dlg, void *table); // 0x006c348e(729B)
