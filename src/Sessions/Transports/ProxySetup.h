#pragma once

#include <QString>

// ProxySetup — 把"代理类型名"套到套接字上。
//
// 出处:0x008763ce(922B,自由函数,语料名 `net_applyProxyType`)。
//
// 实参:`(transport, typeName, flag, host, port, user, pass)`
//   `transport+0x30` = 目标 `QAbstractSocket`。
//
// 逐句:
//   ① 先造 **`QNetworkProxy(type=2)`** —— 2 = **`QNetworkProxy::NoProxy`**
//      (空 host、端口 0)。
//   ② **类型名只有三种被识别**(字面实读):
//        **"System"** → 取系统代理(`FUN_0076185e(qApp)`),
//                        完全覆盖 ① 的对象;
//        **"Http"**   → 3 = `HttpProxy`;
//        **"Socks5"** → 1 = `Socks5Proxy`;
//        其余(含 "None"/"Direct"/拼错) → 仍是 **2 = NoProxy**。
//      "Http"/"Socks5" 这两个才走参数腿(`FUN_0075d0ac(…kind, host, port,
//      user, pass, flag)` 造出代理对象)。
//   ③ **只有 type != 2 才 `socket->setProxy(proxy)`**
//      ⇒ 选 NoProxy 时**不调** setProxy,套接字保持原有代理设置
//        (不是"显式清空")。
//
// ⇒ 三条结论:
//   1. **名字匹配是精确 `QString::compare`(区分大小写)** ——
//      "http" / "socks5" / "SOCKS5" 都会落到 NoProxy。
//   2. **未知类型 == NoProxy == 不设置**,所以拼错类型名**不会报错**,
//      只会静默"没走代理"(与全线容错风格一致)。
//   3. `Socks5` 的映射是 `2 - (name=="Socks5")` 算出来的(→1),
//      `Http` 是常量 3,`其余` 留 2 —— 三者共用一个 `if (kind != 2)` 门。
//
// ⚠ cited:`FUN_0076185e`(系统代理)、`FUN_0075d0ac`(造代理对象)。

void applyProxyType(void *transport, const QString &typeName, bool flag, const QString &host,
                    quint16 port, const QString &user, const QString &password);
