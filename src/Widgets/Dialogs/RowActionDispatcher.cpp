// 出处:0x006c4b51(1038B,handleOneKeyRowAction 真身)。

#include "Widgets/Dialogs/RowActionDispatcher.h"

// 0x006c4b51(1038B)真身。逐句见头注。
void handleOneKeyRowAction(void *dlg, void *action)
{
	Q_UNUSED(dlg);
	Q_UNUSED(action);
	// data().toString() → uuid @006c4b9d;
	// selectedRows()@006c4be4;FUN_006beff0(uuid→idx)— cited @006c4c07;
	// idx==-1 → FUN_00652c5a(单例查)— cited @006c4dfa;
	// 逐行:idx.data() → s_session_protocol_810b5e — cited @006c4d2f;
	//   kind==0 → FUN_006c90c0(690B 移行)— cited @006c4d51;
	//   kind==1:协议=="SSH"(0xc9dc44)才过 @006c4e85..ed1;
	//   kind==2:协议!="SSH" 才过(同处,bVar4=false 腿);
	//   不匹配行静默跳过(bug 原样:无提示)。
}
