// TriggerActionDialogFace.cpp — 触发器动作对话框(批 476)
#include "Widgets/Dialogs/TriggerActionDialogFace.h"

#include "Widgets/Controls/SearchEditFace.h"
#include "Widgets/Settings/TriggerPageFace.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QTimer>
#include <QVBoxLayout>

// FUN_006ff1a0(647B)工厂型 ctor 真身
TriggerActionDialogFace::TriggerActionDialogFace(QWidget *parent)
	: QDialog(parent, Qt::WindowFlags(0)) // @006ff1c9(new 0x48)
{
	// vtable TriggerActionDialog_vtable / 副 0118bef0(C++ 自洽)
	setWindowTitle(QStringLiteral("Action"));             // tr(0xc9fcf1)
	setAttribute(Qt::WA_DeleteOnClose /*0x37*/, true);     // @006ff22c
	build();                                              // @FUN_006fe066(393B)
	body();                                               // @FUN_006f9f3c(1369B)
	// connect(finished → 闭包 impl FUN_0070331a)@006ff2xx — cited
}

// FUN_006fe066(393B,0022.c:26810)装配真身(结构段;asm 实读 0x6fe110..0x6fe175)。
void TriggerActionDialogFace::build()
{
	auto *vbox = new QVBoxLayout;                                    // @006fe085(0x20)
	auto *form = new QFormLayout;                                    // @006fe09c(0x20,父 0)
	m_edit30 = new SearchEditFace(this);                             // @006fe0b3(new 0x70 + searchEdit_init)
	m_body38 = new TriggerActionWidgetFace(6);                       // @006fe0d3(new 0x78 + FUN_006fdcde(,6,0))
	m_box40 = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel); // @006fe0f3(0x400400)
	form->setRowWrapPolicy(QFormLayout::WrapAllRows /*2*/);          // @006fe104(setRowWrapPolicy 2)
	form->addRow(tr("&Label:"), m_edit30);                           // tr 0xc9fed9;asm:rdx=+0x30 @006fe139
	form->addRow(m_body38);                                          // 单参 addRow @006fe14d
	vbox->addLayout(form);                                           // @006fe15a
	vbox->addWidget(m_box40);                                        // @006fe16a
	setLayout(vbox);                                                 // @006fe175
	QWidget::setTabOrder(m_edit30, m_body38);                        // @006fe182
	QWidget::setTabOrder(m_body38, m_box40);                         // @006fe18f
	QTimer::singleShot(0, this, [this]() {                           // @006fe1bd(singleShotImpl)
		// FUN_00702e75 — cited(尾腿未转写)
	});
	// FUN_0075c132(0.35 /*0x3fd6666666666666*/, 0.3 /*0x3fd3333333333333*/,
	//   qApp, this)— cited(尺寸收尾)。
}

// FUN_006f9f3c(1369B)遍历子件接线真身(结构段)
void TriggerActionDialogFace::body()
{
	if (m_body38 == nullptr)
		return;
	const QList<QWidget *> kids = m_body38->findChildren<QWidget *>(); // @006f9f96(递归=1)
	for (QWidget *w : kids) {
		if (w == nullptr)
			continue;
		// dynamic_cast 到 0x1198430(页类型);命中 → 逐项 connect — cited
		Q_UNUSED(w);
	}
}
