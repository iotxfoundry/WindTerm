// 出处:0x006ba6e8(1045B,传输选项页行构建真身)。

#include "Widgets/Dialogs/TransferOptionsPage.h"

#include <QCheckBox>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>

#include "Widgets/Dialogs/TransferAskFace.h"

// 0x006ba6e8(1045B)真身。逐句与四条 tr 源串见头注。
void TransferOptionsPage::buildOptionRows()
{
	auto *grid = qobject_cast<QGridLayout *>(layout());
	if (grid == nullptr)
		return;

	const int rows = grid->rowCount();
	int row = rows + 1;

	if (m_kind != 1) {
		QWidget *widget = nullptr;
		if (m_mode == 0) {
			m_trimPadding =
			    new QCheckBox(QStringLiteral("Automatically trim the padding")); // 0xc9d998
			m_trimPadding->setChecked(true); // asm:esi=1(默认勾选)
			widget = m_trimPadding;
		} else {
			QWidget *host[2] = { this, grid };
			if (m_mode == 1) {
				TransferAskFace::addOverwriteCombo(host, false, row);
				row = rows + 2; // 只有 mode==1 才下移(语料 iVar8 = rows+2)
			}
			m_askAsDefault = new QCheckBox(
			    QStringLiteral("Use this as the default and do not ask again")); // 0xc9d9b8
			widget = m_askAsDefault; // 无 setChecked ⇒ 默认不勾
		}
		grid->addWidget(widget, row, 0, 1, 2, Qt::Alignment());

		m_openDirectory =
		    new QCheckBox(QStringLiteral("Open directory after download")); // 0xc9d9e8
		m_openDirectory->setChecked(true);                                 // asm:esi=1
		grid->addWidget(m_openDirectory, row + 1, 0, 1, 2, Qt::Alignment());
		return;
	}

	// kind == 1
	if (m_mode == 0) {
		auto *label = new QLabel(QStringLiteral("Packet padding char:")); // 0xc9da33
		m_paddingChar = new QLineEdit(this);
		label->setBuddy(m_paddingChar);
		m_paddingChar->setText(QStringLiteral("1A"));        // 默认填充字节 0x1A
		m_paddingChar->setInputMask(QStringLiteral(">HH;_")); // 两位大写十六进制
		grid->addWidget(label, row, 0, Qt::Alignment());
		grid->addWidget(m_paddingChar, row, 1, Qt::Alignment());
		return;
	}
	if (m_mode == 2) {
		QWidget *host[2] = { this, grid };
		TransferAskFace::addOverwriteCombo(host, true, row); // withAppend = 1
	}
}
