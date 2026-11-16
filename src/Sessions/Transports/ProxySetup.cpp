// 出处:0x008763ce(922B,net_applyProxyType 真身)。

#include "Sessions/Transports/ProxySetup.h"

#include <QAbstractSocket>
#include <QNetworkProxy>

namespace {
QNetworkProxy systemProxy();                                  // 0x0076185e — cited
QNetworkProxy makeProxy(int kind, const QString &host, quint16 port, const QString &user,
                        const QString &pass, bool flag);       // 0x0075d0ac — cited
} // namespace

// 0x008763ce(922B)真身。三种类型名与"不设置"门见头注。
void applyProxyType(void *transport, const QString &typeName, bool flag, const QString &host,
                    quint16 port, const QString &user, const QString &password)
{
	// ① 默认 NoProxy(2)
	QNetworkProxy proxy(QNetworkProxy::NoProxy, QString(), 0, QString(), QString());

	int kind = QNetworkProxy::NoProxy; // 2
	if (typeName == QLatin1String("System")) {
		proxy = systemProxy(); // ② 系统代理,整个覆盖
	} else {
		if (typeName == QLatin1String("Http"))
			kind = QNetworkProxy::HttpProxy; // 3
		else if (typeName == QLatin1String("Socks5"))
			kind = QNetworkProxy::Socks5Proxy; // 1(语料 2−(name=="Socks5"))
		if (kind != QNetworkProxy::NoProxy)
			proxy = makeProxy(kind, host, port, user, password, flag);
	}

	// ③ 只有非 NoProxy 才设置(选 NoProxy = 不动原有设置)
	if (proxy.type() != QNetworkProxy::NoProxy) {
		auto *const socket = *reinterpret_cast<QAbstractSocket **>(
		    static_cast<char *>(transport) + 0x30);
		socket->setProxy(proxy); // QAbstractSocket::setProxy
	}
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QNetworkProxy systemProxy() { return QNetworkProxy(QNetworkProxy::NoProxy); } // 0x0076185e — cited
QNetworkProxy makeProxy(int, const QString &, quint16, const QString &, const QString &, bool)
{
	return QNetworkProxy(QNetworkProxy::NoProxy); // 0x0075d0ac — cited
}
} // namespace
