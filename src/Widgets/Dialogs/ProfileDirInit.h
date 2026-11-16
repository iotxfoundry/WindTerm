#pragma once

// ProfileDirInit — ProfileDirDialogFace 的初始态腿(0x006cf24e,525B)。
//
// 出处:0x006cf24e(525B,0021.c:61121)真身:
//   s_profiles_config_5d8732(单例)(当前配置目录)— cited;
//   +0x50 复选 setChecked(默认旗);
//   目录 == applicationDirPath() → 选中"应用目录"腿;
//   目录 == homePath() → 选中"家目录"腿;
//   其余 → 提示串更新(0x006cf470..53e,拼 "</font>" 0xc9d328 收尾)。
void profileDirInit(void *dlg); // 0x006cf24e(525B)
