#pragma once

#include <QVariantMap>

// ExpectFormSave — Expect 页表单 ⇄ 配置写回(OneKey kind==1 主腿)。
//
// 出处:0x006c0994(593B,0021.c:52138)真身。
//
// 宿主字段(实读):
//   +0x40 用户名 QLineEdit;+0x48 密码件;+0x50 复选(位 0 &1);
//   +0x78/+0x88 两 expect 载荷串槽;+0xa0/+0xb0 两 expect 表;
//   +0xd0 配置条目表。
// 逐句:
//   idx = FUN_006bf0d8(view, currentRow 或 param_2)(行→配置下标)— cited;
//   idx == -1 → 返回;entry = 条目表[idx](+0xd0 面);
//   kind == entry+8:
//     kind==1(SSH):+0x40/+0x48 双 text() → s_session_user_6516ea(写)— cited;
//       密码使能位 = +0x50 byte&1;
//       expectDialog_collectRows(+0xb0)(批 357 已落 ExpectDialogFace)
//         → toMap → FUN_006513ee(entry, "Password" 键比对写,348B — cited);
//       collectRows(+0xa0) → 同上;
//       s_PasswordEnabled_65157a(entry, 位)(320B — cited);
//       FUN_00651a4a / FUN_00651876(读清两个 map — cited);
//     kind==2(Account):双 text() → s_text_matchWholeWord_56540a ×2
//       (载荷串 — cited)+ entry +0 名写 + QString::operator= ×2
//       (+0x20/+0x18 载荷槽)。
void expectFormSave(void *dlg, int row); // 0x006c0994(593B)
