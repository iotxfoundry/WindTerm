// SshAuthOperatorFace.cpp — SSH 认证算子(队列机 + 超时管护)。
//
// 出处:ctor 0x0086a95e(94B)+ 0x0086a9c4(25B)+ 0x0086a856(224B)真身;
// dtor 0x0086b46e(19B)+ 0x0086a9de(231B)真身;vt12/13/14 0x0086a760/68/70 真身;
// runAuth 0x0086adc4(694B)真身;timerTick 0x0086ad30 真身;failAll 0x0086ab4e 真身;
// completeFront 0x0086b218 真身;report 0x0086b326 真身;disconnectLastError
// 0x0086a7e4 真身;setFront 0x0086acc6 真身;makeOp 0x0086aade 真身。
#include "Sessions/Transports/SshAuthOperatorFace.h"

// 出处:QMetaObject 无(qmo_extract 无 SshAuthOperator 条;vt0 0x00918382 =
// 非 moc 的 metaObject 腿);ctor 内联链如上。
SshAuthOperatorFace::SshAuthOperatorFace(QObject *parent)
	: QObject(nullptr) // 语料:QObject::QObject(this, 0) —— 显式无父(0x0086a95e)
{
	// 0x0086a9c4:基构造(FUN_0086a95e)后写派生 vtable。
	// +0x10 列表 = shared_null(默认)→ +0x18 = 句柄(由派生侧装配,引用档)
	// → +0x28 = operator_new(0x10),双 qword = 0x8000000000000000(无效态)。
	m_elapsed = new QElapsedTimer;
	m_elapsed->invalidate();
	// FUN_0086a856(224B)真身:new QTimer(this) → +0x20 → setInterval(实参
	// 折叠待对号)→ connectImpl(timeout → FUN_0086ad30,type=0,functor 槽)。
	m_timer = new QTimer(this);
	connect(m_timer, &QTimer::timeout, this, &SshAuthOperatorFace::timerTick);
}

SshAuthOperatorFace::~SshAuthOperatorFace() // 0x0086b46e + 0x0086a9de(231B)真身
{
	// 语料序:vtable 回写 → operator_delete(m_elapsed, 0x10) → m_elapsed = 0 →
	// 逐项释放 m_ops(项:+0x30 函子销毁 → FUN_0086b430(+0x18 子队列)→
	// QVariant 析构 → operator_delete(_,0x40))→ 列表置 shared_null →
	// FUN_0086b450 ×3 → ~QObject()。成员析构即等价。
	delete m_elapsed;
	m_elapsed = nullptr;
	qDeleteAll(m_ops);
	m_ops.clear();
}

bool SshAuthOperatorFace::isSuccess(int code) const { return code == 4; }   // 0x0086a760
bool SshAuthOperatorFace::isRetryable(int code) const { return code == -1; } // 0x0086a768
bool SshAuthOperatorFace::isTerminal(int code) const                         // 0x0086a770
{
	return (code & 0xfffffffd) == 0;
}

SshAuthOp *SshAuthOperatorFace::makeOp() // 0x0086aade(84B)真身
{
	// 语料:operator_new(0x40) → +0x00=0 → +0x08 QVariant 无效 →
	// +0x18 列表 = shared_null → +0x30 = 0(余量随构造零值)。
	return new SshAuthOp;
}

void SshAuthOperatorFace::setFront(void *a, const QVariant &b) // 0x0086acc6(106B)真身
{
	if (m_ops.isEmpty())
		return;
	SshAuthOp *op = m_ops.front(); // detach(FUN_0086bb50)
	if (op == nullptr)
		return;
	op->m_a0 = a;
	op->m_a1 = b;
}

void SshAuthOperatorFace::timerTick() // 0x0086ad30(148B)真身
{
	if (m_ops.isEmpty())
		return;
	SshAuthOp *op = m_ops.front(); // detach(FUN_0086bb50)
	if (op == nullptr || op->m_sub.isEmpty())
		return;
	void *entry = op->m_sub.front(); // 子队列 detach(FUN_0086ba10)
	if (entry == nullptr)
		return;
	if (*static_cast<void **>(entry) == nullptr) {
		// 语料:+0x10 为空 → std::__throw_bad_function_call();此处以
		// 直返近似(不抛),记录于 quirks 待对表。
		return;
	}
	// 语料:**(entry+0x18)(entry) → 结果码(int)—— std::function 调用腿,
	// 宿主未落,引用档。
	int result = 0; // cited
	runAuth(result); // vt+0x78 = 0x0086adc4
}

void SshAuthOperatorFace::failAll(int code) // 0x0086ab4e(282B)真身
{
	while (!m_ops.isEmpty()) {
		SshAuthOp *op = m_ops.front(); // detach(FUN_0086bb50)
		if (op->m_callback != nullptr) {
			op->m_callback(&op->m_fnValue, &code); // 语料:(+0x38)(+0x20, &code)
		}
		if (op->m_fnDestroy != nullptr) {
			op->m_fnDestroy(&op->m_fnValue, &op->m_fnValue, 3); // 函子销毁
		}
		// FUN_0086b430(op+0x18)(子队列引用释放)+ QVariant 析构 + delete 0x40
		delete op;
		m_ops.erase(m_ops.begin());
	}
}

