#pragma once

#include <QObject>
#include <QString>

class QTextDecoder;

// ToolRunnerFace — 外部工具运行器(QObject 派生,**3 条信号,全是终止态**)。
//
// 出处:RTTI "ToolRunner";QMetaObject 0x0119f6e0
// (rev=8,class="ToolRunner",methods=3,**signals=3**,props=0,superdata=0);
// sizeof = **0x30**(deleting 0x00696e8e 的 operator_delete(_,0x30));
// dtor 0x00696dbe(208B);分发 0x008fd4ec(132B);
// metacast 0x008fd636 / metacall 0x008fd678(93B)。
//
// 三条信号(串表实读,按索引):
//   #0 canceled()          被取消
//   #1 errored(...)        出错
//   #2 captured(...)       捕获到输出
// ⇒ 三条都是**终止态**(取消 / 错 / 采集完成),没有"进度"信号 ——
//   与 TransferTask(taskProgress)不同,工具是**一次性跑完再回报**。
//
// 字段(dtor 实读):
//   +0x20 QString(错误串 / 输出串)
//   +0x28 **QTextDecoder***(dtor 里 `QTextDecoder::~QTextDecoder` +
//        `operator_delete(_, **0x28**)`)⇒ 解码器本身也是 0x28 字节。
//   ⇒ 本类**自己解码外部进程输出**,不是拿原始字节 —— 这条决定了
//     工具输出可以正确处理非 UTF-8。
class ToolRunnerFace : public QObject {
	Q_OBJECT
public:
	explicit ToolRunnerFace(QObject *parent = nullptr);
	~ToolRunnerFace() override; // 0x00696dbe

signals:
	void canceled();                        // #0
	void errored(const QString &message);   // #1
	void captured(const QString &output);   // #2

private:
	QString m_f20;                 // +0x20
	QTextDecoder *m_decoder28 = nullptr; // +0x28(0x28 字节)
};
