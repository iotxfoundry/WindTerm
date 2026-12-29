#include "Sessions/Commanders/TerminalSender.h"

#include <QMetaMethod>

#include "Widgets/Views/TextEdit.h"

TerminalSender::TerminalSender(QObject *parent)
	: QThread(parent)
{
	// 语料序:QThread(parent) → 写 TerminalSender_vtable → +0x10/+0x18
	// QByteArray shared_null → +0x20 QList shared_null → +0x28 QMap
	// shared_null → +0x30 字节 = 0 → +0x34 = 0。成员默认即等价。
}

// 007b9479–007b8f1e:五次 m_params 查表。语料序:text → count → interval →
// mode → unit;每键 = qmap_detach_copy_nodes + qmap_lower_bound_find,未命中
// 插入默认 null QVariant(QMap::operator[] 惯用法,00914 系查表块同形)。
TerminalSender::SendParams TerminalSender::readParams()
{
	SendParams p;
	// 007b8ce0–007b968c:m_params["text"] → TextEdit*。Qt5 内联的
	// value<T*>() 惯用法:userType → QMetaType::typeFlags & 8 == 0 时动态注册
	// "<className>*" 元类型(registerNormalizedType,FUN_00738f0c/FUN_00738f0d,
	// 类型 id 缓存 DAT_011c1cb8)→ constData/convert → QMetaObject::cast
	// (实参 &0x011973e0 = TextEdit staticMetaObject)。
	p.target = m_params[QLatin1String("text")].value<TextEdit *>();
	p.count = m_params[QLatin1String("count")].toInt();          // 007b8d73–007b8d77
	p.interval = m_params[QLatin1String("interval")].toDouble(); // 007b8dde–007b8de2
	p.mode = m_params[QLatin1String("mode")].toInt();            // 007b8e4b–007b8e4f
	p.unit = m_params[QLatin1String("unit")].toInt();            // 007b8eb4–007b8eb8
	return p;
}

// 007b8f62–007b9290(mode==0 发送单元)。行模式源 = m_lines(+0x20,operator[]
// detach 后取第 index 行,007b8f83 区);字模式源 = m_text(+0x18 QString,含
// UTF-16 代理对拼合:高代理后跟低代理 → 两字符合并为一个单元发送,且 sent
// 额外 +1(007b932c 区),进度按两单元计)。轮尾回绕:越界 → repeats-- 且
// index 归零(LAB_007b928f)。原样保留:高代理后若非低代理,直接 index=i+1、
// 不做越界复查(语料无该分支检查,下次迭代自纠)。
QString TerminalSender::nextTextUnit(int unit, long &index, int &repeats, int &sent)
{
	const long i = index;
	int next = int(i) + 1; // local_74
	QString unitText;
	if (unit == 1) {
		// 007b8f83 区:m_lines[i](qlist_qvariant_detach_copy + QString::operator=)
		unitText = m_lines[int(i)];
		if (next >= m_lines.size()) {
			repeats--; // LAB_007b928f
			index = 0;
		} else {
			index = next;
		}
		return unitText;
	}
	// 007b8fba 区:m_text[i](detach + 界内读,越界读 0)
	const int size = m_text.size();
	QChar ch;
	if (i < size)
		ch = m_text[int(i)];
	unitText = ch; // QString::operator=(QChar)
	// 007b9006 区:代理对判定(掩码 0xfc00)
	if ((ch.unicode() & 0xfc00) == 0xd800) {
		if (size <= i + 1) {
			repeats--; // LAB_007b928f
			index = 0;
		} else {
			const QChar low = m_text[int(i + 1)]; // 007b91e6 区:detach + 读下一位
			if ((low.unicode() & 0xfc00) == 0xdc00) {
				unitText.append(low);
				sent++; // 007b932c:iVar15++,代理对计 2 单元
				next = int(i) + 2;
				if (size <= next) { // LAB_007b9009(uVar14 复读 size)
					repeats--;
					index = 0;
				} else {
					index = next;
				}
			} else {
				index = next; // 高代理+非低代理:原样直落,无越界复查
			}
		}
	} else {
		if (size <= next) { // LAB_007b9009
			repeats--;
			index = 0;
		} else {
			index = next;
		}
	}
	return unitText;
}

// 007b9140–007b9201(mode==1 发送单元)。unit==1 = 每拍发整个 +0x10 缓冲并
// repeats--(007b9168 区 QByteArray::operator=);unit==0 = 单字节切片
// (007b9191 区 detach + 界内读,越界读 '\0'),轮尾回绕同 nextTextUnit。
QByteArray TerminalSender::nextHexUnit(int unit, long &index, int &repeats)
{
	QByteArray unitBytes;
	if (unit == 1) {
		unitBytes = m_hex;
		repeats--;
		return unitBytes;
	}
	const long i = index;
	char b = '\0';
	if (i < m_hex.size())
		b = m_hex[int(i)];
	unitBytes = QByteArray(1, b); // 007b91e0 区:QByteArray(1, ch) 后换入
	if (i + 1 < m_hex.size()) {
		index = i + 1;
	} else {
		repeats--; // LAB_007b928f
		index = 0;
	}
	return unitBytes;
}

