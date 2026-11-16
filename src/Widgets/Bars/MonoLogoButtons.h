#pragma once

#include <QWidget>

// MonoLogoButtons — 标题行三钮装配(自由函数;宿主 QuickBarFace:
//   +0x38 QHBoxLayout +0x40 CloseButton +0x48 ConfigButton +0x50 QuickButton
//   +0x58 QMenu)。
//
// 出处:0x0056d0ac s_king__monoLogo_56d0ac(1831B,0017.c)真身:
//   +0x38 = new QHBoxLayout;三枚 QToolButton(0x30,父 = 宿主):
//     CloseButton  objectName="CloseButton"  tooltip=tr("Close")(0xc89b49)
//                  icon=king::close   autoRaise setFocusPolicy(0);
//     ConfigButton objectName="ConfigButton" tooltip=tr("Config")(0xc8a3d2)
//                  icon=king::config  autoRaise setFocusPolicy(0);
//     QuickButton  objectName="QuickButton"  tooltip=tr("Quick")(0xc8a3d9)
//                  icon=king::monoLogo autoRaise setFocusPolicy(0);
//   +0x58 = new QMenu(QuickButton);QuickButton setMenu + setPopupMode(2 =
//   MenuButtonPopup)+ setText(tr("Quick"));menu setToolTipsVisible(true);
//   外布局(+0x38)margins 全零 + addStretch(1);内布局 margins 全零 +
//   setSpacing(0)+ addWidget(QuickButton)+ addLayout(外)+ addWidget(Config)
//   + addWidget(Close);宿主 setLayout(内布局)。

// 0x0056d0ac(1831B)真身(结构级;图标/文案字面全实读)。
void monoLogoBuild(QWidget *quickbar);
