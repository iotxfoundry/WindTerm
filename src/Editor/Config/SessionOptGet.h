#pragma once

#include <QString>
#include <QVariant>

// SessionOptGet — 会话选项取值,但**只对 `text.` 前缀的键生效**。
//
// 出处:0x005b56b6(455B,自由函数,语料名 `session_optGet`)。
//
// 逐句:`(session, key, defaultValue)` → QVariant
//   ① 出参先置**无效 QVariant**;
//   ② **门:`key.startsWith("text.")`**(前缀字面 `"text."` 从 asm 实读,
//      `lea 0xc8b3cb`)—— **不满足就直接返回空值**,一个字段都不读;
//   ③ 满足时:
//        `name = FUN_005b3e96()`(**无入参,返回一个常量名**;`"text."` 之后
//          紧邻的 .rodata 是 `"kit"`,该常量**疑似 `"kit"`**);
//        `key = FUN_00760b2c(qApp, name, key)`(**键重写**);
//        `global_setting_get(&v, qApp, key, defaultValue)`;
//        出参 = `v`。
//
// ⇒ 五条可复用结论:
//   1. **这是一个"过滤式"取值器**:非 `text.` 开头的键**根本不会被它处理**,
//      返回的是**空 QVariant** 而不是默认值 —— 调用方必须自己接默认值。
//      与 `config_getValueGuarded`(总给默认值)**行为不同**。
//   2. `text.*` 是**文本/字体类选项**的统一前缀,与 `AnsiColorName` 的 `.ansi` 同一思路:
//      WindTerm 用**前缀**划分"这一类键由谁处理"。
//   3. **键会先被重写**再查全局设置 ⇒ 配置里写的键与内部查的键**不一定同串**;
//      查不到时不要以为"键不存在",可能是重写后不存在。
//   4. 常量名疑似 `"kit"` ⇒ `text.*` 可能被重写成 `kit.*` 一类的**作用域键**。
//   5. 前缀匹配是 **QByteArray::startsWith(const char*)**,即**区分大小写**。
//
// ⚠ cited:0x005b3e96(取常量名)、0x00760b2c(键重写)、`global_setting_get`。
//   `name` 的真实字面值**未从 asm 取到**(只知函数无入参),按"疑似 kit"对待。

// 0x005b56b6(455B)
QVariant sessionOptionGet(void *session, const QByteArray &key, const QVariant &defaultValue);
