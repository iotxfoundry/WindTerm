#pragma once

#include <QStringList>

class QGridLayout;

// SftpUidGidForm — SFTP"属主/权限"表单的构建(3×3 权限格 + 三个开关 + 八进制输入)。
//
// 出处:0x006d615c(2190B,自由函数,语料名 `sftp_uidgidForm`)。
//
// 宿主字段(逐条实读):
//   +0x10 → QWidget(所有控件以它为父)
//   +0x34 → **u32 位掩码,低 12 位 = 12 个复选框的初始勾选态**
//   +0x68 → 八进制 QLineEdit(构建后写入)
//   +0x88 → `QSignalMapper`(**懒建**,见下)
//   +0x38 → 布局槽;若非空且 `vtable+0x78()` 返回真则**直接返回(已建过)**
//
// 布局(行列实读,`addWidget(w, row, col, …)`):
//   · 列 0、行 0/1/2 = 三个**行标题**:tr("User") / tr("Group") / tr("Others")
//   · 行 0/1/2、列 **1/2/3** = 九个权限复选框(`&R` `&W` `&X` × 三类,
//     按列表序 3..11 → `col = i%3+1`、`row = i/3−1`)
//   · 行 0/1/2、列 **4** = 三个开关:`&UID` / `&GID` / **`&Sticky`**
//     (列表序 0..2 → `row = i`、`col = 4`)
//   · 行 4、列 0 = tr("O&ctal") 标签;行 4、列 1 **跨 4 列** = 八进制输入框
//
// ⇒ 五条可复用事实:
//   1. **12 个复选框的初值来自 u32 位掩码 `host+0x34`**,
//      判据是 `mask & (1 << (11 − i))` ⇒ **bit11 = &UID、bit10 = &GID、
//      bit9 = &Sticky、bit8..0 = R/W/X × User/Group/Others**(按列表序)。
//   2. **`&UID`/`&GID` 本身也是复选框**(不是输入框)——它们只是"是否覆盖属主"
//      的开关;真正的数值输入是行 4 那个八进制框。
//   3. **`QSignalMapper` 是懒建的**(`host+0x88` 为空才 new,父 = 宿主),
//      每个复选框的 `stateChanged` 经一个适配器(0x0055e130)接到 `map()`,
//      并 `setMapping(cb)` ⇒ 12 个框共用**一个**槽,靠 mapper 区分来源。
//   4. 八进制框的输入掩码是 **`"9999;0"`**(4 位必填),校验器是
//      **`QRegularExpressionValidator("[0-7]{4}")`** ⇒ 只收 0-7、恰好 4 位。
//      初始文本由 `FUN_006d5cf4(host)`(221B)算出。
//   5. 三个标题是**行标题**(每行一类权限),不是列标题 ——
//      "User/Group/Others" 在列 0 竖排。按列标题去理解这套 UI 会整体错位。
//
// ⚠ 两处 cited:`FUN_006d5cf4`(初始八进制文本)、`FUN_0055e130`(信号适配器)。

// 12 个复选框标签,顺序即位掩码顺序(实读)
inline QStringList sftpPermissionLabels()
{
	return QStringList { QStringLiteral("&UID"), QStringLiteral("&GID"),
		                 QStringLiteral("&Sticky"), QStringLiteral("&R"),
		                 QStringLiteral("&W"), QStringLiteral("&X"),
		                 QStringLiteral("&R"), QStringLiteral("&W"),
		                 QStringLiteral("&X"), QStringLiteral("&R"),
		                 QStringLiteral("&W"), QStringLiteral("&X") };
}

void sftpBuildUidGidForm(void *host);
