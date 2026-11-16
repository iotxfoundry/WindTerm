// 出处:0x00725d66(1777B,sessionpage_title 真身)。

#include "Widgets/Settings/SessionPageTitle.h"

#include <QHash>

namespace {

// ── 通用节取值器(各有出处,本批只落调用面)──────────────────────────
QByteArray session_connectionTimeout(void *s);            // 0x00712ca8
QByteArray session_proxyWorkingDirectory(void *s);        // 0x0071b672
QByteArray terminal_eraseWithBackground(void *s);         // 0x007174b8
QByteArray terminal_bellFilePath(void *s);                // 0x00716582
QByteArray terminal_metaModifierKey(void *s);             // 0x007237ce
QByteArray session_logFilePath(void *s);                  // 0x00716a7e
QByteArray terminal_reverseScreenMode(void *s);           // 0x00720e70
QByteArray session_allowRemoteWriteClipboard(void *s);    // 0x00720926
QByteArray window_autoAdjustRowsAndColumns(void *s);      // 0x0071766a
QByteArray window_altScreen_wordSeparators(void *s);      // 0x0071831a
QByteArray modem_alwaysUseDownloadFolder(void *s);        // 0x00714626

// ── 类型相关取值器 ────────────────────────────────────────────────────
QByteArray session_description_7253(void *s, int strId);  // 0x0072532a
QByteArray session_description_7245(void *s);             // 0x007245b2
QByteArray session_description_724c(void *s);             // 0x00724c76
QByteArray session_description_7242(void *s);             // 0x007242de(特殊门)
QByteArray session_typeSection(void *s);                  // 0x0070ca70(thunk)
QByteArray ssh_authKeyboardInteractive(void *s);           // 0x00715d0e
QByteArray ssh_agentForwarding(void *s);                  // 0x0071908e
QByteArray ssh_ciphers(void *s);                          // 0x007108c6
QByteArray ssh_rekeyDataLimit(void *s);                   // 0x00710a42
QByteArray ssh_macHashes(void *s);                        // 0x00710d2e
QByteArray ssh_publicKeys(void *s);                       // 0x00710eaa
QByteArray ssh_x11Display(void *s);                       // 0x00719336
QByteArray sftp_preserveOriginalFolderModifyTimestamps(void *s); // 0x00715312
QByteArray serial_protocol(void *s);                      // 0x007232e8
QByteArray session_autoExecutionDelay(void *s);           // 0x0071c460

} // namespace

// 缓存表:语料是 session+0x108 的 QHash<QByteArray,QByteArray>(节点 16B)。
static QHash<QByteArray, QByteArray> &titleCache(void *session)
{
	return *reinterpret_cast<QHash<QByteArray, QByteArray> *>(
	    static_cast<char *>(session) + 0x108);
}

