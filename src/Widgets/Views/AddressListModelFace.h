#pragma once

#include <QAbstractListModel>

// AddressListModelFace — 地址栏历史模型(QAbstractListModel 派生)。
//
// 出处:RTTI "AddressListModel";QMetaObject = vt0 0x008ff13a(24B);
// sizeof = **0x30**(deleting 0x00524902 的 operator_delete(_,0x30));
// dtor 0x0052485c(165B)/deleting 0x00524902(178B);
// rowCount = vt15 0x0062cf3c(85B)。
//
// **本类的 rowCount 与 CompleteModel 的 rowCount 公式完全相同**:
//   门:index 有效 → 0(只有根层有行);
//   +0x10 为空 → 0;
//   否则: n1 = ([+0x30]-[+0x38])>>3
//         n2 = ([+0x48]-[+0x28])>>3
//         n3 = ([+0x20]-[+0x10])>>3
//         return n1 + (n2-1)*0x40 + n3
// ⇒ **同一个"三段容器展平"模板**,两个类各实例化一次。
//   两处独立取证一致,可以当规律用:见到 `(n2-1)*0x40` 就是这个容器布局。
//   (注意本类三组的偏移是 +0x30/+0x38、+0x48/+0x28、+0x20/+0x10,
//    与 CompleteModel 的 +0x50/+0x58、+0x68/+0x48、+0x40/+0x30 **不同** ——
//    公式同、偏移不同,再次印证"结构同源 ≠ 偏移相同"。)
//
// 字段(dtor 实读):+0x20 / +0x28 两个 QString。0x28+8=0x30 = sizeof,自洽。
class AddressListModelFace : public QAbstractListModel {
	Q_OBJECT
public:
	explicit AddressListModelFace(QObject *parent = nullptr);
	~AddressListModelFace() override; // 0x0052485c

	int rowCount(const QModelIndex &parent = QModelIndex()) const override; // vt15

private:
	void *m_holder10 = nullptr; // +0x10 三段容器
	QString m_f20;              // +0x20
	QString m_f28;              // +0x28
};
