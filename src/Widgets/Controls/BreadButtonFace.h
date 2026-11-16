#pragma once

#include <QList>
#include <QToolButton>

// BreadButtonFace — 面包屑按钮(QToolButton 派生,size 0x50)。
//
// 出处:RTTI "BreadButton";QMetaObject 0x0119ac60
// (**methods=0 / signals=0 / props=0**);
// sizeof = **0x50**(deleting 0x008f88e8 的 operator_delete(_,0x50));
// dtor 0x008f87b4(95B)/deleting 0x008f88e8(101B);
// metacast 0x008f85e4 / metacall 0x008f8626(5B,纯转发)。
//
// 字段(dtor 实读):
//   +0x30 QString
//   +0x40 **QList<?>** —— dtor 走 `qlist_unref_dispose(+0x40)`,
//        说明元素本身带引用计数(与 Tools / Grep 的元素型列表同族)。
//   0x40 + 8 = 0x48,但 sizeof 0x50 —— 余量来自 QToolButton 链,不是新字段。
class BreadButtonFace : public QToolButton {
	Q_OBJECT
public:
	explicit BreadButtonFace(QWidget *parent = nullptr);
	~BreadButtonFace() override; // 0x008f87b4

private:
	QString m_f30;          // +0x30
	QList<void *> m_list40; // +0x40(元素带引用计数)
};
