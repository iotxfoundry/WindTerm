#pragma once

// OneKeyMoveLeg — 跨列表搬移腿(0x006c441a,372B)+ 触发槽(0x006c458e,53B)。
//
// 出处:
//   0x006c458e(53B)singleShot 槽(FUN_006c55c0 ctor 收尾):先
//     FUN_006c441a(搬移腿)后 **s_session_oneKey_6c2dc6(1547B,本带已落
//     OneKeySessionTree)** —— 顺序固定:搬移 → 树装载;
//   0x006c441a(372B):
//     model = FUN_00652c4a(单例)— cited;+0xd0 缓存 != model+0 →
//       FUN_006593d6(取条目表)+ swap + FUN_00659460(旧表释放)— cited;
//     model 首条目起逐条:FUN_006be720(可造项)— cited →
//       kind==1 → +0x70(SSH 列表)insertItem(count);
//       kind==2 → +0x68(Account 列表)insertItem(count);
//     收尾:两列表(count==0 → FUN_006c3c0e(dlg, 0)页禁用;
//       非空 → FUN_006c3c0e(dlg, 1)+ setFocus + setCurrentItem(0x13))。
void oneKeyInitialFill(void *dlg); // 0x006c441a(372B)
void oneKeyDeferredInit(void *dlg); // 0x006c458e(53B)
