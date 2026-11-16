// 出处:0x006d615c(2190B,sftp_uidgid_form 真身)。

#include "Widgets/Dialogs/SftpUidGidForm.h"

#include <QCheckBox>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSignalMapper>
#include <QWidget>

namespace {
QString initialOctal(void *host);              // 0x006d5cf4(221B) — cited
void adaptStateChanged(QCheckBox *cb, QSignalMapper *mapper); // 0x0055e130 — cited
} // namespace

// 0x006d615c(2190B)真身。布局与位掩码见头注。
void sftpBuildUidGidForm(void *host)
{
	auto *const base = static_cast<char *>(host);
	auto *const parent = *reinterpret_cast<QWidget **>(base + 0x10);

	// 已建过就直接返回(布局槽 + vtable+0x78 查询)
	auto *const existing = *reinterpret_cast<void **>(base + 0x38);
	if (existing == nullptr)
		return;
	{
		void **const vt = *reinterpret_cast<void ***>(existing);
		using Query = bool (*)(void *);
		if (reinterpret_cast<Query>(vt[0x78 / sizeof(void *)])(existing)) // 槽 +0x78
			return;
	}

	auto *const grid = new QGridLayout();

	// · 行标题(列 0,行 0/1/2)
	const char *const rowTitles[3] = { "User", "Group", "Others" };
	for (int i = 0; i < 3; ++i)
		grid->addWidget(new QLabel(QLatin1String(rowTitles[i]), parent), i, 0, Qt::Alignment());

	// · 12 个复选框
	const QStringList labels = sftpPermissionLabels();
	QSignalMapper *mapper = *reinterpret_cast<QSignalMapper **>(base + 0x88);
	const quint32 mask = *reinterpret_cast<quint32 *>(base + 0x34);
	for (int i = 0; i < 12; ++i) {
		int row;
		int col;
		if (i < 3) {
			row = i;
			col = 4; // &UID / &GID / &Sticky 走最右列
		} else {
			col = (i % 3) + 1;
			row = (i / 3) - 1;
		}

		auto *const cb = new QCheckBox(labels.at(i), parent);
		if ((mask & (1u << (11 - i))) != 0)
			cb->setChecked(true); // asm:mov $0x1,%esi

		if (mapper == nullptr) {
			mapper = new QSignalMapper(parent); // 懒建,父 = 宿主
			*reinterpret_cast<QSignalMapper **>(base + 0x88) = mapper;
		}
		mapper->setMapping(cb); // 语料单参
		adaptStateChanged(cb, mapper); // stateChanged → mapper.map()

		grid->addWidget(cb, row, col, Qt::Alignment());
	}

	// · 八进制输入(行 4:标签列 0,输入框列 1 跨 4 列)
	auto *const edit = new QLineEdit(initialOctal(host), parent);
	*reinterpret_cast<QLineEdit **>(base + 0x68) = edit;
	edit->setInputMask(QStringLiteral("9999;0"));
	edit->setValidator(new QRegularExpressionValidator(
	    QRegularExpression(QStringLiteral("[0-7]{4}")), parent));

	grid->addWidget(new QLabel(QStringLiteral("O&ctal"), parent), 4, 0, Qt::Alignment());
	grid->addWidget(edit, 4, 1, 1, 4, Qt::Alignment());
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QString initialOctal(void *) { return QStringLiteral("0000"); } // 0x006d5cf4 — cited
void adaptStateChanged(QCheckBox *, QSignalMapper *) { }        // 0x0055e130 — cited
} // namespace
