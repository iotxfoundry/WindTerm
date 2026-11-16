#pragma once

#include <QByteArray>
#include <QObject>
#include <QString>

// SuperTermFace — 终端"视图面"抽象(QObject 派生,**37 条信号 / 0 条槽**)。
//
// 出处:RTTI "SuperTerm";QMetaObject 0x011a82e0
// (rev=8,class="SuperTerm",**methods=37 / signals=37 / props=0**,superdata=0);
// sizeof = **0x210**(deleting 0x007f5b58 的 operator_delete(_,0x210));
// dtor 0x007f582e(809B);metacall 0x0091439a(109B);
// metacast 0x00914358;metaObject 0x00913150(24B);
// 分发 h91382e 0x0091382e(**2834B**,cited);
// 尾部键位表 h7fa000 0x007fa000(90B);QMap free-tree 0x007f834c(4449B —— **模板实例**)。
//
// **这 37 条信号就是终端视图的完整对外契约**,按索引分组如下(顺序即契约):
//
//   [ANSI 模式]  0 ansiModeEntered / 1 ansiModeExited
//   [通用]       2 asyncMessage
//   [提示音]     3 bellRequested
//   [数据]       4 binaryBytesRead / 30 transferBinary
//   [光标]       5 caretColorChanged / 6 caretStyleChanged / 7 caretVisibleChanged
//                8 cursorShapeChanged
//   [消息]       9 messageNotified / 12 remoteDirectoryNotified
//   [调制解调器] 10 modemFinished / 11 modemStarted
//   [坐标映射]  13 requestMapToScreenColumn / 14 requestMapToScreenPoint
//               15 requestMapToScreenRow / 16 requestMapToWindowColor
//   [屏幕]      17 screenChanged / 18 screenReversed / 19 scrollbackErased
//               20 scrollBarVisibleChanged
//   [tmux]      21 tmuxControlModeEntered / 22 tmuxControlModeExited
//               23 tmuxErrorOccurred / 24 tmuxPaneCwdChanged / 25 tmuxScreenChanged
//               26 tmuxSessionsChanged / 27 tmuxTermsRemoved
//               28 tmuxWindowsChanged / 29 tmuxWindowsRemoved
//   [窗口]      31 windowMoved / 32 windowSelectionsRead / 33 windowSelectionsWritten
//               34 windowSizeChanged / 35 windowStateChanged / 36 windowTitleChanged
//
// ⇒ 三条结构性结论:
//   ① **10 条 tmux 信号**(21..29)说明 tmux 控制模式是终端的**一等公民**,
//      不是外挂插件;
//   ② **4 条坐标映射"请求"信号**(13..16)说明终端与视图的坐标转换是
//      **反向询问**(视图发信号问谁要坐标),不是直接调用;
//   ③ 37 条信号里**没有一条槽** —— 这是一个纯"事件源",命令下发走
//      SuperCommander 的 259 条槽。两侧分工清晰。
//
// 字段(dtor 809B 只碰 **+0x1e0** 一处列表):详见 dtor 注释。
// ⚠ 0x1e0 的列表元素带引用计数(dtor 走 0x007fa000),与 BreadButton 同型。
class SuperTermFace : public QObject {
	Q_OBJECT

public:
	explicit SuperTermFace(QObject *parent = nullptr);
	~SuperTermFace() override; // 0x007f582e

signals:
	void ansiModeEntered();                              // #0
	void ansiModeExited();                               // #1
	void asyncMessage(const QString &message);            // #2
	void bellRequested();                                // #3
	void binaryBytesRead(const QByteArray &bytes);        // #4
	void caretColorChanged();                            // #5
	void caretStyleChanged();                            // #6
	void caretVisibleChanged(bool visible);              // #7
	void cursorShapeChanged();                           // #8
	void messageNotified(const QString &message);         // #9
	void modemFinished();                                // #10
	void modemStarted();                                 // #11
	void remoteDirectoryNotified(const QString &path);    // #12
	void requestMapToScreenColumn(int column);            // #13
	void requestMapToScreenPoint(const QPoint &point);     // #14
	void requestMapToScreenRow(int row);                  // #15
	void requestMapToWindowColor(int color);              // #16
	void screenChanged();                                // #17
	void screenReversed(bool reversed);                   // #18
	void scrollbackErased();                             // #19
	void scrollBarVisibleChanged(bool visible);           // #20
	void tmuxControlModeEntered();                        // #21
	void tmuxControlModeExited();                         // #22
	void tmuxErrorOccurred(const QString &message);        // #23
	void tmuxPaneCwdChanged(const QString &path);          // #24
	void tmuxScreenChanged();                             // #25
	void tmuxSessionsChanged();                           // #26
	void tmuxTermsRemoved();                              // #27
	void tmuxWindowsChanged();                            // #28
	void tmuxWindowsRemoved();                            // #29
	void transferBinary(const QByteArray &bytes);          // #30
	void windowMoved(const QPoint &pos);                   // #31
	void windowSelectionsRead();                          // #32
	void windowSelectionsWritten();                       // #33
	void windowSizeChanged(int cols, int rows);            // #34
	void windowStateChanged();                            // #35
	void windowTitleChanged(const QString &title);         // #36

private:
	void *m_list1e0 = nullptr; // +0x1e0(元素带引用计数)
};
