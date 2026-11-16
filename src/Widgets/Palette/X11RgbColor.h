#pragma once

#include <QByteArray>

// X11RgbColor — 调色板里的颜色行解析:**X11 `rgb:RR/GG/BB`** 规格 + 命名色回退。
//
// 出处:0x007ea84e(805B,自由函数,语料名 `palette_parseSchemeLine`)。
// 前缀字面 **`"rgb:"`** 从 asm 取到(`lea 0xca96ba`),分隔符是 **`/`**
// (X11 的 `rgb:r/g/b` 写法)。
//
// 逐句:`(out, line)` → QColor(16 字节)
//   ① 出参先置"无效色":`spec = 0`(Invalid)、`alpha = 0xFFFF`、其余清零;
//   ② **不以 `"rgb:"` 开头** → 直接 `QColor::setNamedColor(line)`
//      (即 `#RRGGBB` 或 CSS 色名都走 Qt 自己);
//   ③ 以 `"rgb:"` 开头 → **按 `/` 拆成 3 段**,**必须恰好 3 段**才继续:
//        对每段:`base = 16^段长`;`v = 段.toInt()`;`c = v × 255 / (base − 1)`
//        ⇒ **按十六进制位数归一化**:`f`(1 位)→ 255、`ff`(2 位)→ 255、
//          `fff`(3 位)→ 255 …… 所以 `rgb:f/8/0` 与 `rgb:ff/88/00` 等价;
//        三段都 `< 256` 才算成功,否则**整体判无效**(全清零);
//   ④ 成功时写:spec = **1(Rgb)**、alpha = `0xFFFF`、`r/g/b` 各 **× 0x101**
//      (8 位 → 16 位,`v*257`)。
//
// ⇒ **本条把 QColor 的字段布局定死了**(与 4.1 批的"14 字节"结论互证):
//   `+0`  **int spec**(4B)
//   `+4`  **quint16 alpha**
//   `+6`  **quint16 red**
//   `+8`  **quint16 green**
//   `+10` **quint16 blue**
//   `+12` **quint16 pad**
//   = **14 字节有效**,按 4 对齐补到 **16** ⇒ 与"步进 0x10"完全吻合。
//   ⇒ 以后凡见"16 字节颜色槽",直接按这六个字段读,不用再猜。
//
// ⇒ 另四条:
//   1. **支持任意位数的十六进制**分量(X11 规格就是这样),不是只认 2 位;
//   2. **归一化用 `(16^n − 1)` 作除数**,不是 `(16^n)` —— 差一会让 `ff` 得 254;
//   3. **段数不为 3 或任一分量越界 → 整条无效**,不部分接受;
//   4. **alpha 固定 `0xFFFF`(不透明)** —— 调色板行不支持透明度。
//
// ⚠ cited:`QByteArray::split` 的实参被折叠(按 X11 规格取 `/`,与 `rgb:` 前缀互证);
//   `QColor::setNamedColor` 是 Qt 侧行为。

// QColor 的字段级视图(14 字节有效 + 2 填充 = 16)
struct QColorLayout {
	qint32 spec;     // +0  (0=Invalid, 1=Rgb)
	quint16 alpha;   // +4
	quint16 red;     // +6
	quint16 green;   // +8
	quint16 blue;    // +10
	quint16 pad;     // +12
	quint16 tailPad; // +14(对齐填充,永不写)
};

// 0x007ea84e(805B)
QColorLayout parseX11RgbLine(const QByteArray &line);
