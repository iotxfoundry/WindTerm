#pragma once

#include <QString>

class QObject;

// X11Display — `DISPLAY` 解析 + X11 传输套接字建立(X11 forwarding 的入口)。
//
// 出处(三个自由函数,本批真身):
//   0x005f0b16(1941B)`x11_parseDisplay`  —— 解析 DISPLAY,选本地/远程连通路
//   0x005f0a68( 152B)                  —— 本地腿:`QLocalSocket` 连 unix 套接字
//   0x005f08ea( 116B)                  —— 远程腿:`QTcpSocket` 连 host:port
//
// ── 0x005f0b16(1941B)逐句 ──
//   **display 为空** ⇒ `display = QProcessEnvironment::systemEnvironment()
//                              .value("DISPLAY")`(字面 "DISPLAY" 实读)
//   取 `<最后一个 ':' 之后>` → `toInt()` = **显示号**
//   本地腿:socket 路径 = `QString("/tmp/.X11-unix/X%1").arg(显示号)`
//          (字面 `/tmp/.X11-unix/X%1` 实读,长度 0x12 = 18 ✓)
//
//   **display 非空** ⇒ 用正则解析(整串字面,长度 0x2c = 44):
//     `(?<host>.*?):(?<port>\d+)(\.(?<screen>\d+))?`
//     · 不匹配 → 端口置 **6000**、显示号 = -1
//     · 匹配   → host = captured("host")
//                port = captured("port").toUShort() **+ 6000**
//                screen = captured("screen").toUShort(&ok);
//                         显示号 = ok ? screen : -1
//   ⇒ **6000 是 X11 的 TCP 基端口**(6000 + display),硬编码在两条腿上。
//
//   然后判"是不是本机":
//     `display.startsWith("unix:")` || `display.startsWith(":")`
//     || `host.isEmpty()`            ⇒ 本机
//     否则 `host == "localhost"` 或 `QHostAddress(host).isLoopback()` ⇒ 本机
//   · 本机 + 显示号有效 → 本地腿(unix 套接字)
//   · 本机 + 显示号 -1  → **回到"读 $DISPLAY 再取号"那条腿**
//   · 非本机且 host 非空且 port != 0 → 远程腿(host, port)
//   · 其余 → **什么都不做**(函数直接返回)
//
// ── 两条腿 ──
//   本地:0x005f0a68 `s = new QLocalSocket(parent)`(对象 0x10 字节),
//         `FUN_005f0652(parent, &tmp, callbackData, s)`(挂接),
//         `s->connectToServer(path, 3)` —— 3 = `QIODevice::ReadWrite`
//   远程:0x005f08ea `s = new QTcpSocket(parent)`(同样 0x10 字节),
//         同一挂接腿,再经 **vtable +0xe8** 调
//         `connectToHost(host, port, 3, 2)`
//         —— 3 = ReadWrite,2 = `QAbstractSocket::AnyIPProtocol`
//
// ⇒ 三条结论:
//   1. **本地与远程走完全不同的套接字类**(QLocalSocket vs QTcpSocket),
//      但两者都是 0x10 字节、都以 parent 为父 —— 装配时以父对象生命周期管理。
//   2. `6000` 只在**有正则匹配**时加上;`unix:` / 纯 `:N` 形式**不加**
//      (走的是 unix 套接字腿,不经 TCP)。
//   3. **`display` 为空是合法输入**(读 $DISPLAY),而 `$DISPLAY` 也空时
//      `toInt()` 得 0 → 仍按 X0 连 —— 原版没有"DISPLAY 缺失"的错误分支。
//
// ⚠ 两处 cited:
//   · `FUN_005f0652`(挂接腿)未转写 —— 它把 socket 与 callbackData 绑定,
//     语义(a 表/信号接线)待解;
//   · `param_2` 是回调数据指针,类型未知,故用 `void *callbackData`。
void x11OpenDisplay(QObject *parent, void *callbackData, const QString &display);
