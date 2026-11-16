#pragma once

#include <QString>
#include <QStringList>

// LocaleCharset — 从系统 locale 推导可用字符集名。
//
// 出处(两个自由函数,真身):
//   0x00762abc(321B)`localeCharsetCandidates()` —— 枚举系统字符集
//   0x00762c2e(999B)`process_localeCharset()`   —— 把 LANG 解析成候选名
//
// ── 0x00762abc(321B)字符集枚举 ──
//   起一个 `QProcess`:
//     p.start("locale", {"-a"}, 3);        ← 字面 "-a" / "locale" 实读
//     p.waitForFinished();
//     out = p.readAllStandardOutput();
//   然后 `QString::split(sep=**10 = '\n'**, 1, 1)`
//     ⇒ **按换行切、SkipEmptyParts(1)、CaseSensitive(1)**
//   返回这个列表 —— 即 `locale -a` 的每一行,如 `zh_CN.utf8` / `C` / `POSIX`。
//
// ── 0x00762c2e(999B)字符集解析 ──
//   env   = QProcessEnvironment::systemEnvironment()
//   lang  = env.value("LANG")                 ← 字面 "LANG" 实读
//   loc   = QLocale::system().name()          ← 如 "zh_CN"
//   cands = localeCharsetCandidates()
//   if (!input.startsWith(loc)):              ← 已经以区域名开头就**不再处理**
//       suffixes = { ".utf-8", ".utf8", "" }  ← 三个后缀,字面实读
//       for cand in cands:                    ← 顺序:先 cand 后 suffix? 见下
//           if (QString("%1%2").arg(cand, suffix) == input)
//               input = cand; goto done;      ← **返回的是裸名(去掉后缀)**
//   done: return input
//
// ⇒ 三条结论:
//   1. **字符集名的权威来源是 `locale -a`**,不是内置表。这台机器上装了什么
//      字符集,程序就认什么 —— 所以 WindTerm 在精简容器里可能只认到 `C`。
//   2. `.utf-8` / `.utf8` / 空串 三个后缀是**等价写法**,原版把三种都试一遍。
//   3. 解析结果是**裸名**(去掉后缀):输入 `zh_CN.UTF-8` 会返回 `zh_CN.utf8`
//      这类候选名本身,而不是保留输入的写法。
//
// ⚠ 两个细节未逐条确认,已标 cited:
//   · 后缀与候选的嵌套顺序(语料两层循环,内层变量在外层声明,顺序需回 asm);
//   · `QProcess::start` 的第三个实参 3 —— 是 `QIODevice::OpenMode` 位组合,
//     按字面保留不映射枚举名。

QStringList localeCharsetCandidates();          // 0x00762abc
QString processLocaleCharset(const QString &langOrCharset); // 0x00762c2e
