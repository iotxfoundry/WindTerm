#pragma once

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include <QVariant>
#include <QList>

// SshAuthOperatorFace — SSH 认证算子(队列机 + 超时管护)。
//
// 出处:RTTI "SshAuthOperator";两级 vtable:基 0x011a9278(ctor 0x0086a95e、
// dtor 链 0x0086a9de)/派生 SshAuthOperator_vtable(0x1191ed0 组,
// vtable_scan 实名 0x1191ed0);sizeof = 0x30(deleting 0x0086b482 的
// operator_delete(_,0x30));
// ctor 0x0086a95e(94B)+ 0x0086a9c4(25B)+ FUN_0086a856(224B,QTimer 装配)真身;
// dtor 0x0086b46e(19B)+ 分发清理 0x0086a9de(231B)真身;
// vt12 0x0086a760(7B)/ vt13 0x0086a768(7B)/ vt14 0x0086a770(7B)真身;
// vt15 runAuth 0x0086adc4(694B)真身;timerTick 0x0086ad30(148B,QTimer::timeout
// 槽,connectImpl type=0)真身;failAll 0x0086ab4e(282B)真身;
// completeFront 0x0086b218(270B)真身;report 0x0086b326(149B)真身(ssh 腿引用档);
// disconnectLastError 0x0086a7e4(103B)真身(ssh 腿引用档);
// setFront 0x0086acc6(106B)真身;makeOp 0x0086aade(84B)真身;
// submit 0x0086b08a(69B)/ submitData 0x0086b0d8(76B)/ appendContinuation
// 0x0086ac68(93B)/ replaceContinuation 0x0086b12c(227B)引用档(std::function 腿);
// 同族谓词实例(兄弟算子类):0x0086a93e(==-2)/ 0x0086a946(==-1‖==-0x7f)/
// 0x0086a958(==0)—— 各 7/18/6B,未落。
//
// 队列模型:+0x10 QList<0x40 项>;项 = {a0, QVariant, 0x18 子队列(0x20
// std::function 续延), std::function(0x20..0x30)+0x30 manager, +0x38 完成回调};
// +0x18 ssh 句柄;+0x20 QTimer;+0x28 QElapsedTimer(operator_new(0x10),
// 0x8000000000000000 无效态起)。
//
// vt15 语义(asm 0x86aece 实证):code==4 ⇒ **等待码**(code×1000 = 超时 ms,
// 启动秒表;未到期 → QTimer::start()(0x86afa5,无参,走预设 interval);
// 到期 → "Time out, please try again."@0xcb8571 → ssh_disconnectMsg →
// failAll(-1));code≠4 ⇒ 出队推进(completeFront / report)。
struct SshAuthOp {              // 0x40 队列项(FUN_0086aade 构造)
	void *m_a0 = nullptr;       // +0x00(FUN_0086acc6 写)
	QVariant m_a1;              // +0x08(FUN_0086acc6 写)
	QList<void *> m_sub;        // +0x18(0x20 字节 std::function 续延项)
	void *m_fnValue = nullptr;  // +0x20(std::function 函子值前半)
	void *m_fnValue2 = nullptr; // +0x28(后半)
	void *m_fnDestroy = nullptr;// +0x30(manager/销毁;std::function)
	void *m_callback = nullptr; // +0x38(完成回调,被调时传 &m_fnValue 与 &code)
};

class SshAuthOperatorFace : public QObject {
	Q_OBJECT
public:
	explicit SshAuthOperatorFace(QObject *parent = nullptr); // 0x0086a95e/0x0086a9c4
	~SshAuthOperatorFace() override; // 0x0086b46e + 0x0086a9de

	bool isSuccess(int code) const;      // vt12 0x0086a760(==4;等待码门)
	bool isRetryable(int code) const;    // vt13 0x0086a768(==-1)
	bool isTerminal(int code) const;     // vt14 0x0086a770((v & ~2) == 0)
	void runAuth(int code);              // vt15 0x0086adc4 真身
	void timerTick();                    // 0x0086ad30(QTimer::timeout)真身
	void failAll(int code);              // 0x0086ab4e 真身
	void completeFront(int code);        // 0x0086b218 真身
	void report(int code);               // 0x0086b326 真身
	void disconnectLastError();          // 0x0086a7e4 真身
	void setFront(void *a, const QVariant &b); // 0x0086acc6 真身
	void submit();                       // 0x0086b08a 引用档
	void submitData(void *a, const QVariant &b); // 0x0086b0d8 引用档
	void appendContinuation(void *fn);   // 0x0086ac68 引用档
	void replaceContinuation(void *fn);  // 0x0086b12c 引用档

	static SshAuthOp *makeOp();          // 0x0086aade(84B)真身

private:
	QList<SshAuthOp *> m_ops;           // +0x10
	void *m_handle = nullptr;           // +0x18(ssh 句柄;消费面 FUN_00869602/ssh_* 引用档)
	QTimer *m_timer = nullptr;          // +0x20(FUN_0086a856:timeout→timerTick,setInterval 实参折叠待对号)
	QElapsedTimer *m_elapsed = nullptr; // +0x28(operator_new(0x10),无效态)
};