// run 007b8c48(4210B)真身 —— 发送主循环。分面:
//   头部   007b95a4/007b955d  guard 静态缓存两写信号的 QMetaMethod;
//   参数面 007b9479–007b8f1e(→ readParams);
//   总量面 007b8ec7–007b9016(count×单元数 → total/perRepeat);
//   循环体 007b8f39–007b9134(中止/计数门 → 单元发送 → 进度上报 → 连接检查
//          → 节拍 msleep → 窗口复位);
//   单元面 007b8f62–007b9290(→ nextTextUnit)、007b9140–007b9201(→ nextHexUnit)。
void TerminalSender::run()
{
	// 007b95a4–007b95a8 / 007b955d–007b9561:__cxa_guard(DAT_011c1f00/DAT_011c1ee0)
	// = QMetaMethod::fromSignalImpl(&staticMetaObject,发射器 00914c82/00914c58),
	// 缓存于 DAT_011c1f10/DAT_011c1ef0;Qt5 QMetaMethod::fromSignal 的展开形态。
	static const QMetaMethod mmWriteText = QMetaMethod::fromSignal(&TerminalSender::writeText);
	static const QMetaMethod mmWriteHex = QMetaMethod::fromSignal(&TerminalSender::writeHex);

	const SendParams p = readParams();

	// 007b8ec7 区:count==0 → 0x7fffffff(无限轮);负数 → 下方 0 < repeats
	// 不成立,整段不跑(原样)。
	int repeats = 0x7fffffff;
	if (p.count != 0)
		repeats = p.count;
	// 007b8ee6–007b9016:perRepeat(local_78)/ total(local_94 = count×
	// perRepeat;count==0 时 total=0,进度 maximum 报 0,原样保留)。
	long perRepeat;
	long total;
	if (p.mode == 0 && p.unit == 1) { // 文本×行:行数取 +0x20(d.end-d.begin,007b8ee6 区)
		perRepeat = m_lines.size();
		total = p.count * perRepeat;
	} else if (p.mode == 0 && p.unit == 0) { // 文本×字:字符数取 +0x18(007b90ee)
		perRepeat = m_text.size();
		total = p.count * perRepeat;
	} else if (p.mode == 1 && p.unit == 0) { // hex×字节:字节数取 +0x10
		perRepeat = m_hex.size();
		total = p.count * perRepeat;
	} else { // 其余组合(含 hex×行):perRepeat=1,total=count
		perRepeat = 1;
		total = p.count;
	}

	long index = 0;                // lVar9:轮内位置
	int sent = 0;                  // iVar15:已发单元数(进度 value)
	double remaining = p.interval; // local_a8:间隔窗口余量

	// 007b8f12:0 < repeats 才进循环。
	if (repeats > 0) {
		// 007b8f39:while(!+0x30);+0x30 非 0 → 主循环结束。
		while (m_stop == 0) {
			// 007b8f52 区:+0x34 < 1(无已连接写目标)→ 退出。
			if (m_connCount < 1)
				break;
			// 007b8f62:remaining == interval → 窗口首拍,发一个单元。
			if (p.interval == remaining) {
				if (p.mode == 0) {
					// 007b8fba–007b9290 → FUN_00914c82(emit writeText)
					emit writeText(nextTextUnit(p.unit, index, repeats, sent));
				} else if (p.mode == 1) {
					// 007b9191–007b9211 → FUN_00914c58(emit writeHex)
					emit writeHex(nextHexUnit(p.unit, index, repeats));
				}
				// 007b905e:emit progress。寄存器序 rsi=目标(r15 栈 0x20(%rsp))、
				// edx=++iVar15(value)、ecx=local_94(maximum)、r8d=旧值/perRepeat(count)。
				const long before = sent++;
				emit progress(p.target, sent, total, before / perRepeat);
			}
			// 007b9063–007b9249:mode 0 → je 007b9105(lea DAT_011c1f10);
			// mode 1 → je 007b9249(lea DAT_011c1ef0);各查 isSignalConnected。
			// 无监听 → 补发一次 progress(max,max)后直接返回(007b911c–007b9134,
			// 寄存器序同上:value=maximum=total)。
			if (p.mode == 0 || p.mode == 1) {
				if (!isSignalConnected(p.mode == 0 ? mmWriteText : mmWriteHex)) {
					emit progress(p.target, total, total, sent / perRepeat);
					return;
				}
			}
			// 一轮发满 → 收尾。
			if (repeats == 0)
				break;
			// 007b9298 区节拍:unit==1 → msleep(100)/余量 -0.1(间隔按秒);
			// 其余 → msleep(20)/余量 -20.0(间隔按毫秒)。两制混用原样保留。
			if (p.unit == 1) {
				msleep(100);
				remaining -= 0.1;
			} else {
				msleep(20);
				remaining -= 20.0;
			}
			// 窗口未耗尽 → 回 007b8f39(重查 +0x30)。
			if (remaining > 0.0)
				continue;
			remaining = p.interval;
			// 007b9288 区:窗口复位后再查 +0x30。
			if (m_stop != 0)
				break;
		}
	}
}

