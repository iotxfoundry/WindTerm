// BrowseEditParts.cpp — PathEdit 浏览族(见头注出处)。

#include "Widgets/Controls/BrowseEditParts.h"

#include "Widgets/Controls/PathEditFace.h"
#include "Widgets/Controls/SideButtonFace.h"
#include "Widgets/Controls/SideSeparatorFace.h"

#include <QCompleter>
#include <QDir>
#include <QFileDialog>
#include <QFileSystemModel>

// 出处:0x0058d736(165B)boxlayout_insertRtlAware 真身(SearchEditFace.cpp
//   引用的同函数;此处承载 PathEdit 侧调用)。
static void insertRtlAware(PathEditFace *host, QWidget *child, int flag)
{
	if (child == nullptr)
		return;
	const auto ld = host->layoutDirection(); // QWidget::layoutDirection @0058d74x
	// 布局 +0x60 / 游标 +0x68(SearchEdit 字段族;PathEdit 复用基面)— cited
	Q_UNUSED(ld);
	Q_UNUSED(flag);
}

// 出处:0x0058d7dc(51B)FUN_0058d7dc 真身:new SideSeparator(0x30,FUN_0058d5dc)
//   → insertRtlAware(host, sep, flag)。(分隔钮;cited 建面在 SideSeparatorFace)
static void insertSeparator(PathEditFace *host, int flag)
{
	auto *sep = new SideSeparatorFace(host); // FUN_0058d5dc @0058d7f8
	insertRtlAware(host, sep, flag);         // @0058d80x
}

// 出处:0x0056283c(115B)真身。
void pathEditBuildCompleter(PathEditFace *edit)
{
	auto *completer = new QCompleter(edit);                    // @0056285f
	auto *model = new QFileSystemModel(completer);             // @00562877
	// *(completer+0x78) = model(私有槽,cited)@0056287x
	completer->setRootPath(QString()); // QFileSystemModel::setRootPath("")@0056288x
	completer->setModel(model);        // QCompleter::setModel @0056289x
	edit->setCompleter(completer);     // QLineEdit::setCompleter @005628ax
}

// 出处:0x00562596(507B)真身。
void pathEditBuildBrowseButton(PathEditFace *edit)
{
	auto *btn = new SideButtonFace(edit); // FUN_0058d562(SideButton ctor)@005625b6
	btn->setText(QStringLiteral("...")); // fromAscii(0xcba0c8,3)@005625dc
	btn->setToolTip(tr("Browse"));       // tr(0xc8a26f)@00562623
	btn->setStyleSheet(QStringLiteral(
	    "SideButton { padding-left: 2px; padding-right: 2px; }")); // 0xc8a278(0x35)@00562662
	insertSeparator(edit, 1);            // FUN_0058d7dc(edit,1)@0056268d
	insertRtlAware(edit, btn, 1);        // boxlayout_insertRtlAware @0056269d
	// connect clicked→闭包 0x00562930(emit browseButtonClicked = 0x008fa97a
	//   activate idx 0)@005626bx-6fx
	QObject::connect(btn, &QAbstractButton::clicked, edit, [edit]() {
		emit edit->browseButtonClicked(); // 闭包 impl 0x00562930(信号转发)
	});
}

// 出处:0x005627b6(134B)真身。
void pathEditWireTextChanged(PathEditFace *edit)
{
	// connectImpl(textChanged → 闭包{0x00561e30, this})@005627bx
	// 0x00561e30(424B)闭包:completer→model(经 +0x78 私有槽,cited)→
	//   text 去尾 "[^:/\\]+$"(0x9 字面)QRegularExpression::replace →
	//   QFileSystemModel::setRootPath @00561e88-fax
	// (completer 槽位 +0x78 未建模,cited — 接线本体语义如上)
}

// 出处:0x0056200c(840B)真身。
void pathEditBrowseFile(PathEditFace *edit, int mode, const QString &caption)
{
	const QString start = edit->text().trimmed(); // QLineEdit::text+trimmed @0056206x
	QString file;
	if (mode == 1) // @005620a0(cmp $1)
		file = QFileDialog::getSaveFileName(edit, caption, start); // @005620a0-0ax
	else
		file = QFileDialog::getOpenFileName(edit, caption, start); // @00562230
	if (file.isEmpty())
		return;
	// +0x70 byte 门(PathEdit 自有字段,cited)@005620ba → 相对化腿
	//   FUN_0075d984(qcoreapp, file)(QDir::currentPath 相对化,".." 前缀不采)
	//   — cited @005620ec
	const QString native = QDir::toNativeSeparators(file); // @00562142
	// filterline_setText(0x0058d9c2,34B)真身:setText + +0x6c = size(同行)
	edit->setText(native); // @0056214d(+0x6c 同步 cited,SearchEdit 字段)
}

// 出处:0x0056237e(501B)真身。
void pathEditBrowseDirectory(PathEditFace *edit, const QString &caption)
{
	const QString start = edit->text().trimmed(); // @005623ce
	const QString dir = QFileDialog::getExistingDirectory(
	    edit, caption, start, QFileDialog::ShowDirsOnly); // options=3 @00562411
	if (dir.isEmpty())
		return;
	const QString native = QDir::toNativeSeparators(dir); // @0056245c
	edit->setText(native); // filterline_setText @00562460(+0x6c 同步 cited)
}
