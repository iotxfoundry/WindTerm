// 出处:0x007e3c6e(806B,terminal_encodeKey 真身)。

#include "Terminal/TerminalKeyEncode.h"

namespace {
bool   extendedEncoderEnabled(void *host58);                          // 0x007e2c72 — cited
QByteArray encodeExtended(void *ctxF8, quint32 key, quint32 mods, const QByteArray &text); // 0x007a2f5e — cited
quint32 compositeId(quint32 packed);                                  // 0x00674cce — cited
bool   isBoundKey(void *session, quint32 key, quint32 mods);          // 0x007e3bee — cited
QByteArray lookupKeyTable(void *table, quint32 compositeId);          // 0x007e27a0 — cited
quint32 altMappedKey(void *ctxF8, quint32 key, quint32 modsMasked);   // 0x007a2ce8 — cited

constexpr quint32 kModAlt = 0x4000000;
constexpr quint32 kModPadMode = 0x20000000;
constexpr quint32 kModPadDigits = 0x2000000;
constexpr quint32 kNoMapping = 0x1ffffff;
} // namespace

// 0x007e3c6e(806B)真身。五条结论与 KeyPad 表见头注。
QByteArray terminalEncodeKey(void *session, quint32 key, quint32 modifiers,
                             const QByteArray &text)
{
	auto *const base = static_cast<char *>(session);
	void *const host58 = base + 0x58;

	// ① 扩展编码优先(返回非空即终止)
	if (extendedEncoderEnabled(host58)) {
		const QByteArray out =
		    encodeExtended(*reinterpret_cast<void **>(base + 0xf8), key, modifiers, text);
		if (!out.isEmpty())
			return out;
	}

	// ② 数字键盘腿
	if ((modifiers & kModPadMode) != 0
	    && *reinterpret_cast<char *>(base + 0xf0) == '\0') {
		if (text.isEmpty() && (modifiers & kModPadDigits) != 0) {
			// KeyPad 表(11 项,显式映射,顺序非布局序)
			switch (key) {
			case 0x1000006: return QByteArrayLiteral("0");
			case 0x1000007: return QByteArrayLiteral(".");
			case 0x100000b: return QByteArrayLiteral("5");
			case 0x1000010: return QByteArrayLiteral("7");
			case 0x1000011: return QByteArrayLiteral("1");
			case 0x1000012: return QByteArrayLiteral("4");
			case 0x1000013: return QByteArrayLiteral("8");
			case 0x1000014: return QByteArrayLiteral("6");
			case 0x1000015: return QByteArrayLiteral("2");
			case 0x1000016: return QByteArrayLiteral("9");
			case 0x1000017: return QByteArrayLiteral("3");
			default: break;
			}
		}
		// 其余:清掉数字键盘模式位后继续走经典路径
		if ((modifiers & 0xc000000) != 0)
			modifiers &= ~kModPadMode;
	}

	// ③ 经典路径
	const quint32 composite = compositeId(key | modifiers);
	if (isBoundKey(session, key, modifiers)) {
		// 已绑定 → 表 B
		return lookupKeyTable(*reinterpret_cast<void **>(host58 + 0x10), composite);
	}

	// 未绑定 → 表 A
	QByteArray out = lookupKeyTable(*reinterpret_cast<void **>(host58 + 0x08), composite);
	if (out.isEmpty() && (modifiers & ~0x02000000u) == kModAlt) {
		const quint32 altKey =
		    altMappedKey(*reinterpret_cast<void **>(base + 0xf8), key, modifiers & 0x6000000);
		if (altKey != kNoMapping)
			out = lookupKeyTable(*reinterpret_cast<void **>(host58 + 0x08),
			                     compositeId(altKey | kModAlt));
	}
	return out;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
bool extendedEncoderEnabled(void *) { return false; }                    // 0x007e2c72 — cited
QByteArray encodeExtended(void *, quint32, quint32, const QByteArray &) { return QByteArray(); } // 0x007a2f5e — cited
quint32 compositeId(quint32 packed) { return packed; }                   // 0x00674cce — cited
bool isBoundKey(void *, quint32, quint32) { return false; }              // 0x007e3bee — cited
QByteArray lookupKeyTable(void *, quint32) { return QByteArray(); }      // 0x007e27a0 — cited
quint32 altMappedKey(void *, quint32, quint32) { return 0x1ffffff; }     // 0x007a2ce8 — cited
} // namespace
