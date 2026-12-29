#pragma once

#include <QObject>
#include <QMap>
#include <QByteArray>

class QRegularExpression;

// Tmux — tmux 集成(0x250B,会话复用器状态机)。
//
// 出处:QMetaObject 0x11aa220(class="Tmux",methods=12,signals=12,props=0);
// qt_metacast 0x00919ad8(66B)/ metacall 0x00919b1a(109B);
// 分发体 0x00919420(1695B,12 case 全部为信号发射,发射器
// FUN_00919198/1c0/1f6/22c/262/29e/2da/316 等真身);
// ctor FUN_0087842e(2971B)—— 前段实读真身,余段(0x00878600 之后)
// 锚注引用档;dtor 0x007fd670(6261B)/ deleting 0x007feeee(23B,
// operator_delete(_,0x250) → sizeof=0x250)结构登记(~95% 内联消偿,
// 铁律 6;列表项消偿 helper FUN_007fb0e6 9607B / Tmux_map_nodes_destroy
// 0x007fb088/0x007fb02a / QRegularExpression 件销毁 0x007f6be6 引用档)。
//
// 12 信号(串表实读):errorOccurred / outputCached / paneCwdChanged /
// paneInited / screenCaptured / screenResized / screenZoomed /
// sessionsChanged / termAdded / termsRemoved / windowsChanged / windowsRemoved。
class Tmux : public QObject {
	Q_OBJECT

public:
	explicit Tmux(void *param2, QObject *parent); // 0x0087842e(前段真身,余段引用档)
	~Tmux() override;                             // 0x007fd670(结构登记)

signals:
	void errorOccurred(int a);                    // #0(发射器 FUN_0091929e/2da,2 参,类型待对号)
	void outputCached(int a, void *b);            // #1(FUN_00919262)
	void paneCwdChanged(int a, void *b);          // #2(FUN_009192da)
	void paneInited(int a);                       // #3(FUN_009191c0)
	void screenCaptured(int a, bool b, int c, void *d, void *e); // #4(FUN_00919316)
	void screenResized(int a);                    // #5(FUN_009191f6)
	void screenZoomed(int a);                     // #6(FUN_0091922c)
	void sessionsChanged(void *a);                // #7(FUN_00919198)
	void termAdded(void *a);                      // #8
	void termsRemoved(void *a);                   // #9
	void windowsChanged(void *a);                 // #10
	void windowsRemoved(void *a);                 // #11

private:
	void *m_p10 = nullptr;       // +0x10(ctor 第 2 参)
	void *m_p18 = nullptr;       // +0x18
	void *m_p20 = nullptr;       // +0x20
	quint8 m_b28 = 1;            // +0x28(ctor 置 1)
	qint32 m_i2c = -1;           // +0x2c
	quint32 m_u34 = 0xffffffff;  // +0x34
	QString m_str40;             // +0x40
	void *m_p48 = nullptr;       // +0x48
	void *m_p50 = nullptr;       // +0x50(FUN_0087dd5c 容器初始化)
	QMap<QString, QVariant> m_map58; // +0x58..+0xa0 区(ctor 清零区;布局待对号)
	void *m_hashA0 = nullptr;    // +0xa0(FUN_0087dd5c 容器初始化)
	void *m_p108 = nullptr;      // +0x108
	void *m_p110 = nullptr;      // +0x110
	void *m_p118 = nullptr;      // +0x118
	void *m_p120 = nullptr;      // +0x120
	void *m_p128 = nullptr;      // +0x128
	void *m_p130 = nullptr;      // +0x130
	void *m_p138 = nullptr;      // +0x138
	void *m_p140 = nullptr;      // +0x140
	quint64 m_u100 = 8;          // +0x100(ctor 置 8)
	void *m_bufF8 = nullptr;     // +0xf8(operator_new(0x40) + operator_new(0x200) 屏幕缓冲,ctor 区段实读)
};
