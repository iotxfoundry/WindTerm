#pragma once

#include <QThread>
#include <QByteArray>
#include <QList>
#include <QMap>
#include <QString>
#include <QVariant>

class TextEdit;

// TerminalSender — 终端发送线程(QThread 派生,把文本/hex 按间隔重复发往多目标页签)。
//
// 出处:QMetaObject 0x011a8ce0(class="TerminalSender",methods=3,signals=3;
// 字符串池:"TextEdit* / textEdit value maximum count / writeHex bytes /
// writeText text" —— 信号形参即此);qt_metacast FUN_00914d46 → QThread::qt_metacast
// (基类 QThread);metacall FUN_00914d88(93B)+ 分发 FUN_00914cac(154B)真身;
// 信号发射 FUN_00914bf8(#0)/ FUN_00914c58(#1)/ FUN_00914c82(#2)真身;
// ctor 007b86dc(73B)真身;dtor 0x009165c0(6081B)/ deleting FUN_00914df0
// (6094B,尾 operator_delete(_,0x38) → sizeof=0x38)结构登记(~95% 为
// +0x28 QMap QVariant 树 + 列表内联消偿,铁律 6);
// run = vt12 007b8c48(4210B)真身(发送主循环,分面 readParams /
// nextTextUnit / nextHexUnit);
// qstring_unescape 007b8726(1297B)真身(自由函数,唯一调用方 = 参数置入
// FUN_007b9d5e,007ba783 行模式逐行调用);
// 消费点 = 0x00738346 区段发送 handler(s_TabTargetTitle_738346:variant
// {targets,text} → new TerminalSender(0x38)→ connect finished/progress →
// 页签 "king::start" 图标 + TabTime/TabTargetTitle 属性 → FUN_007b9d5e 置参
// → QThread::start)。
class TerminalSender : public QThread {
	Q_OBJECT

public:
	explicit TerminalSender(QObject *parent); // 007b86dc
	void run() override;                      // 007b8c48 真身

signals:
	void progress(TextEdit *textEdit, int value, int maximum, int count); // #0 FUN_00914bf8
	void writeHex(const QByteArray &bytes);  // #1 FUN_00914c58
	void writeText(const QString &text);     // #2 FUN_00914c82

private:
	// 007b9479–007b8f1e:run 开局对 m_params 的五键取参(见 readParams)。
	struct SendParams {
		TextEdit *target; // "text" → TextEdit*(007b8ce0–007b968c)
		int count;        // "count"(007b8d73 区 toInt)
		double interval;  // "interval"(007b8dde 区 toDouble)
		int mode;         // "mode"(007b8e4b 区 toInt;0=文本 1=hex)
		int unit;         // "unit"(007b8eb4 区 toInt;0=字/字节 1=行)
	};
	SendParams readParams();                                             // 007b9479–007b8f1e
	QString nextTextUnit(int unit, long &index, int &repeats, int &sent); // 007b8f62–007b9290
	QByteArray nextHexUnit(int unit, long &index, int &repeats);          // 007b9140–007b9201

	QByteArray m_hex;                 // +0x10(mode==1 源;FUN_007b9d5e 007ba658 区写入)
	QString m_text;                   // +0x18(mode==0/unit==0 源;007ba13b 区 fromUtf8 写入)
	QList<QString> m_lines;           // +0x20(mode==0/unit==1 行源;007ba691 区逐行 unescape+'\r' 追加)
	QMap<QString, QVariant> m_params; // +0x28(FUN_007b9d5e 头整体置入;dtor 对树消偿)
	quint8 m_stop = 0;                // +0x30(run 主循环中止标志,run 只读;写入方未落)
	uint m_connCount = 0;             // +0x34(写信号已连接目标数;setter 007ba49f/007ba840 区逐目标 ++)
};

// qstring_unescape — 007b8726(1297B)真身。唯一调用方 = TerminalSender 参数
// 置入 FUN_007b9d5e(007ba783 行模式逐行调用),同装配链随本组落(归位三步②)。
QString qstring_unescape(QString text);