// qstring_unescape 007b8726(1297B)真身 —— 转义序列展开。逐字符扫描,
// 把 "\X" 替换为控制/十六进制字符;每次替换 n 字符 → 1 字符,len(uVar11)
// 随之 --。遍历条件 i+1 < len(LAB_007b8763/007b876c);尾随单个反斜杠 →
// 整体收尾(007b8770 区 break)。唯一调用方 = FUN_007b9d5e(007ba783,行模式
// 逐行调用后追加 '\r')。签名 sret + 值参数:按值传入、原地 replace、NRVO 返回。
QString qstring_unescape(QString text)
{
	int len = text.size();
	for (int i = 0; i + 1 < len; ++i) {
		if (text[i] != QLatin1Char('\\')) // 007b8763 区:非反斜杠继续
			continue;
		const ushort c = text[i + 1].unicode(); // 007b8770 区:operator[] 再 detach
		int n = 2;
		uint ch = 0;
		bool replace = true;
		switch (c) {
		case '0': // 0x30:"\0" → NUL 字符(非空串,原样)
			ch = 0;
			break;
		case '\\': // 0x5c:"\\" → "\"
			ch = c;
			break;
		case 'a': // 0x61 → BEL
			ch = 7;
			break;
		case 'b': // 0x62 → BS
			ch = 8;
			break;
		case 'f': // 0x66 → FF
			ch = 12;
			break;
		case 'n': // 0x6e → LF
			ch = 10;
			break;
		case 'r': // 0x72 → CR
			ch = 13;
			break;
		case 't': // 0x74 → TAB
			ch = 9;
			break;
		case 'v': // 0x76 → VT
			ch = 11;
			break;
		case 'c': { // 0x63:\cX / \c-X → Ctrl(toUpper-0x40,007b8a09–007b8a59 区)
			replace = false;
			if (i + 2 < len) {
				ushort x = text[i + 2].unicode();
				if (x == '-') {
					if (i + 3 >= len)
						break; // "\c-" 尾随 → LAB_007b876c 原样跳过
					x = text[i + 3].unicode();
					n = 4;
				}
				if (x > 0x7f)
					break; // 007b8a29 区:非 ASCII → 原样跳过
				ch = uint(QChar::toUpper(x) - 0x40);
				if (ch > 0x1f)
					break; // 007b8a59 区:越出控制区(ushort 回绕)→ 原样跳过
				replace = true;
			}
			break;
		}
		case 'm': { // 0x6d:\mX / \m-X → Meta(|0x80,007b8aba 区)
			replace = false;
			if (i + 2 < len) {
				ushort x = text[i + 2].unicode();
				if (x == '-') {
					if (i + 3 >= len)
						break; // "\m-" 尾随 → 原样跳过
					x = text[i + 3].unicode();
					n = 4;
				}
				if (x > 0x7f)
					break; // 非 ASCII → 原样跳过
				ch = x | 0x80;
				replace = true;
			}
			break;
		}
		case 'u': { // 0x75:\uXXXX(mid(i+2,4) 基 16,007b887a–007b88f2 区)
			replace = false;
			if (i + 6 <= len) {
				bool ok = false;
				const ushort v = text.mid(i + 2, 4).toUShort(&ok, 16); // 007b88e0/007b88f2
				if (ok && short(v) != -3) { // 007b899c:v == 0xFFFD → 原样跳过(原样)
					ch = v;
					n = 6;
					replace = true;
				}
			}
			break;
		}
		case 'x': { // 0x78:\xNN(mid(i+2,2) 基 16,007b8940–007b896b 区)
			replace = false;
			if (i + 4 <= len) {
				bool ok = false;
				const ushort v = text.mid(i + 2, 2).toUShort(&ok, 16); // 007b896b
				if (ok && short(v) != -3) { // 007b899c 共用:0xFFFD → 原样跳过(原样)
					ch = v;
					n = 4;
					replace = true;
				}
			}
			break;
		}
		default: // switchD_007b887a_caseD_31:未知转义 → 原样跳过
			replace = false;
			break;
		}
		if (replace) {
			text.replace(i, n, QChar(ch)); // 007b8a68 区:QString::replace(pos, n, QChar)
			len--;                         // uVar11--
		}
	}
	return text;
}
