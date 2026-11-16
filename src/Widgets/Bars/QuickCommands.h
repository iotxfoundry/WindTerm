#pragma once

#include <QString>

// QuickCommands — 快捷命令三条数据腿(QuickBar 命令列表)。
//
// 出处:
//   0x006cfd2c(157B)当前项 uuid:列表 +0x78 item(currentRow);
//     item->data(0x100).toString() → **QUuid**(空 → 0xffffffff);
//   0x006cfdd9(98B)命令上移/交换(拖放闭包 FUN_0055ede2 的执行体):
//     两行各 FUN_006cfd2c 取 uuid;双 -1 门;json_valueAt(表 +0x38, a/b)
//     → FUN_00aee960(交换)— cited;
//   0x006cfe3b(85B)删除行:FUN_006cfd2c 取下标;-1 门;
//     json_value_init_by_type(空, 0)+ json_value_remove_take(表, idx)
//     — cited。
int quickCommandsCurrentIndex(void *bar);              // 0x006cfd2c(157B)
void quickCommandsSwap(void *bar, int rowA, int rowB); // 0x006cfdd9(98B)
void quickCommandsRemove(void *bar, int row);          // 0x006cfe3b(85B)
