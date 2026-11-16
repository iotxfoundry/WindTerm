// 出处:0x006c1276(90B,槽 QTabBar::currentChanged)真身。

#include "Widgets/Dialogs/OneKeyDialogPages.h"

class QStackedWidget;

// 0x006c1276(90B)真身(OneKeyDialog 的 currentChanged 槽; Functor 闭包
//   结构体 0x18:instance + FUN_006c1276):
//   FUN_006c0994(dlg, -1) — 把当前行写回选中条目(593B,仍在池,未转写);
//   QStackedWidget::setCurrentIndex(宿主 +0x38 栈, tab 序号)。
//
// ⚠ 转写面注记:FUN_006c0994(593B)是"表单 ⇄ 条目"的**保存腿**
//   (kind==1:双 QLineEdit + expectDialog_collectRows 两次 → s_session_user_6516ea
//    / FUN_006513ee / s_PasswordEnabled_65157a / FUN_00651a4a / FUN_00651876;
//    kind==2:s_text_matchWholeWord_56540a ×2 + QString::operator= ×2);
//   它同时是 0x006c0c3e(s_session_oneKey,1512B 确认腿)与 0x006c45c4
//   (429B 删除腿)的公共前置 —— 三者共享同一条目写回序列。
inline void oneKeyTabChanged(void *dlg, int index)
{
	// FUN_006c0994(dlg, -1) — cited(表单写回腿,池内未转写)
	(void)dlg;
	(void)index; // QStackedWidget::setCurrentIndex(+0x38 栈,index) — cited
}
