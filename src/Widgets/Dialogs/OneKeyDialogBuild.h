#pragma once

class QLayout;

// OneKeyDialogBuild — OneKey Manager 的三条装配腿(build 族)。
//
// 宿主字段(0x006c5300 实读):
//   +0x30 QTabBar;+0x38 QStackedWidget;+0x58 QToolButton(锁定钮);
//   +0x60 QDialogButtonBox(Ok|Cancel,0x400400);+0xb8 会话树(见 Pages);
//   +0xc0 复制钮委托槽(0x006c4fa0 实写)。
// 尺寸收尾:FUN_0075c132(0.8, 0.75, app, this)— 两条 build 腿共用(cited)。
//
// 三条腿:
//   0x006c5300 主装配(QVBoxLayout+QGridLayout;三页 addWidget;Ok/Cancel
//              文案 tr("Ok") 0xc9e1cd / tr("Cancel") 0xc8a1b5)
//   0x006c4fa0 Sessions 页(QVBoxLayout + 树(s_TreeView_58c362 — cited)+
//              列宽 0/1(0xc9de00/04 = 0/1)+ 右键策略 3;
//              property("name")="OneKeyPageSession";tab tr("Sess&ions")
//              0xc9dcda)
//   0x006c2878 SSH 页(四个 QLabel &Username:/&Password:/Public &Key:/
//              Keyboard &Interactive: + QFormLayout;三路 FUN_006c2170
//              认证子页("Keyboard Interactive"/"Public Key");
//              property("name")="OneKeyPageSsh";tab tr("&SSH") 0xc9dc43;
//              图标 king::oneKeySSH)

void oneKeyDialogBuild(void *dlg, QLayout *layout);     // 0x006c5300(639B)
void oneKeyPageSession(void *dlg, QLayout *layout);     // 0x006c4fa0(776B)
void oneKeyPageSsh(void *dlg, QLayout *layout);         // 0x006c2878(1185B)
