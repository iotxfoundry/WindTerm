#pragma once

#include <QThread>
#include <QByteArray>
#include <QList>
#include <QMap>

// TerminalSender — 终端发送线程(QThread 派生,把文本/hex 发往多目标页签)。
//
// 出处:QMetaObject 0x011a8ce0(class="TerminalSender",methods=3,signals=3);
// qt_metacast 0x00914d46 → QThread::qt_metacast(基类 QThread);
// metacall 0x00914d88(93B)+ 分发 0x00914cac(154B)真身;
// 信号发射 0x00914bf8(#0,4 参)/ 0x00914c58(#1)/ 0x00914c82(#2)真身;
// ctor 0x007b86dc(73B)真身;dtor 0x009165c0(6081B)/ deleting 0x00914df0
// (6094B,尾 operator_delete(_,0x38) → sizeof=0x38)结构登记(~95% 为
// +0x28 QMap QVariant 树 + 列表内联消偿,铁律 6);
// run = vt12 0x007b8c48(4210B)引用档(发送主循环,未分面);
// qstring_unescape 0x007b8726(1297B)引用档(转义序列处理);
// 消费点 = 0x007383a4 区段发送 handler(variant {targets,text} →
// new TerminalSender → connect finished/progress → 页签 "king::start" 图标 +
// TabTime/TabTargetTitle 属性)。
class TerminalSender : public QThread {
	Q_OBJECT

public:
	explicit TerminalSender(QObject *parent); // 0x007b86dc
	void run() override;                      // 0x007b8c48 引用档

signals:
	void progress(void *a, uint b, uint c, uint d); // #0 0x00914bf8(形参类型待对号)
	void writeHex(void *a);  // #1 0x00914c58(同上)
	void writeText(void *a); // #2 0x00914c82(同上)

private:
	QByteArray m_b10;        // +0x10(ctor shared_null)
	QByteArray m_b18;        // +0x18
	QList<void *> m_list20;  // +0x20
	QMap<QString, QVariant> m_map28; // +0x28(dtor 对树消偿)
	quint8 m_b30 = 0;        // +0x30
	uint m_u34 = 0;          // +0x34
};