// 0x00725d66(1777B)真身。各级映射见头注表格。
QByteArray sessionPageTitle(void *session, int kind, const QString &section)
{
	// ① 键 = 节名 + 类型号(十进制,无分隔符)
	const QByteArray key = (section + QString::number(kind)).toUtf8();

	// ② 缓存命中直接返回
	QHash<QByteArray, QByteArray> &cache = titleCache(session);
	const auto hit = cache.constFind(key);
	if (hit != cache.constEnd())
		return hit.value();

	// ③ 通用节优先
	QByteArray value;
	if (section == QLatin1String("Connection"))
		value = session_connectionTimeout(session);
	else if (section == QLatin1String("Proxy"))
		value = session_proxyWorkingDirectory(session);
	else if (section == QLatin1String("Terminal"))
		value = terminal_eraseWithBackground(session);
	else if (section == QLatin1String("Bell"))
		value = terminal_bellFilePath(session);
	else if (section == QLatin1String("Keyboard"))
		value = terminal_metaModifierKey(session);
	else if (section == QLatin1String("Logging"))
		value = session_logFilePath(session);
	else if (section == QLatin1String("Mode"))
		value = terminal_reverseScreenMode(session);
	else if (section == QLatin1String("Security"))
		value = session_allowRemoteWriteClipboard(session);
	else if (section == QLatin1String("Window"))
		value = window_autoAdjustRowsAndColumns(session);
	else if (section == QLatin1String("Selection"))
		value = window_altScreen_wordSeparators(session);
	else if (section == QLatin1String("X/Y/Z Modem"))
		value = modem_alwaysUseDownloadFolder(session);
	else if (*reinterpret_cast<char *>(static_cast<char *>(session) + 0x30) == 0
	         || section != QLatin1String("Session")) {
		// ④ 类型相关节
		switch (kind) {
		case 0: // SSH
			if (section == QLatin1String("Session"))
				value = session_description_7253(session, 0x16);
			else if (section == QLatin1String("SSH"))
				value = session_typeSection(session);
			else if (section == QLatin1String("Authentication"))
				value = ssh_authKeyboardInteractive(session);
			else if (section == QLatin1String("Agent"))
				value = ssh_agentForwarding(session);
			else if (section == QLatin1String("Ciphers"))
				value = ssh_ciphers(session);
			else if (section == QLatin1String("Key Exchange"))
				value = ssh_rekeyDataLimit(session);
			else if (section == QLatin1String("MAC Hashes"))
				value = ssh_macHashes(session);
			else if (section == QLatin1String("Public Keys"))
				value = ssh_publicKeys(session);
			else if (section == QLatin1String("X11"))
				value = ssh_x11Display(session);
			else if (section == QLatin1String("SFTP"))
				value = sftp_preserveOriginalFolderModifyTimestamps(session);
			break;
		case 1: // Telnet
			if (section == QLatin1String("Session"))
				value = session_description_7253(session, 0x17);
			else if (section == QLatin1String("Telnet"))
				value = session_typeSection(session);
			break;
		case 2: // Tcp
			if (section == QLatin1String("Session"))
				value = session_description_7253(session, 0x2a);
			else if (section == QLatin1String("Tcp"))
				value = session_typeSection(session);
			break;
		case 3: // Serial
			if (section == QLatin1String("Session"))
				value = session_description_7245(session);
			else if (section == QLatin1String("Serial"))
				value = session_typeSection(session);
			else if (section == QLatin1String("Protocol"))
				value = serial_protocol(session);
			break;
		case 4: // Shell
			if (section == QLatin1String("Session"))
				value = session_description_724c(session);
			else if (section == QLatin1String("Shell"))
				value = session_typeSection(session);
			else if (section == QLatin1String("Process"))
				value = session_autoExecutionDelay(session);
			break;
		default:
			break; // 语料:default → 空值
		}
	} else {
		// +0x30 置位且节名 == "Session" → 另一个描述器
		value = session_description_7242(session);
	}

	// ⑤ 回填缓存(语料尾调 iconCache_lookupEntry3 = QHash insert2)后返回
	cache.insert(key, value);
	return value;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QByteArray session_connectionTimeout(void *) { return QByteArray(); }        // 0x00712ca8 — cited
QByteArray session_proxyWorkingDirectory(void *) { return QByteArray(); }    // 0x0071b672 — cited
QByteArray terminal_eraseWithBackground(void *) { return QByteArray(); }     // 0x007174b8 — cited
QByteArray terminal_bellFilePath(void *) { return QByteArray(); }            // 0x00716582 — cited
QByteArray terminal_metaModifierKey(void *) { return QByteArray(); }         // 0x007237ce — cited
QByteArray session_logFilePath(void *) { return QByteArray(); }              // 0x00716a7e — cited
QByteArray terminal_reverseScreenMode(void *) { return QByteArray(); }       // 0x00720e70 — cited
QByteArray session_allowRemoteWriteClipboard(void *) { return QByteArray(); } // 0x00720926 — cited
QByteArray window_autoAdjustRowsAndColumns(void *) { return QByteArray(); }  // 0x0071766a — cited
QByteArray window_altScreen_wordSeparators(void *) { return QByteArray(); }  // 0x0071831a — cited
QByteArray modem_alwaysUseDownloadFolder(void *) { return QByteArray(); }    // 0x00714626 — cited
QByteArray session_description_7253(void *, int) { return QByteArray(); }    // 0x0072532a — cited
QByteArray session_description_7245(void *) { return QByteArray(); }         // 0x007245b2 — cited
QByteArray session_description_724c(void *) { return QByteArray(); }         // 0x00724c76 — cited
QByteArray session_description_7242(void *) { return QByteArray(); }         // 0x007242de — cited
QByteArray session_typeSection(void *) { return QByteArray(); }              // 0x0070ca70 — cited
QByteArray ssh_authKeyboardInteractive(void *) { return QByteArray(); }      // 0x00715d0e — cited
QByteArray ssh_agentForwarding(void *) { return QByteArray(); }              // 0x0071908e — cited
QByteArray ssh_ciphers(void *) { return QByteArray(); }                      // 0x007108c6 — cited
QByteArray ssh_rekeyDataLimit(void *) { return QByteArray(); }               // 0x00710a42 — cited
QByteArray ssh_macHashes(void *) { return QByteArray(); }                    // 0x00710d2e — cited
QByteArray ssh_publicKeys(void *) { return QByteArray(); }                   // 0x00710eaa — cited
QByteArray ssh_x11Display(void *) { return QByteArray(); }                   // 0x00719336 — cited
QByteArray sftp_preserveOriginalFolderModifyTimestamps(void *) { return QByteArray(); } // cited
QByteArray serial_protocol(void *) { return QByteArray(); }                  // 0x007232e8 — cited
QByteArray session_autoExecutionDelay(void *) { return QByteArray(); }       // 0x0071c460 — cited
} // namespace
