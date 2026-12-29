#pragma once

#include <QString>
#include <QIcon>
#include <QVariant>

// KitView — 面板视图接口件(0x30;GrepView 的 +0x100 子对象,多态基)。
//
// 出处:vtable 区 KitView(vtable_scan 0x011925f8 等 4 处实名);
// ctor 0x008c51e8(56B)真身;dtor 0x008c5220(187B)真身 / deleting
// 0x008c52dc(23B,operator_delete(_,0x30) → sizeof=0x30);
// activate 0x008c5d72(30B)/ close 0x008c5c16(299B)/ groupName 0x008c53f8(64B)/
// isLoaded 0x008c56f2(57B)/ url 0x008c5578(59B)+KitView_vt15(14B)/
// state 0x008c5534(59B)/ canClose(vt 槽)0x008c54e6(59B)/
// setTabIcon 0x008c5e24(49B)/ setTabText 0x008c5e56(49B)/
// tabIcon 0x008c5e88(67B)/ tabText 0x008c5ecc(74B)/ attachConfig 0x008c5afa(270B)
// —— 以上真身(下行组/引擎腿引用档);
// 组上溯 0x008c52fa(108B,目标 0x011ab130 = MuxPaneGroup)/
// 引擎上溯 0x008c5438(108B,目标 0x011ab390 = KitWindow —— 批519 定名
// RTTI "9KitWindow" od 实读;TextView.h 记为 find-engine 属主)真身;
// 配置取值 FUN_008c54a4(58B)真身(键串实读:"Loaded"/"Url"@0x00cb6fcc/"State");
// 状态写 FUN_008c5734(12B,variantmap_set(*(this+0x20),…))真身。
//
// 下行已落(批517 组腿真身化,MuxPaneGroup):0x008b9b98/0x008b9bc6/0x008b9c18/
// 0x008b9c5c/0x008bdd52 已接线;closePane 0x008bbe50 真身化(批519;
// S2 recent 写腿 cited);引擎腿 0x008a067e/0x0091b2a4/0x0091b376/
// 0x0091b2ce 落 Editor/Engine/FindEngineLegs.{h,cpp}(批519;发射体 cited
// —— KitWindowFace 无 Q_OBJECT,签名/信号索引 6/7/11 已钉死)。
class KitView {
public:
	KitView();
	~KitView();

	bool activate();           // 0x008c5d72
	bool close(bool flag);     // 0x008c5c16
	QString groupName() const; // 0x008c53f8
	bool isLoaded() const;     // 0x008c56f2
	QString url() const;       // KitView_vt15 → 0x008c5578
	QString state() const;     // 0x008c5534
	bool canClose() const;     // vt 槽 0x008c54e6(Url 旗标判定取反;名待对号)
	bool urlFlag() const;      // 0x008c54e6 本体
	void setTabIcon(const QIcon &icon);   // 0x008c5e24(形参类型:QTabBar 腿 005ab196 强制 QIcon)
	void setTabText(const QString &text); // 0x008c5e56(同上,005ab09e 强制 QString)
	QIcon tabIcon() const;     // 0x008c5e88
	QString tabText() const;   // 0x008c5ecc
	void attachConfig(void *config); // 0x008c5afa
	void configSet(const char *key, const QVariant &value); // FUN_008c5734

	QVariant configValue(const char *key) const; // FUN_008c54a4

	quint8 m_b8 = 1;                // +0x08(ctor 写字 0x101 → +0x08/+0x09 各 1)
	quint8 m_b9 = 1;                // +0x09
	QString m_str10;                // +0x10
	void *m_p18 = nullptr;          // +0x18
	void *m_config = nullptr;       // +0x20(GrepViewConfig,FUN_008c5734/0x008c54a4 消费)
	void *m_configHolder = nullptr; // +0x28(引用计数控制块,dtor 释放)
};
