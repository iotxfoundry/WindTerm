#pragma once

#include <QWidget>
#include <QByteArray>
#include <QVariant>
#include <QStringList>
#include "Widgets/Views/TextView.h"
#include "Widgets/Views/KitView.h"

// GrepView — 搜索结果视图(语料基链 GrepView → TextView → MuxPane → QWidget;
// 壳层以 QWidget + TextView + KitView 三基承载,KitView 即 +0x100 子对象)。
//
// 出处:QMetaObject 0x011aa408 区(class="GrepView",methods=17,signals=1,
// superdata 0x1197a60 = TextView → MuxPane);qt_metacall 分发体 0x0091a058
// (643B,17 case 全部委托 +0x100 KitView 子对象 —— 逐 case 真身转写为下列槽);
// metacast 0x0091a314 / metacall 外壳 0x0091a380 / emit ready 0x0091a048;
// ctor 0x00891e22(258B)真身;dtor 0x00891f46(303B)真身 / deleting
// 0x00892094(23B);caretVirtualSpace 0x008914ac / scrollbackLimit 0x008915f0 /
// scrollbackLines 0x00891682(各 129B,sendEditor 0x75df/0x75f2/0x75f3)真身;
// 结果预置 0x00891544(164B)真身(方法名待对号)。
// 消费点:s_grep_trailingContextLines 0x005eac66(FUN_00891544 预置 +
// connect FileGrep::found → FUN_0089146c)。
class GrepView : public QWidget, public TextView, public KitView {
	Q_OBJECT

public:
	explicit GrepView(QWidget *parent = nullptr); // 0x00891e22
	~GrepView() override;                         // 0x00891f46

	void prepareForResults(); // 0x00891544(名待对号;handler 起 grep 前调)

signals:
	void ready(); // #0 0x0091a048

public slots:
	bool activate();                 // #1 → KitView::activate
	void close(bool flag);           // #2 → KitView::close(flag)
	void close();                    // #3 → KitView::close(0)
	void closeMessageBar(void *bar); // #4(引用档)
	QString groupName();             // #5 → KitView::groupName
	bool isLoaded();                 // #6 → KitView::isLoaded
	QString path();                  // #7(KitView_vt15 → map["Url"])
	void setTabIcon(const QIcon &icon);  // #8(类型由 QTabBar 腿 005ab196 对号)
	void setTabText(const QString &text); // #9(同上)
	QStringList showMessageBar(void *msg); // #10(引用档;语料返回 QList<QString> 形态)
	QIcon tabIcon();                 // #11
	QString tabText();               // #12
	QString url();                   // #13
	int caretVirtualSpace();         // #14 sendEditor 0x75df
	int scrollbackLimit();           // #15 sendEditor 0x75f2
	int scrollbackLines();           // #16 sendEditor 0x75f3

private:
	QByteArray m_arr50;         // +0x50(dtor 释放,1 字节元素)
	QVariant m_var68;           // +0x68
	QVariant m_var78;           // +0x78
	QVariant m_var88;           // +0x88
	void *m_shared98 = nullptr; // +0x98(引用计数对象,dtor 减引用)
	void *m_p130 = nullptr;     // +0x130(ctor/prepareForResults 置 0)
};
