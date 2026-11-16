#pragma once

#include <QByteArray>

#include <cstddef>

// CharsetProbe — 用**三条固定探针**测量一个 `QTextCodec` 对 ESC/BS 的处理方式。
//
// 出处:0x00880730(855B,自由函数,语料名 `decode_escapeBytes`)。
//
// 逐句:
//   ① `obj+0x00` 的 QByteArray 清空;`obj+0x08` 清零。
//   ② **缓存门**:
//        `if (obj+0x40 == charsetId) {`
//           `if (charsetId == 0) return;`      ← 字符集 0 **直接短路**
//           `if (obj+0x48 == codec) return;`   ← 同一个 codec 才认命中
//        `}`
//      ⇒ 缓存键是 **(charsetId, codec 指针) 二元组**,不是只看字符集。
//   ③ 用 `codec->toUnicode(bytes, 3, &state)` 依次解码**三条三字节探针**
//      (字面全实读):
//        **`"\x1b\b1"`**(0x1B 0x08 0x31)→ `obj+0x28`
//        **`"\x1b\b2"`**(0x1B 0x08 0x32)→ `obj+0x30`
//        **`"\x1b\b3"`**(0x1B 0x08 0x33)→ `obj+0x38`
//      三次共用**同一个 `ConverterState`**(`local_58`,初值 {1,0,0,0} = 有状态)。
//   ④ 回写缓存键:`obj+0x40 = charsetId`,`obj+0x48 = codec`。
//
// ⇒ 三条可复用事实:
//   1. **探针序列是 `ESC BS <数字>`** —— 用 ESC(0x1B) 与退格(0x08) 这两个
//      "控制字符"去看编码器会不会吃掉/改写它们,数字只是三条不同尾巴。
//   2. **三份结果分槽存放**(+0x28/+0x30/+0x38),说明上层要**比较**三次结果
//      (例如:某编码只对其中一条产生差异 ⇒ 该编码有状态)。
//   3. **`charsetId == 0` 是"无需探测"的哨兵**:直接返回、不回写缓存,
//      所以 0 号字符集每次调用都会重算前面的清零 —— 但代价极小。
//
// ⚠ cited:`QTextCodec::toUnicode` 走的是**虚表 +0x20**,本仓不逆向 Qt。
//   `obj` 的真实类名未定(只知 +0x00 是 QByteArray、+0x28/+0x30/+0x38 三槽、
//   +0x40 字符集 id、+0x48 codec 指针)。

struct CharsetProbeHost {
	QByteArray f00;   // +0x00(每次进来清空)
	quint8 gap1[0x20]; // +0x18..+0x27
	QByteArray f28;   // +0x28 探针 1 结果
	QByteArray f30;   // +0x30 探针 2 结果
	QByteArray f38;   // +0x38 探针 3 结果
	quint8 charsetId; // +0x40
	quint8 gap2[7];   // +0x41..+0x47
	void *codec;      // +0x48
};

// 0x00880730(855B)
void decodeEscapeBytes(CharsetProbeHost *obj, quint8 charsetId, void *codec);
