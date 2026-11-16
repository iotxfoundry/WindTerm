#pragma once

class QString;

// OneKeyDuplicateCmd — OneKey Manager 的"复制行"腿(0x006c1b1a,927B)。
//
// 出处:0x006c1b1a(927B,0021.c:52801,语料名 listwidget_appendDupSuffix)真身。
//
// 逐句:
//   FUN_006c0994(dlg, -1) — cited(表单写回前置);
//   view = FUN_006bed62() — cited;空返回;
//   row = currentRow();src = FUN_006bf0d8(view, row)(行→配置下标)— cited;
//   src == -1 → 返回;name = 条目 +0 名(FUN_006591e4 — cited);
//   重名集 = QHash<QString> 已有名遍历填充(@006c1c76..0x1d29);
//   n = 2 起,后缀模板 **" (%1)"**(0x006c1d79 fromAscii n=5 实读,
//     QString::arg(n))拼到副本名,直到不撞集;
//   FUN_00650ac6(name)(80B:**QUuid::createUuid → +0x10 uuid 重赋**)—
//     副本获新 uuid;
//   FUN_006c1506(dlg, name)(209B,本带已落真身)插入行;
//   FUN_00bedc0(dlg)(342B)树刷新 — cited。
void oneKeyDuplicateCmd(void *dlg); // 0x006c1b1a(927B)
