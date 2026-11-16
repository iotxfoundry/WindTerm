#pragma once

#include <QWidget>

class QCheckBox;
class QLineEdit;

// TransferOptionsPage — 传输(收/发文件)选项页的行构建。
//
// 出处:0x006ba6e8(1045B,语料名 `serialForm_addHexRow`)。
// ⚠ **语料名与实体无关**:`serialForm_addHexRow` 是错标。真正的证据是四条
//   tr 源串(全部 .rodata 实读):
//     0xc9d998 "Automatically trim the padding"
//     0xc9d9b8 "Use this as the default and do not ask again"
//     0xc9d9e8 "Open directory after download"
//     0xc9da33 "Packet padding char:"
//   以及同一 PTR_PTR_011a1360 上下文里紧邻的
//     0xc9d920 "When destination file &exists:"(归 `dialog_add_yn_combo`)。
//   ⇒ 这是**文件传输对话框的选项页**,与 TransferAskFace 同一族。
//   类名**未由元对象确认**(该地址在 vtable 槽与 qword 搜索里都搜不到,
//   与 0x00950b52 同款"无静态入口"),按证据命名。
//
// 逐句(实读):
//   grid = qobject_cast<QGridLayout *>(this->layout()); 无 → 直接返回
//   rows = grid->rowCount(); row = rows + 1;
//   ┌ kind(+0x3c) != 1 ────────────────────────────────────────────
//   │  mode == 0:
//   │     trim = new QCheckBox(tr("Automatically trim the padding"))
//   │     **trim->setChecked(true)**                    ← 默认勾选
//   │     addWidget(trim, row, 0, 1, 2)
//   │     openDir 落在 row + 1(= rows + 2)
//   │  mode >= 1:
//   │     mode == 1 → addOverwriteCombo({this, grid}, withAppend=0, row)
//   │                 **只有这一支把行号下移 1**(row = rows + 2)
//   │     next = new QCheckBox(tr("Use this as the default and do not ask again"))
//   │     addWidget(next, row, 0, 1, 2)      ← mode==1 时在 rows+2,
//   │                                          其余 mode 仍在 rows+1
//   │     openDir 落在 row + 1
//   │  然后**无条件**:
//   │     openDir = new QCheckBox(tr("Open directory after download"))
//   │     **openDir->setChecked(true)**                 ← 默认勾选
//   │     addWidget(openDir, <row + 1>, 0, 1, 2)
//   └ kind == 1 ──────────────────────────────────────────────────
//      mode == 0:
//         label = new QLabel(tr("Packet padding char:"))
//         edit  = new QLineEdit(this)      ← 唯一**带父**创建件的控件
//         label->setBuddy(edit)
//         edit->setText("1A")              ← **默认填充字节 0x1A**(XMODEM 的 SUB/EOF)
//         edit->setInputMask(">HH;_")      ← **两位大写十六进制**输入掩码
//         addWidget(label, row, 0); addWidget(edit, row, 1)
//      mode == 2:
//         addOverwriteCombo({this, grid}, withAppend=1, row)
//      其余 mode:什么都不做(直接 return)
//
// ⇒ 三条结论:
//   1. **填充字节默认 0x1A**、掩码 `>HH;_`(两个十六进制位、强制大写)。
//      这是 XMODEM 系"补位字符"的入口,装配传输对话框时必须照抄。
//   2. 两个复选框**默认勾选**(`setChecked(true)` 两处,asm 已验证 esi=1;
//      Ghidra 把它们印成 `SUB81(ptr,0)` 的鬼样子,别被误导):
//      "Automatically trim the padding" 与 "Open directory after download"。
//      第三个("Use this as the default…")无 setChecked ⇒ **默认不勾**。
//   3. 布局是**从 rowCount 往下顺排**、四参重载 `(w,row,0,1,2)` 与
//      三参重载 `(w,row,col,align)` 混用 —— 前者跨两列(整行),
//      后者与 QLabel 左右配对。
//
// ⚠ kind/mode 的枚举语义未复原:只知 kind 取 1 与"非 1"两路、
//   mode 取 {0,1,2} 三值并各自对应上面不同的行集合。**不发明枚举名**。
class TransferOptionsPage : public QWidget {
public:
	// 0x006ba6e8(1045B):把选项行追加到本页的 QGridLayout。
	void buildOptionRows();

private:
	int m_mode = 0;                    // +0x38
	int m_kind = 0;                    // +0x3c
	QCheckBox *m_askAsDefault = nullptr; // +0x48
	QCheckBox *m_openDirectory = nullptr; // +0x50
	QCheckBox *m_trimPadding = nullptr;   // +0x58
	QLineEdit *m_paddingChar = nullptr;   // +0x60
};
