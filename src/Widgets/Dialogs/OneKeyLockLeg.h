#pragma once

class QString;

// OneKeyLockLeg — 锁定腿 + 页使能腿(OneKey Manager)。
//
// 出处:0x006c4792(642B,0021.c:54276)真身 + 0x006c4a56(227B)真身。
//
// 0x006c4792(dlg, unlocked):
//   +200(C8) = unlocked;
//   解锁(true):
//     qt_qFindChildren(QMetaObject 0x01199bc0 = ListWidgetFace,name 空,
//       递归 1)遍历 → 每件 currentIndex()(sret local_78)→
//       s_terminal_expect_username_6c3eb6(dlg, &idx, 无效行块)
//       (@006c485a/68,真身转写;QList 清理 006c7220 = 语言面);
//     标题 = tr("Click the &key to prevent further changes.") 0xc9dd18
//       + "🔑 <font color=\"darkorange\">"(0xc9dd48)+ "</font>"(0xc9d328)
//       → FUN_005d4f90(锁钮文本 — cited);
//   锁定(false):
//     标题 = tr("Click the &lock to make changes.") 0xc9dd68
//       + "🔒 <font color=\"darkorange\">"(0xc9dd90)+ "</font>" 同上;
//   FUN_006c3c0e(dlg, unlocked)(653B 页使能腿 — cited);
//   按钮盒 Ok(0x400)→ setEnabled(asm @006c4931:movzbl 0xc8(%rbp) → esi)。
//
// 0x006c4a56(dlg)(227B):**点击锁钮**:
//   +200 已解锁 → FUN_006c4792(dlg, 0) 直接锁回;
//   未解锁 → tr("OneKey Manager is trying to modify the onekey settings.")
//     (0xc9ddb0 拼接处)确认(masterPassword 面 0x00761950 — cited)
//     → FUN_006c4792(dlg, ok);成功且树在 → 树 setFocus(3)。
void oneKeyApplyLock(void *dlg, bool unlocked);  // 0x006c4792(642B)
void oneKeyToggleLock(void *dlg);                // 0x006c4a56(227B)
