// QuickDialogSlots.cpp — QuickBar 菜单/对话框槽族(见头注出处)。

#include "Widgets/Bars/QuickDialogSlots.h"

#include "Widgets/Bars/BarFaces.h"
#include "Widgets/Bars/QuickBarRefresh.h"
#include "Widgets/Dialogs/QuickDialogFace.h"

#include <QComboBox>

// 出处:0x005708b5(179B)真身。
void quickDialogOnFinished(QWidget *quickbar, void *dialog, int code)
{
	Q_UNUSED(dialog);
	if (code != 1) // *(int*)(args+8) != 1 → 返回 @005708bx
		return;
	auto *bar = static_cast<QuickBarFace *>(quickbar);
	// 门:+0x68 begin==end(空)@00570906(cmp 0xc/0x8 实读;QListData 空表同相)
	if (!bar->items68().isEmpty())
		return;
	// FUN_006d0408(21B)= QComboBox::currentText — combo 槽位 +0x18(实参折叠,
	//   踩坑 18:对象未解,cited;以空串承载,行为面 = 不加项)
	const QString current; // FUN_006d0408 — cited(对象未解)
	auto items = bar->items68();
	items.append(current); // qlist_qvariant_append @0057092f
	bar->setItems(items);
	quickBarRefresh(bar); // s_king__config_56f866 @005709xx(尾,见主腿文件)
}

// 出处:0x00570970(164B)真身(配置面 cited)。
void quickBarRemoveItem(QWidget *quickbar, const QString &uuid)
{
	// lVar2 = FUN_008065a2(DAT_011c2200)@0057097x:json 根缓存 — cited
	// iVar1 = s_quick_uuid_806612(root, uuid)@0057098x:uuid 查下标 — cited
	//   -1 → 返回 @0057099x
	// json_value_remove_take + FUN_00806700(保存 /quickbar.config)— cited
	// s_king__config_56f866(param_1)@005709f2(刷新)→ 见主腿
	quickBarRefresh(static_cast<QuickBarFace *>(quickbar));
	Q_UNUSED(uuid);
}

// 出处:0x0056efde(265B)真身。
void quickBarOpenDialog(QWidget *quickbar, const QString &text)
{
	auto *dlg = new QuickDialogFace(quickbar); // operator_new(0xc0)+FUN_006d3630 @0056f001
	QObject::connect(dlg, &QDialog::finished, quickbar, [quickbar, dlg](int code) {
		quickDialogOnFinished(quickbar, dlg, code); // 闭包 impl 0x005708b5 @0056f01x
	});
	if (text.isEmpty()) {
		auto *bar = static_cast<QuickBarFace *>(quickbar);
		if (!bar->items68().isEmpty()) {
			// FUN_006d0afc(18B)= QComboBox::setCurrentText(combo+0x80,首项)
			//   @0056f0ax — combo 槽位 +0x80(实参折叠,cited,不落)
		}
	} else {
		// s_quick_group_6d0dee(dlg, text)@0056f0bx:按组定位选中(cited,
		//   体在 0022.c:460,468B,依赖 +0x38 json — 未建模)
	}
	// 尾 vt+0x1a0 虚调 @0056f0cx(≈QDialog::open/show,cited 精确槽位)
}

// 出处:0x005708ad / 0x00570ac8 / 0x00570ad0(各 8B)thunk 真身。
void quickBarRefreshThunk(QWidget *quickbar)
{
	quickBarRefresh(static_cast<QuickBarFace *>(quickbar)); // s_king__config_56f866(*param_2)
}

// 出处:0x0056f0ef(128B)真身(闭包 impl):openQuickDialog(宿主, 空串)。
void quickBarOpenDialogEmpty(QWidget *quickbar)
{
	quickBarOpenDialog(quickbar, QString()); // FUN_0056efde(host, shared_null)@0056f119
}
