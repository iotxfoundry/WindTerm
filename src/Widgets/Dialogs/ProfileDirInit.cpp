// 出处:0x006cf24e(525B,profileDirInit 真身)。

#include "Widgets/Dialogs/ProfileDirInit.h"

#include <QString>

namespace {
QString configuredDir() { return QString(); }              // s_profiles_config_5d8732 — cited
void setCheckedDefault(void *dlg) { Q_UNUSED(dlg); }       // +0x50 setChecked — cited
bool isAppDir(const QString &d) { Q_UNUSED(d); return false; }  // QDir == applicationDirPath — cited
bool isHomeDir(const QString &d) { Q_UNUSED(d); return false; } // QDir == homePath — cited
void updateHint(void *dlg) { Q_UNUSED(dlg); }              // 提示串更新(</font> 收尾)— cited
} // namespace

// 0x006cf24e(525B)真身。逐句见头注。
void profileDirInit(void *dlg)
{
	const QString dir = configuredDir();                       // @006cf27f
	setCheckedDefault(dlg);                                    // @006cf28c
	if (dir.isEmpty())                                         // @006cf296 空目录门
		return;
	if (isAppDir(dir))                                         // @006cf2ac..cb
		return;
	if (isHomeDir(dir)) {                                      // @006cf39a..c7
		updateHint(dlg);                                       // @006cf3e3
		return;
	}
	updateHint(dlg);                                           // @006cf470
}
