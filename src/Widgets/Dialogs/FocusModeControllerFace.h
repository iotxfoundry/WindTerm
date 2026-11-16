#pragma once

#include <QWidget>

// FocusModeControllerFace — 专注模式控制器(QWidget 派生,size 未知,一段 QString)。
//
// 出处:RTTI "FocusModeController";QMetaObject 0x011a2ea0
// (**methods=0 / signals=0 / props=0**);
// dtor 0x00905690(86B)/deleting 0x0090557c(92B);
// metacast 0x0090544c / metacall 0x0090548e(5B,纯转发)。
//
// 字段(dtor 实读):**+0x30 QString**(dtor 里只碰这一处)。
//
// ⚠ `FocusModeDialog`(已落)与本类是**两个不同的东西**:
//   前者是 **QDialog**(零字段),后者是 **QWidget 控制器**(带一个 QString)。
//   同前缀不同基类,别合并。
class FocusModeControllerFace : public QWidget {
	Q_OBJECT
public:
	explicit FocusModeControllerFace(QWidget *parent = nullptr);
	~FocusModeControllerFace() override; // 0x00905690
private:
	QString m_f30; // +0x30
};
