// SshAuthOperatorFace.cpp — SSH 认证方式算子。

#include "Sessions/Transports/SshAuthOperatorFace.h"

// 出处:RTTI "SshAuthOperator";ctor 内联在调用点。
SshAuthOperatorFace::SshAuthOperatorFace(QObject *parent)
    : QObject(parent)
{
}

// dtor 0x0086b46e(19B)真身:零自有字段;
// deleting 0x0086b482(37B)真身:+ operator_delete(this, 0x30)。
SshAuthOperatorFace::~SshAuthOperatorFace() = default;

// vt12 0x0086a760(**7B**)真身:`return code == 4;`
bool SshAuthOperatorFace::isSuccess(int code) const { return code == 4; }

// vt13 0x0086a768(**7B**)真身:`return code == -1;`
bool SshAuthOperatorFace::isRetryable(int code) const { return code == -1; }

// vt14 0x0086a770(**7B**)真身:`return (code & 0xfffffffd) == 0;`
//   ⇔ code ∈ {0, 2}(掩掉 bit1 后为 0)。
bool SshAuthOperatorFace::isTerminal(int code) const
{
	return (code & 0xfffffffd) == 0;
}

// vt15 0x0086adc4(**694B**):主认证流程 —— 门 `(**(*this+0x60))()` 之后
//   按 +0x10 列表逐项尝试(每项的 +0x18 是子列表,做 detach + 引用计数释放)。
//   本批只锚入口,实体留 ssh-internals 开批。
void SshAuthOperatorFace::runAuth(int code) { Q_UNUSED(code); }
