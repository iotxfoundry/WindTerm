#pragma once

#include <cstddef>

// RepeatFill — 把同一段字节**重复追加** count 次到输出缓冲。
//
// 出处:0x0060527c(147B,自由函数,语料名 `buffer_fill_repeat`)。
//
// 输出缓冲布局(实读):
//   +0x00 → **增长回调**(容量不足时调用,签名 `void (*)(buffer *)`)
//   +0x08 → 数据指针
//   +0x10 → 已用长度
//   +0x18 → 容量
//
// 逐句:`(out, count, chunk)`,chunk 布局 = `{ 首字节, …, 第 5 字节 = 长度 }`
//   ① **`chunk->len == 1` → 走快路**:逐次写同一字节,
//      每次先判容量(`cap < len+1` 就调一次增长回调)**再回读长度**(增长后旧值失效);
//   ② `len != 1` → 走通用路:循环 `obuffer_append_grow(out, chunk, chunk+len)`;
//   ③ `count == 0` → 两条路都不做。
//
// ⇒ 四条可复用结论:
//   1. **单字节重复有专门快路径**(逐字节写),不是走通用 append ——
//      所以"填 N 个空格"这类操作不会有每字节的 memcpy 开销。
//   2. **增长回调无参数携带容量**:它在内部自己扩容,返回后**必须重新读 +0x10**
//      (语料里 `lVar3 = param_1[2]` 在读回) —— 缓存在寄存器里的旧长度会失效。
//   3. 循环条件是 `count != i`(**不是 `<`**),即 count 为负时会一直跑 ——
//      调用方保证非负。
//   4. chunk 的长度字段在**第 5 字节**(+0x04),即 chunk 是"1 字节 + 4 字节长度"之类
//      的紧凑结构,**不是** `{指针,长度}` 对。
//
// ⚠ cited:`obuffer_append_grow`(通用追加腿)未转写。

struct RepeatChunk {
	const char *data;  // 首字节在 data[0]
	size_t len;        // 语料读的是 *(byte*)(chunk+4),此处按语义落 size_t
};

struct RepeatOutBuffer {
	void (*grow)(RepeatOutBuffer *self) = nullptr; // +0x00
	char *data = nullptr;                          // +0x08
	size_t len = 0;                                // +0x10
	size_t capacity = 0;                           // +0x18
};

RepeatOutBuffer *repeatFill(RepeatOutBuffer *out, size_t count, const RepeatChunk *chunk);
