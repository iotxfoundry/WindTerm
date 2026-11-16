// 出处:0x006c5300(639B)/ 0x006c4fa0(776B)/ 0x006c2878(1185B)真身。

#include "Widgets/Dialogs/OneKeyDialogBuild.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QStackedWidget>
#include <QTabBar>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidget>

#include "App/ThemeIcons.h"
#include "Widgets/Dialogs/OneKeyDialogPages.h"

namespace {
constexpr int kStretch0 = 0;

// 0x006c2170(1736B)认证子页装配:名字 == "Public Key" → 树表槽 +0xa0/+0xb0;
//   名字 == "Keyboard Interactive" → 槽 +0x98/+0xa0;其余名**不建页**
//   (仅造 QWidget 0x48 + combo_makeSearchCombo — cited)。文案 tr("Challenge")
//   0xc9dbf3 / tr("Response") 0xc9dbfd / tr("System") 0xd0d382 /
//   tr("Identity File") 0xc9dbe5。
void authSubPage(void *dlg, const QString &kind)
{
	Q_UNUSED(dlg);
	Q_UNUSED(kind); // FUN_006c2170 — cited(树表/滑槽接线全在池,未转写)
}

// 0x006c4792(642B)锁定腿:masterPassword 确认(0x006c4a56 触发)后
//   +200(C8)置位;锁/解锁两态文案(0xc9dd18 "Click the &key …" /
//   0xc9dd68 "Click the &lock …" + 🔑/🔒 emoji + </font>)→ FUN_005d4f90(cited)。
void applyLockState(void *dlg, bool unlocked) { Q_UNUSED(dlg); Q_UNUSED(unlocked); } // FUN_006c4792 — cited
} // namespace

// 0x006c5300(639B)真身。
void oneKeyDialogBuild(void *dlg, QLayout *layout)
{
	auto *vbox = new QVBoxLayout;                       // @006c5321
	auto *grid = new QGridLayout;                       // @006c5336
	vbox->setSpacing(0);                                // @006c5345(实参折叠,值 0 — cited)
	vbox->setContentsMargins(0, 0, 0, 0);               // @006c5356
	grid->setContentsMargins(0, 0, 0, 0);               // FUN_006bef64 — cited(4 枚 PM)
	auto *tabs = new QTabBar;                           // @006c5396 → +0x30
	auto *stack = new QStackedWidget;                   // @006c53b1 → +0x38
	auto *lockBtn = new QToolButton;                    // FUN_005d4e80 — cited → +0x58
	auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel); // +0x60
	lockBtn->setAutoRaise(true);                        // @006c5402
	lockBtn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon); // @006c5410(=1)
	box->button(QDialogButtonBox::Ok)->setText(QObject::tr("Ok"));         // 0xc9e1cd
	box->button(QDialogButtonBox::Cancel)->setText(QObject::tr("Cancel")); // 0xc8a1b5
	oneKeyPageSsh(dlg, nullptr);                        // 0x006c2878 @006c5432
	// king::oneKeyAccount 页 0x006bf160 — cited(不在本带)
	oneKeyPageSession(dlg, nullptr);                    // 0x006c4fa0 @006c5440
	applyLockState(dlg, false);                         // FUN_006c4792 @006c544a(=0)
	grid->addWidget(stack, 0, 0, 1, 8);                 // @006c5454
	grid->addWidget(lockBtn, 1, 0, 1, 6);               // @006c5467
	grid->addWidget(box, 1, 6, 1, 2);                   // @006c547a
	vbox->addWidget(tabs);                              // @006c548d
	vbox->addLayout(grid);                              // @006c5499
	layout->addWidget(static_cast<QWidget *>(dlg));     // 占位:setLayout(param_1) — cited
	// FUN_0075c132(0.8, 0.75, app, this)— cited(尺寸收尾,两条腿共用)
}

// 0x006c4fa0(776B)真身:Sessions 页。
void oneKeyPageSession(void *dlg, QLayout *layout)
{
	auto *page = new QWidget;                           // @006c4fc5
	Q_UNUSED(layout);                                   // FUN_0057eb0c(0x80 筛件)— cited
	auto *vbox = new QVBoxLayout;                       // @006c4ff1
	// 树 = s_TreeView_58c362(host,0,1,dlg)换绑 CategoryTree — cited;
	//   setEditTriggers(3)/setExpandsOnDoubleClick(false)/首字节清 1
	//   /FUN_0058c6f2(1)→ 宿主 +0xb8 @006c5036-5055。
	//   列宽表 append 0/1(DAT_00c9de00/04)→ FUN_0058c9de — cited;
	//   复制钮委托 0x0053debc(vt10)→ 宿主 +0xc0 @006c5078;
	//   候选件 0x0053397c @006c50ba;setContextMenuPolicy(3);
	//   FUN_0058bc66 / FUN_0058c152(1, delegate)— cited。
	page->setProperty("name", QStringLiteral("OneKeyPageSession")); // @006c51b6(0xc90205)
	// tab:tr("Sess&ions") 0xc9dcda → +0x30 QTabBar::addTab;stack addWidget — cited
	Q_UNUSED(vbox);
}

// 0x006c2878(1185B)真身:SSH 页。
void oneKeyPageSsh(void *dlg, QLayout *layout)
{
	auto *page = new QWidget;                           // @006c289f
	// 顶部小件 FUN_006be86e(dlg, 1) → +0x70("No onekey available" 0xc9dba3)
	//   — cited(0x48 ListPanel)。
	auto *userLabel = new QLabel(QObject::tr("&Username:"));            // 0xc9dc06
	auto *passLabel = new QLabel(QObject::tr("&Password:"));            // 0xc8ad83
	auto *keyLabel = new QLabel(QObject::tr("Public &Key:"));           // 0xc9dc11
	auto *kiLabel = new QLabel(QObject::tr("Keyboard &Interactive:"));  // 0xc9dc1e
	auto *form = new QFormLayout;                       // @006c29db
	auto *grid = new QGridLayout;                       // @006c29f0
	auto *userEdit = new QLineEdit;                     // @006c2a07 → +0x40
	Q_UNUSED(layout);                                   // 0x90B 密码件 FUN_005646ae — cited → +0x48
	Q_UNUSED(layout);                                   // overlay busy 件(0xa0)— cited → +0x50
	authSubPage(dlg, QStringLiteral("Keyboard Interactive")); // @006c2a67
	authSubPage(dlg, QStringLiteral("Public Key"));           // @006c2a8c
	// 四枚 setBuddy(折叠实参,未回 asm —— 对应行:用户/密码/公钥/KI)
	form->setContentsMargins(0, 0, 0, 0);
	form->addRow(userLabel, userEdit);                  // 行序:折叠实参 ×6 未回 asm,见踩坑 18
	form->addRow(kiLabel, static_cast<QWidget *>(nullptr)); // 占位 — cited
	auto *hbox = new QHBoxLayout;
	hbox->setContentsMargins(0, 0, 0, 0);
	hbox->addStretch(0);
	form->addRow(QString(), hbox);
	grid->setContentsMargins(0, 0, 0, 0);               // FUN_006bef36 — cited(1 枚 PM)
	page->setProperty("name", QStringLiteral("OneKeyPageSsh")); // @006c2c53
	// tab:tr("&SSH") 0xc9dc43 + 图标 king::oneKeySSH(theme_icon_load_svg)→ addTab;
	// stack addWidget(+0x38)@006c2ce4 — cited
}
