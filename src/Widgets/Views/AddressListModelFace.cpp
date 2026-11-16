// AddressListModelFace.cpp — 地址栏历史模型。

#include "Widgets/Views/AddressListModelFace.h"

// 出处:RTTI "AddressListModel";ctor 内联在调用点。
AddressListModelFace::AddressListModelFace(QObject *parent)
    : QAbstractListModel(parent)
{
}

// dtor 0x0052485c(165B)真身:+0x28 / +0x20 两个 QString 减引用 →
// QAbstractListModel 析构;deleting 0x00524902(178B):
// + operator_delete(_, **0x30**)。
AddressListModelFace::~AddressListModelFace() = default;

// vt15 0x0062cf3c(85B)rowCount 真身 —— **与 CompleteModel 同一公式**:
//   门:index 有效 → 0;+0x10 为空 → 0;
//   n1 = ([+0x30]-[+0x38])>>3;n2 = ([+0x48]-[+0x28])>>3;
//   n3 = ([+0x20]-[+0x10])>>3;return n1 + (n2-1)*0x40 + n3。
// (偏移与 CompleteModel 不同,公式相同 —— 见头注。)
int AddressListModelFace::rowCount(const QModelIndex &parent) const
{
	if (parent.isValid())
		return 0;
	auto *c = static_cast<const char *>(m_holder10);
	if (c == nullptr)
		return 0;
	const qint64 n1 = (*reinterpret_cast<const qint64 *>(c + 0x30)
	                   - *reinterpret_cast<const qint64 *>(c + 0x38)) >> 3;
	const qint64 n2 = (*reinterpret_cast<const qint64 *>(c + 0x48)
	                   - *reinterpret_cast<const qint64 *>(c + 0x28)) >> 3;
	const qint64 n3 = (*reinterpret_cast<const qint64 *>(c + 0x20)
	                   - *reinterpret_cast<const qint64 *>(c + 0x10)) >> 3;
	return int(n1 + (n2 - 1) * 0x40 + n3);
}
