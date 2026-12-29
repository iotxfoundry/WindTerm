#pragma once

#include <QObject>
#include <QMap>
#include <QByteArray>
#include <QRegularExpression>

// Tmux — tmux 集成(0x250B,会话复用器状态机)。
//
// 出处:QMetaObject 0x11aa220(class="Tmux",methods=12,signals=12,props=0);
// qt_metacast 0x00919ad8(66B)/ metacall 0x00919b1a(109B);
// 分发体 0x00919420(1695B,12 case 全部为信号发射);ctor FUN_0087842e(2971B)
// 全函数实读真身;dtor 0x007fd670(6261B)/ deleting 0x007feeee(23B,
// operator_delete(_,0x250) → sizeof=0x250)结构登记(~95% 内联消偿,
// 铁律 6;列表项消偿 helper FUN_007fb0e6 9607B / Tmux_map_nodes_destroy
// 0x007fb088/0x007fb02a / QRegularExpression 件销毁 0x007f6be6 引用档)。
//
// 12 信号(名序/参数个数:QMetaObject 元数据;实参形状:分发体 0x00919420;
// 发射器 FUN_00919198/1c0/1f6/22c/262/29e/2da/316/372/39c/3c6/3f6 真身):
// errorOccurred / outputCached / paneCwdChanged / paneInited / screenCaptured /
// screenResized / screenZoomed / sessionsChanged / termAdded / termsRemoved /
// windowsChanged / windowsRemoved。
class Tmux : public QObject {
	Q_OBJECT

public:
	explicit Tmux(void *param2, QObject *parent); // 0x0087842e(全函数真身)
	~Tmux() override;                             // 0x007fd670(结构登记)

signals:
	void errorOccurred(void *a);                  // #0(FUN_00919198,1 参指针)
	void outputCached(int a, void *b);            // #1(FUN_0091929e)
	void paneCwdChanged(int a, void *b);          // #2(FUN_009192da)
	void paneInited(int a);                       // #3(FUN_009191c0)
	void screenCaptured(int a, bool b, int c, void *d, void *e); // #4(FUN_00919316)
	void screenResized(int a);                    // #5(FUN_009191f6)
	void screenZoomed(int a);                     // #6(FUN_0091922c)
	void sessionsChanged(void *a, void *b);       // #7(FUN_009193c6,2 参指针)
	void termAdded(int a, void *b);               // #8(FUN_00919262)
	void termsRemoved(void *a);                   // #9(FUN_00919372)
	void windowsChanged(void *a);                 // #10(FUN_009193f6)
	void windowsRemoved(void *a);                 // #11(FUN_0091939c)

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
	void *m_p108 = nullptr;      // +0x108(0x200 屏幕缓冲视图:始)
	void *m_p110 = nullptr;      // +0x110(视图:当前)
	void *m_p118 = nullptr;      // +0x118(视图:末 = 始+0x200)
	void *m_p120 = nullptr;      // +0x120(0x40 槽数组槽 3 指针)
	void *m_p128 = nullptr;      // +0x128(第二视图:始)
	void *m_p130 = nullptr;      // +0x130(视图:当前)
	void *m_p138 = nullptr;      // +0x138(视图:末 = 始+0x200)
	void *m_p140 = nullptr;      // +0x140(同 +0x120 槽指针)
	quint64 m_u100 = 8;          // +0x100(ctor 置 8)
	void *m_bufF8 = nullptr;     // +0xf8(operator_new(0x40) + operator_new(0x200) 屏幕缓冲,ctor 区段实读)
	QByteArray m_ba148;          // +0x148(ctor 清零区,余段实读)
	QByteArray m_ba150;          // +0x150(同上)
	void *m_l158 = nullptr;      // +0x158(语料:&QListData::shared_null;元素类型待对号)
	void *m_l160 = nullptr;      // +0x160(同上)
	void *m_map168 = nullptr;    // +0x168(语料:&QMapDataBase::shared_null;键值类型待对号)
	// +0x170..+0x240:27 个 QRegularExpression(tmux 控制序列解析表,ctor 余段
	// 逐个 FUN_00876d57(模式串)构造后移动赋值;模式串逐字见 Tmux.cpp ctor):
	QRegularExpression m_reBegin;                 // +0x170 %begin
	QRegularExpression m_reClientDetached;        // +0x178 %client-detached
	QRegularExpression m_reClientSessionChanged;  // +0x180 %client-session-changed
	QRegularExpression m_reEnd;                   // +0x188 %end
	QRegularExpression m_reError;                 // +0x190 %error
	QRegularExpression m_reExit;                  // +0x198 %exit
	QRegularExpression m_reLayoutChange;          // +0x1a0 %layout-change
	QRegularExpression m_reOutput;                // +0x1a8 %output
	QRegularExpression m_rePaneCwdChanged;        // +0x1b0 pane-cwd-changed
	QRegularExpression m_rePaneModeChanged;       // +0x1b8 %pane-mode-changed
	QRegularExpression m_rePaneRenamed;           // +0x1c0 %pane-renamed
	QRegularExpression m_reSessionChanged;        // +0x1c8 %session-changed
	QRegularExpression m_reSessionRenamed;        // +0x1d0 %session-renamed
	QRegularExpression m_reSessionsChanged;       // +0x1d8 %sessions-changed
	QRegularExpression m_reSessionWindowChanged;  // +0x1e0 %session-window-changed
	QRegularExpression m_reUnlinkedWindowAdd;     // +0x1e8 %unlinked-window-add
	QRegularExpression m_reUnlinkedWindowClose;   // +0x1f0 %unlinked-window-close
	QRegularExpression m_reUnlinkedWindowRenamed; // +0x1f8 %unlinked-window-renamed
	QRegularExpression m_reWindowAdd;             // +0x200 %window-add
	QRegularExpression m_reWindowClose;           // +0x208 %window-close
	QRegularExpression m_reWindowPaneChanged;     // +0x210 %window-pane-changed
	QRegularExpression m_reWindowRenamed;         // +0x218 %window-renamed
	QRegularExpression m_reLayoutAnchored;        // +0x220 几何解析(锚 ^)
	QRegularExpression m_reLayoutUnanchored;      // +0x228 几何解析(无锚)
	QRegularExpression m_reLayoutMark;            // +0x230 几何解析(mark 括号)
	QRegularExpression m_reWindowLayout;          // +0x238 窗口布局全解析
	QRegularExpression m_reRefreshClient;         // +0x240 refresh-client -C 命令
	quint8 m_b248 = 0;           // +0x248(ctor 清零;sizeof=0x250 含尾垫)
};
