#ifndef SHELLBRIDGE_H
#define SHELLBRIDGE_H

#pragma once

#include "SuperBridge.h"

#include <QSharedPointer>
#include <QString>

// Reconstructed from WindTerm 2.7.0 (libWindTerm) QMetaObject metadata.
// No new meta methods beyond SuperBridge.
class ShellBridge : public SuperBridge
{
	Q_OBJECT

public:
	ShellBridge(QObject *parent = nullptr);
	virtual ~ShellBridge(void) = default;

private:
	void ensureExecutor();                     // vt12 0x00871d6e(359B)
	static QString displayNameOf(const QString &path); // vt13 0x00871ede(220B)
	QObject *identityOrNull();                 // vt14 0x00871fd2(31B)
	int stateCode() const;                     // vt15 0x00871ff2(16B)

	void *m_holder30 = nullptr;                // +0x30(vt15 取值源)
	QSharedPointer<void> m_executor;            // +0x48/+0x50

	Q_DISABLE_COPY(ShellBridge)
};

#endif // SHELLBRIDGE_H

// ───────── 补录(2026-11-16,出处:QMetaObject 0x011a9b40)─────────
// rev=8,class="ShellBridge",**methods=0 / signals=0**,
//   superdata=**0x011a8140 SuperBridge** ⇒ 0 条自有信号槽,metacall 5B 纯转发。
//
// 四条虚面全部实读(本批把其中两条写成真身):
//   vt12 0x00871d6e(359B)**ensureExecutor()**:惰性建执行器 + 接线
//   vt13 0x00871ede(220B)**displayNameOf(path)**:取文件/目录显示名
//   vt14 0x00871fd2(**31B**):`return this;`
//   vt15 0x00871ff2(**16B**):`+0x30 非空则返回 *(int*)(+0x30 + 0x28),否则 0`
//
// 字段(dtor 5961B + vt12 双向实读):
//   +0x30 void*  —— vt15 的取值源(其 +0x28 是个 int)
//   +0x48/+0x50  —— QSharedPointer 一对(数据指针 + 对象),惰性建 0x28 件
//   dtor 0x00872108(**5961B**)是本类最大的一块,留独立批次。
