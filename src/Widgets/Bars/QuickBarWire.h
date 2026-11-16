#pragma once

class QWidget;

// QuickBarWire — QuickBar 接线族(自由函数;宿主 QuickBarFace 字段:
//   +0x40/+0x48/+0x50 三钮 + +0x60 旗标)。
//
// 出处(真身,0017.c):
//   0x0056ce72 FUN_0056ce72(570B)— 四路接线:
//     ① +0x40 clicked → QWidget::close(闭包 impl 0x0055d430);
//     ② +0x48 clicked → 闭包 0x0056f0ef(openQuickDialog 空参);
//     ③ this destroyed → 闭包 0x00569fb4(向上找 JsEngine → FUN_00767b4a);
//     ④ qApp 信号(smeta 011a6ce0,发 FUN_0090e084)→ 闭包 0x00570b20
//        (s_quickbar_showCommandsInOrder_56ea86 转发);
//   0x0056e0be FUN_0056e0be(69B)— 一次性 maximumHeight 折叠:
//     旗标 bit1 门 → setMaximumHeight(0)+ 旗标 |= 2 + singleShot(0,0x0056e22d)。

// 0x0056ce72(570B)真身。
void quickBarWire(QWidget *quickbar);
// 0x0056e0be(69B)真身。
void quickBarCollapseOnce(QWidget *quickbar);
