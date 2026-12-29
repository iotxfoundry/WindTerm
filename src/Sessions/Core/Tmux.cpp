// 出处:ctor FUN_0087842e(2971B)全函数实读真身(0x0087842e..0x00878fc9,
// 余段 0x00878600..0x00878f7a 本批落);dtor 0x007fd670(6261B)结构登记
// (铁律 6);QMetaObject 元数据(0x11aa220);分发体 0x00919420 与信号发射器
// FUN_00919198/1c0/1f6/22c/262/29e/2da/316/372/39c/3c6/3f6 真身
#include "Sessions/Core/Tmux.h"

Tmux::Tmux(void *param2, QObject *parent)
	: QObject(parent)
	, m_p10(param2)
{
	// 前段(0x0087842e..0x00878600):写 Tmux_vtable → +0x10 = param_2 →
	// +0x18/+0x20 = 0 → +0x28 字节 = 1 → +0x2c = -1 → +0x34 = 0xffffffff →
	// +0x40 QString shared_null → +0x48..+0x50 清零 → FUN_0087dd5c(+0x50,0)
	// 容器初始化 → +0x58..+0xf0 清零区 → FUN_0087dd5c(+0xa0,0) →
	// +0xf8..+0x140 清零 → +0x100 = 8。
	m_bufF8 = ::operator new(0x40); // 0x008785fc(语料 operator_new(0x40))
	// 语料:+0x100 = 8(槽数);0x40 数组槽位 (8-1>>1)=3(偏移 24)再存
	// operator_new(0x200) 屏幕缓冲(0x0087861f)。
	*(reinterpret_cast<void **>(m_bufF8) + 3) = ::operator new(0x200);

	// 余段(0x00878625..0x00878672,0x00878600 后续):0x200 缓冲指针组 ——
	// 槽 3 地址存 +0x120/+0x140;两组视图 {+0x108/+0x110/+0x118}、
	// {+0x128/+0x130/+0x138} 同指缓冲(始/当前/末 = 始+0x200)。
	void **slot3 = reinterpret_cast<void **>(m_bufF8) + 3; // puVar1(语料)
	void *buf = *slot3;                                    // pvVar4(语料)
	m_p120 = slot3;
	m_p110 = buf;
	m_p118 = static_cast<char *>(buf) + 0x200;
	m_p140 = slot3;
	m_p130 = buf;
	m_p138 = static_cast<char *>(buf) + 0x200;
	m_p108 = buf;
	m_p128 = buf;
	// +0x148..+0x248 清零区(0x00878679..0x008787d3):两 QByteArray →
	// 两 QList → 一 QMap 均落 shared_null;+0x170..+0x240 = 27 个
	// QRegularExpression d 指针清零(Qt5 默认构造 d=null,值成员默认构造即此);
	// +0x248 字节 = 0。值成员默认初始化承载,不再手写清零。
	// 语料 try 区 008787d3..00878f7a(CatchHandler @00878fd1)+ 前段各
	// CatchHandler @00878fc9/fe6/fd9/fe1:构造期异常展开 —— landing pad
	// 存异常指针后跳公共清理块(0x4ff795..0x4ffa06 区)销毁已构造成员再重抛
	// (objdump 0x878fc9..0x878fee 实读);值成员 + 编译器自动生成,不手写。
	// 27 个解析表逐条构造(0x008787d3..0x00878f7a,语料序):
	// FUN_00876d57(&tmp,"模式") = operator_new(8) +
	// QRegularExpression::QRegularExpression(tmp,"模式",0) 后移动赋值
	// (旧值 qregexp_delete,初值 null 无事)。模式串逐字转录:
	m_reBegin = QRegularExpression(QStringLiteral(
		"^%begin (?<timestamp>\\d++) (?<commandIndex>\\d++) (?<flags>\\d++)")); // → +0x170
	m_reClientDetached = QRegularExpression(QStringLiteral(
		"^%client-detached (?<clientName>\\S++)$")); // → +0x178
	m_reClientSessionChanged = QRegularExpression(QStringLiteral(
		"^%client-session-changed (?<clientName>\\S++) \\$(?<sessionId>\\d++) (?<sessionName>.++)$")); // → +0x180
	m_reEnd = QRegularExpression(QStringLiteral(
		"^%end (?<timestamp>\\d++) (?<commandIndex>\\d++) (?<flags>\\d++)")); // → +0x188
	m_reError = QRegularExpression(QStringLiteral(
		"^%error (?<timestamp>\\d++) (?<commandIndex>\\d++) (?<flags>\\d++)")); // → +0x190
	m_reExit = QRegularExpression(QStringLiteral(
		"^%exit( (?<reason>[^\\r\\n]++))?\\r?\\n\\033\\\\")); // → +0x198
	m_reLayoutChange = QRegularExpression(QStringLiteral(
		"^%layout-change @(?<windowId>\\d++) (?<layout>.++)$")); // → +0x1a0
	m_reOutput = QRegularExpression(QStringLiteral(
		"^%output %(?<paneId>\\d++) ")); // → +0x1a8
	m_rePaneCwdChanged = QRegularExpression(QStringLiteral(
		"^pane-cwd-changed pane_id:%(?<paneId>\\d++);pane_current_path:(?<paneCwd>[^;]*+);pane_pid:(?<panePid>\\d++)")); // → +0x1b0
	m_rePaneModeChanged = QRegularExpression(QStringLiteral(
		"^%pane-mode-changed %(?<paneId>\\d++)$")); // → +0x1b8
	m_rePaneRenamed = QRegularExpression(QStringLiteral(
		"^%pane-renamed %(?<paneId>\\d++) '(?<paneTitle>.+?)'$")); // → +0x1c0
	m_reSessionChanged = QRegularExpression(QStringLiteral(
		"^%session-changed \\$(?<sessionId>\\d++) (?<sessionName>.++)$")); // → +0x1c8
	m_reSessionRenamed = QRegularExpression(QStringLiteral(
		"^%session-renamed \\$(?<sessionId>\\d++) (?<sessionName>.++)$")); // → +0x1d0
	m_reSessionsChanged = QRegularExpression(QStringLiteral(
		"^%sessions-changed$")); // → +0x1d8
	m_reSessionWindowChanged = QRegularExpression(QStringLiteral(
		"^%session-window-changed \\$(?<sessionId>\\d++) @(?<windowId>\\d++)$")); // → +0x1e0
	m_reUnlinkedWindowAdd = QRegularExpression(QStringLiteral(
		"^%unlinked-window-add @(?<windowId>\\d++)$")); // → +0x1e8
	m_reUnlinkedWindowClose = QRegularExpression(QStringLiteral(
		"^%unlinked-window-close @(?<windowId>\\d++)$")); // → +0x1f0
	m_reUnlinkedWindowRenamed = QRegularExpression(QStringLiteral(
		"^%unlinked-window-renamed @(?<windowId>\\d++) (?<windowName>.++)$")); // → +0x1f8
	m_reWindowAdd = QRegularExpression(QStringLiteral(
		"^%window-add @(?<windowId>\\d++)$")); // → +0x200
	m_reWindowClose = QRegularExpression(QStringLiteral(
		"^%window-close @(?<windowId>\\d++)$")); // → +0x208
	m_reWindowPaneChanged = QRegularExpression(QStringLiteral(
		"^%window-pane-changed @(?<windowId>\\d++) %(?<paneId>\\d++)$")); // → +0x210
	m_reWindowRenamed = QRegularExpression(QStringLiteral(
		"^%window-renamed @(?<windowId>\\d++) (?<windowName>.++)$")); // → +0x218
	m_reLayoutAnchored = QRegularExpression(QStringLiteral(
		"^(?<width>\\d+)x(?<height>\\d++),(?<x>\\d++),(?<y>\\d++),(?<id>\\d++),?")); // → +0x220
	m_reLayoutUnanchored = QRegularExpression(QStringLiteral(
		"(?<width>\\d+)x(?<height>\\d++),(?<x>\\d++),(?<y>\\d++),(?<id>\\d++),?")); // → +0x228
	m_reLayoutMark = QRegularExpression(QStringLiteral(
		"^(?<width>\\d+)x(?<height>\\d++),(?<x>\\d++),(?<y>\\d++)(?<mark>[\\[\\{])")); // → +0x230
	m_reWindowLayout = QRegularExpression(QStringLiteral(
		"@(?<windowId>\\d++)\\s++(?<windowLayout>\\S++)\\s++(?<windowVisibleLayout>\\S++)\\s++(?<windowRawFlags>\\S*+)$")); // → +0x238
	m_reRefreshClient = QRegularExpression(QStringLiteral(
		"refresh-client -C (?<columns>\\d++),(?<rows>\\d++)")); // → +0x240
	// ctor 到此返回(0x00878f7a 后直落 epilogue;无 connect/初读调用)。
}

Tmux::~Tmux() // 0x007fd670(6261B)结构登记
{
	// 语料序:vtable 回写 → +0x28 QMap 族树消偿(5 层内联展开)→
	// +0x10 列表逐项(项含 +0x50 QMap,helper FUN_007fb0e6 9607B)→
	// QRegularExpression 件销毁(0x007f6be6)→ ~QObject() +
	// operator_delete(this,0x250)。容器原生析构承载,余量登记。
}
