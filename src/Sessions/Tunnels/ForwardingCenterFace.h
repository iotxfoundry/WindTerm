#pragma once

#include <QList>
#include <QObject>

// ForwardingCenterFace — 端口转发中心(QObject 派生,4 条信号)。
//
// 出处:RTTI "ForwardingCenter";QMetaObject 0x0119f260
// (rev=8,class="ForwardingCenter",methods=4,**signals=4**,props=0,superdata=0);
// sizeof = **0x28**(deleting 0x005ece34 的 operator_delete(_,0x28));
// dtor 0x005ecd00(308B);列表销毁腿 0x005ee504(38B);
// 子件清理 0x005ee303(154B);metacast 0x008fca4a / metacall 0x008f8c94e→0x008fc94e(128B)。
//
// 四条信号(串表实读,全部围绕代理服务器生命周期):
//   #0 newTcpSocket(...)      新连接
//   #1 proxyServerClosed()    代理服务关闭
//   #2 proxyServerError(...)  代理服务出错
//   #3 proxyServerReady(...)  代理服务就绪
// ⇒ 与本会话已落的 **ProxyServer**(QTcpServer 派生,信号 newTcpSocket /
//   proxyError)正好对接:ProxyServer 报事件,本中心汇总成"就绪/出错/关闭"。
//
// 字段(dtor 实读):+0x18 一个列表(元素 0x18 字节,走 0x005ef878 清理);
//   +0x20 另一个列表(销毁腿 0x005ee504 走 qlist_data_unref)。
//   0x20+8=0x28 = sizeof,自洽 ⇒ 只有这两个字段。
//
// ⚠ 0x005ee52a(**4449B**)又一次是 QMap<QString,QVariant> free-tree 模板实例
//   (本会话第 5 次),不是本类逻辑。
class ForwardingCenterFace : public QObject {
	Q_OBJECT
public:
	explicit ForwardingCenterFace(QObject *parent = nullptr);
	~ForwardingCenterFace() override; // 0x005ecd00

signals:
	void newTcpSocket();                          // #0
	void proxyServerClosed();                     // #1
	void proxyServerError(const QString &message); // #2
	void proxyServerReady();                      // #3

private:
	QList<void *> m_list18; // +0x18(元素 0x18 字节)
	QList<void *> m_list20; // +0x20
};
