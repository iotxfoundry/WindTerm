// 出处:0x005f0b16 / 0x005f0a68 / 0x005f08ea(三个自由函数真身)。

#include "Sessions/Transports/X11Display.h"

#include <QHostAddress>
#include <QLocalSocket>
#include <QProcessEnvironment>
#include <QRegularExpression>
#include <QTcpSocket>

namespace {

// 0x005f0652:把 socket 与 callbackData 绑定(未转写,cited)
void attachSocket(QObject *, void *, QObject *) { } // 0x005f0652 — cited

// 0x005f0a68(152B)真身:本地腿 —— unix 套接字。
void connectLocal(QObject *parent, void *callbackData, const QString &socketPath)
{
	auto *socket = new QLocalSocket(parent); // 语料 operator_new(0x10)
	attachSocket(parent, callbackData, socket);
	socket->connectToServer(socketPath, QIODevice::ReadWrite); // 3 = ReadWrite
}

// 0x005f08ea(116B)真身:远程腿 —— TCP。
void connectRemote(QObject *parent, void *callbackData, const QString &host, quint16 port)
{
	auto *socket = new QTcpSocket(parent); // 语料 operator_new(0x10)
	attachSocket(parent, callbackData, socket);
	socket->connectToHost(host, port, QIODevice::ReadWrite,
	                      QAbstractSocket::AnyIPProtocol); // 语料 (3, 2)
}

} // namespace

// 0x005f0b16(1941B)真身。逐句见头注。
void x11OpenDisplay(QObject *parent, void *callbackData, const QString &displayIn)
{
	QString display = displayIn;

	// 空输入 → 读 $DISPLAY;取最后一个 ':' 之后的整数作显示号
	auto displayNumberFromString = [](const QString &s) {
		return s.right(s.size() - s.lastIndexOf(QLatin1Char(':')) - 1).toInt();
	};

	if (!display.isEmpty()) {
		static const QRegularExpression re(QStringLiteral(
		    "(?<host>.*?):(?<port>\\d+)(\\.(?<screen>\\d+))?"));
		const QRegularExpressionMatch m = re.match(display);
		QString host;
		quint16 port = 0;
		int number = -1; // 语料 0xffffffff
		if (!m.hasMatch()) {
			port = 6000; // 无匹配 → 基端口
		} else {
			host = m.captured(QStringLiteral("host"));
			port = m.captured(QStringLiteral("port")).toUShort();
			bool ok = false;
			const quint16 screen = m.captured(QStringLiteral("screen")).toUShort(&ok);
			number = ok ? screen : -1;
			port = static_cast<quint16>(port + 6000); // 6000 + display
		}

		// 本机判定
		const bool local = display.startsWith(QLatin1String("unix:"))
		                   || display.startsWith(QLatin1String(":"))
		                   || host.isEmpty()
		                   || host == QLatin1String("localhost")
		                   || QHostAddress(host).isLoopback();
		if (local) {
			if (number == -1) {
				// 显示号无效 → 回落到 $DISPLAY 那条腿
				display = QProcessEnvironment::systemEnvironment().value(
				    QStringLiteral("DISPLAY"));
				connectLocal(parent, callbackData,
				             QStringLiteral("/tmp/.X11-unix/X%1")
				                 .arg(displayNumberFromString(display)));
				return;
			}
			connectLocal(parent, callbackData,
			             QStringLiteral("/tmp/.X11-unix/X%1").arg(number));
			return;
		}
		if (!host.isEmpty() && port != 0) {
			connectRemote(parent, callbackData, host, port);
			return;
		}
		return; // 语料:其余情形什么都不做
	}

	// display 为空
	display = QProcessEnvironment::systemEnvironment().value(QStringLiteral("DISPLAY"));
	connectLocal(parent, callbackData,
	             QStringLiteral("/tmp/.X11-unix/X%1").arg(displayNumberFromString(display)));
}
