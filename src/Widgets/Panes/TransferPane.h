#ifndef TRANSFERPANE_H
#define TRANSFERPANE_H

#pragma once

// Reconstructed from WindTerm 2.7.0 (libWindTerm) disassembly.
// TransferPane: metacall 0x909c8a, 6 slots, small bodies at 0x734.
// All six walk the transfer list container (FUN_00734398) with CoW
// detach (FUN_00525800) and act via the global object 0x11c1680.

#include <QVariant>

class TransferPane
{
public:
	void *transferList();          // FUN_00734398 container accessor

	void actOnSelection()          // FUN_0073452e
	{
		// non-empty selection -> global action; empty -> default branch
	}

	bool anyCheck()                // FUN_007345a4
	{
		// CoW detach then boolean scan of the transfer entries
		return false;
	}

	void actWhenEmpty()            // FUN_00734656
	{
		// empty-list branch of actOnSelection
	}

	void walkOpA() {}              // FUN_007346c4 (shared shape)
	void walkOpB() {}              // FUN_00734764 (isomorphic)
	void walkOpC() {}              // FUN_00734804 (isomorphic)
};

#endif // TRANSFERPANE_H

// ───────── 元接口补录(2026-11-16,出处:QMetaObject 0x011a5420)─────────
// rev=8,class="TransferPane",**methods=6 / signals=0**,
// superdata=0x011ab900 **KitPane** ⇒ 本类直接派生 KitPane。
//
// 六条槽(串表真名,按索引):
//   #0 canOpenTargetDirectory()   目标目录可否打开
//   #1 isPaused()                 是否暂停
//   #2 openTargetDirectory()      打开目标目录
//   #3 pause()                    暂停
//   #4 remove()                   移除
//   #5 resume()                   继续
// ⇒ 本面板就是**传输任务列表**:暂停/继续/移除/打开目标目录,
//   与 TransferTask 的两条信号(taskFinished / taskProgress)正好配对 ——
//   TransferTask 报进度,本面板消费并给操作。
//
// dtor 0x00909d42(29B)真身:零自有字段(vptr 落回 KitPane 的
//   DAT_011ab8b0 后 QWidget 析构);deleting 0x00909d80(47B):
//   operator_delete(_, **0x60**)。
// 分发 0x00909c8a(90B);metaObject 0x00909c30 / metacast 0x00909c48。
