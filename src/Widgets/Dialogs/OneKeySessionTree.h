#pragma once

#include <QList>
#include <QPair>
#include <QString>

// OneKeySessionTree — Sessions 页会话树装载(0x006c4fa0 的数据腿)。
//
// 出处:0x006c2dc6(1547B,0021.c:53333,语料名 s_session_oneKey_6c2dc6)真身。
//
// 数据面(实读):
//   会话配置表 = 单例 DAT_011c2200 的 +0xe0 数组;逐项:
//     "session.uuid"(空缺 → 空)/"session.icon"(空缺 → 空)/
//     "session.oneKey"(空缺 → 空)三键(json_get_string_default);
//   s_session_group_805a3e(组名)/ s_session_label_8062b6(label,1)取显示面;
//   **门**:uuid 非空 && label 非空,二者其一为空 → 该项**整个跳过**;
//   组名非空 → 显示名前插 "%1 / " 组前缀;
//   图标:session.icon 非空 → theme_icon_load_svg;否则用 FUN_0075727c
//     预取的默认图标;
//   oneKey 查表 FUN_00652c5a(onekey 单例, uuid):
//     命中 → 项图标 FUN_006509b6(kind 图标)/ 名 FUN_006509c8(空 → tr("None"));
//     未命中 → 空图标 + tr("None") 0xca0371;
//   项对:FUN_006bdebc(默认图标腿, selectable=0)+ FUN_006bdebc(onekey 腿, 1);
//   两项 appendRow;收尾:表头 tr("Session") 0xcba2c0 / tr("OneKey") 0xc9dbde
//   setHorizontalHeaderLabels → 模型挂树(FUN_0058c856 — cited)→
//   sortByColumn(0,0) / setColumnWidth(0)(折叠实参 — 未回 asm)/
//   FUN_0058bb9a(0) — cited;**末尾必调重建** 0x006c12d0。
void oneKeyLoadSessionTree(void *dlg); // 0x006c2dc6(1547B)
