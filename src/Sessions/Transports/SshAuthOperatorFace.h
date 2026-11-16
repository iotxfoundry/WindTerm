#pragma once

#include <QObject>
#include <QString>

// SshAuthOperatorFace — SSH 认证方式算子(QObject 派生,零字段,**三条判定虚面**)。
//
// 出处:RTTI "SshAuthOperator";sizeof = **0x30**
// (deleting 0x0086b482 的 operator_delete(_,0x30));
// dtor 0x0086b46e(19B)⇒ **零自有字段**(只有基类析构);
// 四条小虚面 + 一条主虚面:
//   vt12 0x0086a760(**7B**):`return param_2 == 4;`
//   vt13 0x0086a768(**7B**):`return param_2 == -1;`
//   vt14 0x0086a770(**7B**):`return (param_2 & 0xfffffffd) == 0;`
//   vt15 0x0086adc4(**694B**):主流程
// 分发 0x0086a9de(231B);metaObject = vt0 0x00918382(24B)。
//
// **三条 7 字节虚面是同一个设计的三处实例** —— 都是"对状态码 param_2 的判定":
//   vt12 `== 4`
//   vt13 `== -1`
//   vt14 `(v & ~2) == 0`  即 v ∈ {0, 2}
// ⇒ 这是"认证结果分类器":把 libssh 的返回值映射成
//   "是否成功 / 是否需要重试 / 是否是终态"三类。**不是三个独立开关**,
//   同一个 param_2 只会让其中一条为真 —— 装配时不能把它们当互不相关的谓词。
//
// 主虚面 vt15(694B)结构:先 `(**(*this+0x60))()` 问一次(失败即返回),
//   再从 +0x10 的列表取首项、对该项的 +0x18 列表逐元素做引用计数 detach 与
//   释放 —— 即**按 auth 方法列表逐个尝试**。
class SshAuthOperatorFace : public QObject {
	Q_OBJECT
public:
	explicit SshAuthOperatorFace(QObject *parent = nullptr);
	~SshAuthOperatorFace() override; // 0x0086b46e

	bool isSuccess(int code) const;      // vt12 0x0086a760
	bool isRetryable(int code) const;    // vt13 0x0086a768
	bool isTerminal(int code) const;     // vt14 0x0086a770
	void runAuth(int code);              // vt15 0x0086adc4(cited 694B)
};
