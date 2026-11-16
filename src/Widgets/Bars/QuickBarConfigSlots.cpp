// 出处:0x006cf858 / 0x006cf926 / 0x006cf9f5(各 190B)真身。

#include "Widgets/QuickBarConfigSlots.h"

#include <QByteArray>
#include <QCoreApplication>
#include <QVariant>

namespace {
void globalSettingSet(const char *key, bool v) // global_setting_set — cited
{
	Q_UNUSED(key);
	Q_UNUSED(v);
}
} // namespace

// 三函数逐字同构(仅键名不同),各 190B 真身。
void quickbarSetMultipleGroups(bool checked)
{
	globalSettingSet("quickbar.showMultipleGroups", checked);  // n=27 @006cf8ae
}
void quickbarSetGroupTitle(bool checked)
{
	globalSettingSet("quickbar.showGroupTitle", checked);      // n=23 @006cf97c
}
void quickbarSetCommandsInOrder(bool checked)
{
	globalSettingSet("quickbar.showCommandsInOrder", checked); // n=28 @006cf926
}
