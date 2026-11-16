#pragma once

#include <QString>
#include <QVariant>

// ConfigGuardedValue — 配置取值(带**自适应自旋锁** + `.text.` 前缀回落)。
//
// 出处:0x005d937e(865B,自由函数,语料名 `config_getValueGuarded`)。
//
// 实参:`(out, cfg, key, defaultValue, a5, a6)`
//   `cfg+0x20` = 锁标志字节;`cfg+0x50` = 存储对象(为空则**整段跳过**,直接给默认值)。
//
// ── ① 自适应三段自旋锁(逐条实读)──
//   尝试:把 `cfg+0x20` 从 0 置 1;若原值已是 1(被占),按**重试次数**分三档退让:
//     次数 2..15   → `sched_yield()`                  (让出时间片)
//     次数 16..31  → `nanosleep(100 ns)`
//     次数 ≥32     → `nanosleep(10 000 ns = 10 µs)` 然后继续重试(无上限)
//   两种 nanosleep 都对 **EINTR(=4)** 重试。
//   ⇒ **先纯 yield,再短睡,再长睡**;不是一次性 mutex,也没有超时放弃。
//
// ── ② 取值 + `.text.` 回落 ──
//   `v = lookup(cfg+0x50, key, …, a5, a6)`(0x00a7fe9a)
//   **若 v 无效**(`(type & 0x3fffffff) == 0`)且 **key 里含字面 ".text."**:
//       去掉 `^\w+\.(?=text\.)`(即"紧邻 `text.` 之前的 `单词.`")后再查一次,
//       用第二次的结果覆盖 v。
//   ⇒ 于是 `terminal.text.color` 取不到时,**会自动再试 `text.color`** ——
//     这就是"文本类配置有全局默认"的实现方式。
//   最后 `cfg+0x20 = 0` 解锁。
//
// ── ③ 出参 ──
//   `v` 有效 → 返回 v;无效 → 返回 **defaultValue**(不是空 QVariant)。
//
// ⇒ 四条可复用结论:
//   1. **`.text.` 前缀回落只回落"第一段"**(正则 `^\w+\.(?=text\.)`),
//      即 `<任意一段>.text.x` → `text.x`;`a.b.text.x` **不会**被处理
//      (正则要求 `\w+\.` 紧贴 `text.`)。
//   2. 回落后**不再校验**第二次是否有效,直接选用(仍无效则整体走默认值)。
//   3. 锁是**标志字节**(`+0x20`),不是 `std::mutex`;同一对象重入会**自旋等待**,
//      不存在可重入设计。
//   4. 存储为空(`cfg+0x50 == 0`)时**连锁都不加**,直接给默认值 ——
//      未装配配置时调用是安全的。
//
// ⚠ cited:`0x00a7fe9a`(实际查值,含 a5/a6 两个语义未定的实参)。
//   `cfg+0x50` 的存储类型未复原(从行为看是 QSettings 一类)。

QVariant configValueGuarded(void *cfg, const QString &key, const QVariant &defaultValue,
                            quintptr a5, quintptr a6);

// ── 同族的第二条:0x00806bd2(265B)`config_readGuarded` ──
// 与 0x005d937e **同一套自适应锁**,但:
//   · 锁字节在 **`+0xb8`**、存储对象在 **`+0xd0`**(另一组偏移 ⇒ 另一个类);
//   · **只读一次,没有 `.text.` 回落**;
//   · 出参直接是查到的 QVariant(**不套默认值** —— 查不到返回的就是空 QVariant)。
// 锁的退让节奏与前者**逐条相同**(yield×15 → 100ns×16 → 10µs 无限重试,EINTR 重试)。
// ⇒ 说明这套"标志字节 + 三段退让"是本仓**通用惯用法**,不是某一处的特例。
QVariant configReadGuarded(void *holder, const QString &key);

// ── 同族的第三条:0x007d578a(152B)`cfg_toByteArray` ──
// `QByteArray(key)` → 查 QVariant → **有效才**走 `+0x10` 的虚表 +0x90
// 回调 `(payload, keyQByteArray, value)`。查不到就什么都不做(静默)。
// ⇒ 与 `config_getValueGuarded` 的"给默认值"不同,这条腿是**通知式**:
//   键存在才广播,不存在不报错。
void cfgNotifyByteArray(void *cfg, const char *key);
