// 出处:0x006c644c(1062B,filterPaneConnectSignals 真身)。

#include "Widgets/Dialogs/FilterPaneConnect.h"

// 0x006c644c(1062B)真身。逐句见头注。
void filterPaneConnectSignals(void *dlg)
{
	Q_UNUSED(dlg);
	// view +0x50 双 dynamic_cast(0119cf30 / 01195a90)@006c6464..6489 — cited;
	//   命中一路:FUN_008fa97a → FUN_006c5fc9(闭包 0x18)@006c647e;
	//   命中二路:FUN_008f12ba → FUN_006c5e40(PMF 壳 FUN_006c5d50)@006c64ad;
	// +0x50 textChanged → FUN_006c5e40(壳 FUN_006c5d50)@006c65e2;
	// +0x58 textChanged → FUN_006c5e40(同壳)@006c662a;
	// +0x40 accepted → accept(PMF 0x1b9,壳 FUN_006b2420)@006c6672;
	// +0x40 rejected → reject(PMF 0x1c1,同壳)@006c66ba。
}
