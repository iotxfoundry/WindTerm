// TransferAskFace.cpp — 传输覆盖策略下拉(批 385)
#include "Widgets/Dialogs/TransferAskFace.h"

#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QVariant>

// dialog_add_yn_combo(1482B,0021.c:47258)真身
void TransferAskFace::addOverwriteCombo(QWidget **host, bool withAppend, int row)
{
	if (host == nullptr || host[0] == nullptr)
		return;
	auto *label = new QLabel(QStringLiteral("When destination file &exists:")); // tr(0xc9d920)
	auto *combo = new QComboBox(host[0]);           // new 0x30,父 = 宿主
	combo->setObjectName(QStringLiteral("overwriteCombo")); // 语料宿主 +0x40 槽(此处以命名承接)

	combo->addItem(QStringLiteral("Overwrite"), QVariant(QStringLiteral("-y")));       // 0xc9da0a
	combo->addItem(QStringLiteral("Overwrite when source file newer"),
	               QVariant(QStringLiteral("-n")));                                    // 0xc9d940
	combo->addItem(QStringLiteral("Overwrite when source file newer or longer"),
	               QVariant(QStringLiteral("-N")));                                    // 0xc9d968
	if (withAppend)                                                                     // param_2 != 0
		combo->addItem(QStringLiteral("Append"), QVariant(QStringLiteral("-+")));      // 0xc9da1d
	combo->addItem(QStringLiteral("Rename"), QVariant(QStringLiteral("-E")));          // 0xc9da27
	combo->addItem(QStringLiteral("Resume"), QVariant(QStringLiteral("-r")));          // 0xc8ab2f
	combo->addItem(QStringLiteral("Skip"), QVariant(QString()));                       // 0xc9da2e(data "")

	label->setBuddy(combo);
	// 语料末两句实读(asm 已核):
	//   addWidget(grid, label, param_3, 0, 0)
	//   addWidget(grid, combo, param_3, 1, 0)
	// 即 **param_3 是行号,本函数自己 addWidget**(批 386 纠:此前记成
	// "行加入由调用方完成、第三形参是 outLabel",与语料不符)。
	// 宿主 +0x08 槽(param_1[1])是 **QGridLayout**,不是字符串。
	auto *grid = static_cast<QGridLayout *>(host[1]);
	if (grid != nullptr) {
		grid->addWidget(label, row, 0, Qt::Alignment());
		grid->addWidget(combo, row, 1, Qt::Alignment());
	}
}
