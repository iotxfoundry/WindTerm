// 出处:0x00862bc6(683B,ssh_disconnectMsg 真身)。

#include "Sessions/Core/SshDisconnectClassify.h"

namespace {
bool contains(const QByteArray &text, const char *needle)
{
	return text.indexOf(needle) != -1; // CaseSensitive
}
void clearStateLeg(void *session);      // 0x007c85dc — cited
void emitMessageLeg(void *session, void *msg, const QByteArray &text); // 0x00911eb6 — cited
} // namespace

// 出处:0x00862bc6(683B)真身:子串判据(顺序敏感,长串先匹配)。
bool sshDisconnectClearsState(const QByteArray &reason)
{
	if (contains(reason, "SSH_MSG_DISCONNECT"))
		return true;
	if (contains(reason, "no error"))
		return true;
	if (contains(reason, "disconnected"))
		return true;

	if (contains(reason, "closed")) {
		// "not closed" 必须先判,否则会被 "closed" 抢先命中
		if (contains(reason, "not closed"))
			return contains(reason, "timeout"); // 只有叠加 timeout 才回 A
		return true;                            // 普通 "closed"
	}
	return contains(reason, "timeout");
}

// 0x00862bc6(683B)完整腿:判据 + 状态 + 发消息。
void sshDisconnectHandle(void *session, void *msg)
{
	const QByteArray reason; // 语料:QString::fromAscii(*(msg+0x08)) 的描述串

	if (sshDisconnectClearsState(reason))
		clearStateLeg(session); // A 腿才清

	emitMessageLeg(session, msg, reason); // 两支共用
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void clearStateLeg(void *) { }                                      // 0x007c85dc — cited
void emitMessageLeg(void *, void *, const QByteArray &) { }          // 0x00911eb6 — cited
} // namespace
