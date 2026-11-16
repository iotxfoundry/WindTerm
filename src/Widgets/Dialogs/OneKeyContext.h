#pragma once

class QString;

// OneKeyContext — OneKey Manager 的行右键菜单(0x006c1eea,590B)。
//
// 出处:0x006c1eea(590B,0021.c:52928)真身。
//
// 逐句:
//   QMenu menu(宿主);
//   sub = menu.addMenu(tr("&Set OneKey") 0xc9dbd9);
//   sub->addAction(tr("None") 0xca0371);
//   遍历配置条目(=0xd0 头..0xc 尾):
//     kind != 上一个 kind → addSeparator()(**组间分隔线**);
//     每 entry:addAction(名(FUN_006509c8 — cited), 图标(FUN_006509b6 — cited));
//     action->setData(uuid@+0x10)(QString 构造);
//   sub triggered → view_handleRowAction(0x006c4b51 — cited);
//   exec(QWidget::mapToGlobal(宿主 +0xb8))。
void oneKeyRowContextMenu(void *dlg); // 0x006c1eea(590B)
