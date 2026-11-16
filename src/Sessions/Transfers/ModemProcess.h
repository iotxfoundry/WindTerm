#ifndef SESSIONS_TRANSFERS_MODEMPROCESS_H
#define SESSIONS_TRANSFERS_MODEMPROCESS_H

#pragma once

// ModemProcess — 外部传输程序(lrzsz 的 rz/sz 或 zsz/sz)的进程封装。
// RTTI 类名 "ModemProcess"(vtable 0x11a6fa8);ctor = termproc_init(0x007a230e,
// 869B),dtor = 0x007a200e(249B)。基类 = QProcess(ctor 首句实读)。
// metaobject 自有方法:`readyRead`(1 参)。
//
// 字段:
//   +0x10 QMutex         *(8B,operator_new(8))
//   +0x18 QWaitCondition *(8B)
//   +0x20 bool           启动完成旗标(0x007a26be 置 1 + wakeOne)
//   +0x24 int            mode(由 ctor 第 1 实参写入;== 1 时才做 matcher 匹配)
//   +0x28 bool           matcher 命中旗标(0x007a26d8 置 1)
//   +0x30 QByteArray     stdout 累积
//   +0x38 QByteArray     stderr 累积
//   +0x40 QByteArrayMatcher *(0x410B)

#include <QByteArray>
#include <QMutex>
#include <QProcess>
#include <QWaitCondition>

class QByteArrayMatcher;

class ModemProcess : public QProcess {
	Q_OBJECT

public:
	explicit ModemProcess(int mode, QObject *parent = nullptr); // termproc_init
	~ModemProcess() override;                                  // 007a200e

signals:
	// metaobject 自有方法 `readyRead`(1 参,实参 = 通道号;发射器 0x0090eb78,
	// 槽 FUN_007a0f86 里 `**(int **)(param_4 + 8)` 实读:0 = stdout / 1 = stderr)。
	// 它与 QIODevice::readyRead() 同名不同签名 —— 本声明隐藏基类那个,
	// 故 `&ModemProcess::readyRead` 唯一指向本信号。
	void readyRead(int channel);

	QByteArray takeStdout(); // 007a217c
	QByteArray takeStderr(); // 007a2120

	bool isMatched() const { return m_matched28; } // +0x28(ZModem::isRunning 读它取反)
	void signalFinished();                  // 007a26be
	void startProcess();                    // 007a26ce
	void writeData(const QByteArray &data); // 007a26d8
	void clearFlag();                       // 007a2720

private:
	void wire(); // 007a2214

	// 两条 readyRead 槽(实读):
	//   stdout FUN_007a1d70(399B):等消费者取空 → readAllStandardOutput 入 +0x30
	//     → mode==0(接收)且未命中:emit readyRead(0);再跑 matcher,命中置
	//     +0x28 并 closeWriteChannel();mode!=0 只 emit。
	//   stderr FUN_007a1f07(247B):readAllStandardError 追加 +0x38 → emit readyRead(1)。
	void onReadyReadStandardOutput();
	void onReadyReadStandardError();

	QMutex *m_mutex10 = nullptr;            // +0x10
	QWaitCondition *m_cond18 = nullptr;     // +0x18
	bool m_f20 = false;                     // +0x20
	int m_mode24 = 0;                       // +0x24
	bool m_matched28 = false;               // +0x28
	QByteArray m_out30;                     // +0x30
	QByteArray m_err38;                     // +0x38
	QByteArrayMatcher *m_matcher40 = nullptr; // +0x40
};

#endif // SESSIONS_TRANSFERS_MODEMPROCESS_H

// ───────── 元接口补录(2026-11-16,出处:QMetaObject 0x011a70a0)─────────
// rev=8,class="ModemProcess",methods=1 **signals=1**,superdata=0。
// 唯一信号:`readyRead()` —— 与 QProcess / QTcpSocket / SuperPty 同形,
//   ⇒ 传输进程被当作"流"消费:底层写 stdin,stdout 就绪即发信号。
//   **本会话第 4 处同名 readyRead**(SuperPty / ShellProcess / 本类),
//   三处都是"把一个外部进程/句柄包成可读流"的统一做法。
//
// dtor 0x007a200e(249B)/deleting 0x007a2108(23B,**operator_delete(_, 0x48)**)。
// metacall 0x0090ec28(90B) ⇒ 有 1 条自有记录(与 signals=1 一致)。