void SshAuthOperatorFace::completeFront(int code) // 0x0086b218(270B)真身
{
	if (m_ops.isEmpty())
		return;
	SshAuthOp *op = m_ops.front(); // detach(FUN_0086bb50)
	if (op == nullptr)
		return;
	if (op->m_callback != nullptr) {
		op->m_callback(&op->m_fnValue, &code); // 语料:(+0x38)(+0x20, &param_2)
	}
	if (op->m_fnDestroy != nullptr) {
		op->m_fnDestroy(&op->m_fnValue, &op->m_fnValue, 3);
	}
	delete op;
	m_ops.erase(m_ops.begin());
	if (!m_ops.isEmpty())
		timerTick(); // FUN_0086ad30 —— 起下一认证
}

void SshAuthOperatorFace::report(int code) // 0x0086b326(149B)真身
{
	if (m_handle != nullptr && !m_ops.isEmpty()) {
		SshAuthOp *op = m_ops.front(); // detach(FUN_0086bb50)
		if (op != nullptr) {
			// FUN_00869602(m_handle, op->m_a0, &op->m_a1, FUN_0062768a(code))
			// —— ssh 上报腿未落,引用档。
		}
	}
	if (code != 0)
		completeFront(code);
	else
		failAll(0);
}

void SshAuthOperatorFace::disconnectLastError() // 0x0086a7e4(103B)真身
{
	if (m_handle == nullptr)
		return;
	// 语料:FUN_00627926(*(m_handle+0x70)) → ssh_errorToStruct →
	// ssh_disconnectMsg(m_handle, err) —— ssh 腿未落,引用档。 // cited
}

void SshAuthOperatorFace::runAuth(int code) // 0x0086adc4(694B)真身
{
	if (!isSuccess(code)) { // 门 vt+0x60(asm 0x86adda:实参 = code)
		if (!m_ops.isEmpty()) {
			SshAuthOp *op = m_ops.front(); // detach(FUN_0086bb50)
			if (op != nullptr) {
				if (!op->m_sub.isEmpty()) {
					// 子队列首项 detach(FUN_0086ba10)→ 0x20 函子
					// (+0x10 非空则销毁)→ operator_delete(_,0x20) →
					// QListData::erase —— std::function 腿未落,引用档。
				}
				if (isTerminal(code)) {
					if (!op->m_sub.isEmpty()) {
						timerTick(); // FUN_0086ad30 → 起下一认证
						m_elapsed->invalidate(); // LAB_0086adf1
						return;
					}
				} else if (isRetryable(code)) {
					disconnectLastError(); // vt+0x80 = 0x0086a7e4
				}
				report(code); // vt+0x88 = 0x0086b326
			}
		}
		m_elapsed->invalidate(); // LAB_0086adf1
		return;
	}
	// code == 4 = 等待码(asm 0x86aece:code×1000 = 超时 ms)。
	const qint64 ms = qint64(code) * 1000;
	if (!m_elapsed->isValid()) // 0x86afe0:无效 → start
		m_elapsed->start();
	if (!m_elapsed->hasExpired(ms)) { // 0x86aef6
		m_timer->start();             // 0x86afa5:QTimer::start() 无参(预设 interval)
		return;
	}
	m_elapsed->invalidate();
	// "Time out, please try again."@0xcb8571 → FUN_0062919c(-1, msg) →
	// ssh_disconnectMsg(m_handle, err)(0x86af44)—— ssh 腿引用档;
	// 末步 failAll(-1)(FUN_0086ab4e(this, 0xffffffff),asm 0x86af8d)。
	failAll(-1); // cited
}

void SshAuthOperatorFace::submit() // 0x0086b08a(69B)引用档
{
	// 语料:FUN_0086b4a8(栈上 std::function)→ FUN_0086ac68(this, fn) →
	// 函子销毁 → FUN_0086ad30(this)。functor 腿未落,cited。
	timerTick(); // cited
}

void SshAuthOperatorFace::submitData(void *a, const QVariant &b) // 0x0086b0d8(76B)引用档
{
	// 语料:FUN_0086acc6(this, a, b) → FUN_0086b08a(this)。cited。
	setFront(a, b);
	submit(); // cited
}

void SshAuthOperatorFace::appendContinuation(void *fn) // 0x0086ac68(93B)引用档
{
	// 语料:首项 detach → FUN_0086b910(op+0x18, fn)(子队列追加)。
	// functor 腿未落,cited。
	Q_UNUSED(fn); // cited
}

void SshAuthOperatorFace::replaceContinuation(void *fn) // 0x0086b12c(227B)引用档
{
	// 语料:首项 detach → 旧 +0x20/+0x28/+0x30/+0x38 与 param_2 函子
	// (+0x10/+0x18)四路交换,旧函子经 +0x30 销毁。functor 腿未落,cited。
	Q_UNUSED(fn); // cited
}
