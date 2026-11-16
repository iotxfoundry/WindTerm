#pragma once

#include <string>
#include <vector>

// LexerTokens — 词法分析器把**一个 token** 压入结果序列。
//
// 出处:0x00ae8a10(225B,自由函数,语料名 `lexer_pushToken`)。
//
// 逐句:`(lexer, name, span, extra)`
//   ① token 从 `span` 取 **三个 qword**(`span[0] / span[1] / span[2]`);
//   ② `name`(std::string)按值拷进 token 的第 4 个字段;
//   ③ `extra` 存第 5 个字段;
//   ④ 追加到 `lexer+0x50` 的 **std::vector**:
//        `if (end == capacity_end − 0x28)` → 走扩容腿(0x00aeda80);
//        否则就地写 5 个字段并把 `end += 0x28`。
//   ⑤ 局部 `std::string` 拷完就释放(引用计数 −1,归零则销毁)。
//
// ⇒ 四条可复用结论:
//   1. **token 的 sizeof = 0x28(40 字节)** = 3×8 + **8** + 8。
//      此处曾按"std::string 32 字节"记得 64 ≠ 40 的矛盾,**已结案**:
//      本二进制用 **libstdc++ 旧 COW ABI,`std::string` 只有 8 字节**
//      (引用计数在指针 −8、容量在 −0x10;证据见 `src/App/IconCacheTree.h`)。
//      ⇒ token 布局 = `{qword, qword, qword, std::string(8B), qword}` 恰好 40。
//   2. **容量判据是"end == capEnd − 0x28"**(而不是 `>=`),即**只剩一个槽位**时
//      才扩容 —— 与常见 `>=` 写法不同,原样保留。
//   3. 扩容腿**不改写返回值**,函数固定返回 0。
//   4. `name` 是**按值拷贝**进去的,不是引用/指针 —— 调用方的串可立即释放。
//
// ⚠ cited:0x00aeda80(扩容腿)。token 字段语义(三个 qword 各是什么)未复原。

struct LexerSpan {
	quint64 f0 = 0; // span[0]
	quint64 f1 = 0; // span[1]
	quint64 f2 = 0; // span[2]
};

struct LexerToken {
	quint64 f0 = 0;       // ← span[0]
	quint64 f1 = 0;       // ← span[1]
	quint64 f2 = 0;       // ← span[2]
	std::string name;     // ← name(按值拷)
	quint64 extra = 0;    // ← extra
};

struct LexerTokenHost {
	void *f00_50 = nullptr; // +0x50 起 = std::vector<LexerToken>
};

void lexerPushToken(void *lexer, const std::string &name, const LexerSpan &span,
                    quint64 extra);
