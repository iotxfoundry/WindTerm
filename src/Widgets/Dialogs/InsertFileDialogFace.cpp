// InsertFileDialogFace.cpp — 插入文件对话框(批 425)
#include "Widgets/Dialogs/InsertFileDialogFace.h"

#include <QDialogButtonBox>
#include <QLabel>

// FUN_0072facc(74B)ctor 真身
InsertFileDialogFace::InsertFileDialogFace(QWidget *parent)
	: QDialog(parent, Qt::WindowFlags(0)) // @0072facc
{
	buildA();                             // @FUN_0072f7b2(716B)
	wire();                               // @FUN_0072f49e(229B)
}

// FUN_0072f7b2(716B)装配 A — 结构段(cited)
void InsertFileDialogFace::buildA() {}

// FUN_0072f49e(229B)接线真身
void InsertFileDialogFace::wire()
{
	// +0x50 信号 FUN_008fa97a → 闭包 impl FUN_0072f350(smeta 0119d160) — cited
	if (auto *box = qobject_cast<QDialogButtonBox *>(m_buttons40)) { // +0x40
		connect(box, &QDialogButtonBox::accepted, this, &QDialog::accept);
		connect(box, &QDialogButtonBox::rejected, this, &QDialog::reject);
	}
}

// FUN_0072f584(517B)标签/标题真身
void InsertFileDialogFace::applyLabels(const QString &a, const QString &b)
{
	setWindowTitle(QStringLiteral("Insert File"));    // tr(0xca1ab1)
	if (auto *l = qobject_cast<QLabel *>(m_label48))
		l->setText(QStringLiteral("&File:"));          // tr(0xc9e39f)
	if (auto *w = qobject_cast<QLabel *>(m_f60))
		w->setText(a);                                 // @+0x60 setText
	if (auto *w = qobject_cast<QLabel *>(m_f68))
		w->setText(b);                                 // @+0x68 setText
}

// ───────── 收口(2026-11-16):析构 + sizeof ─────────
// dtor 0x0072f424(86B)真身:唯一字段 **+0x30 QString** → QDialog 析构。
//   (ctor 注释里 +0x40..+0x68 的控件都是 QObject 子对象,由父子链释放,
//    不在 dtor 里出现 —— 这正是"字段数 ≠ dtor 释放次数"的典型。)
// deleting 0x0072f480(23B)真身:operator_delete(_, **0x78**)。
// metaObject 0x00905c9a / metacast 0x00905cb2 / metacall 0x00905cf4(5B,纯转发)。
