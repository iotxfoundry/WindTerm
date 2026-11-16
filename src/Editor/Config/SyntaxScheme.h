#pragma once

#include <QString>

#include <string>

// SyntaxScheme — `.indent` 方案(缩进/块结构)的解析。
//
// 出处:0x009d3436(1732B,自由函数,语料名 `syntax_parseScheme`)。
// 调用方 = `loadLexerResources` 的第 ④ 步(base + ".indent")。
//
// **整个 YAML schema 由 15 个字面键 + 6 个种类号构成**(全部实读):
//
//   ┌ 六个"掩码族":key → 种类号(parseMasks 的第二实参)
//   │   masks      → **1**
//   │   statements → **3**
//   │   streams    → **4**
//   │   blocks     → **2**
//   │   branches   → **6**
//   │   tags       → **7**      (键名 0xceed96 = "tags")
//   ├ delimiter:            (对象;`FUN_00aef800` 判"是不是对象")
//   │   block: <名>         → 在 node+0x20..+0x28 的掩码表里找
//   │                         `(item->type & 0x700000) == 0x200000` 的项,
//   │                         按名字匹配(0x0098fdec),
//   │                         命中后把 **`item->type & 0xfffff`** 存到
//   │                         `node->+0x18 所指结构 + 0x10`
//   │                         并 **break**(取第一个)
//   │   statement:          (对象)
//   │     lineBreak: <v>    → `FUN_00af06e0(v)` 存 **+0x00**
//   │     this:             → 关键字查表(ctx, statement, "this")    → **+0x18**
//   │     next:             → 关键字查表(…, "next")                 → **+0x20**
//   │     subline:          → 关键字查表(…, "subline")              → **+0x28**
//   └ triggers: [ … ]       数组,逐项:
//       match: <正则>      空 → 跳过
//                         非空 → `new 0x18` + 编译(flags **0x80a0**)
//                                编译失败 → 删掉该项、跳过
//       scope: <名>        → `FUN_009d0874(&name, ctx, scope)`
//       并 append 到 `node+0x38..+0x48` 的表;
//       项首字段 = **append 前的表长**(= 索引);
//       name 非空 → `new 0x20` 拷贝后 `FUN_009dfa1c(node+0x58, name)` 按名登记
//
// ⇒ 四条结论:
//   1. **七类语法元素有编号**:masks=1 blocks=2 statements=3 streams=4
//      branches=6 tags=7(**没有 5**)—— 这个编号与 `syntax_parseMasks` 的
//      第二实参一致,是跨函数的稳定枚举。
//   2. `delimiter.block` 存的是**掩码种类的低 20 位**(`& 0xfffff`),
//      而种类判别用**高 3 位**(`& 0x700000`) ⇒ 一个 u32 里
//      高 3 位 = 类别、低 20 位 = 具体掩码位。这是该子系统的位域约定。
//   3. `delimiter` 缺失或非对象 ⇒ **整段跳过**(不报错);
//      `triggers` 里 match 为空或编译失败 ⇒ **单项跳过**(不报错)。
//      全线容错,与配色/配置解析同一风格。
//   4. 每次成功解析都**先造新的 node(0x78 字节)并替换 `ctx+0xf8`**,
//      旧 node 走 `vtable[1]`(deleting dtor)释放 —— 重复解析 = 整体换代,
//      不是增量合并。
//
// ⚠ 三处 cited:`syntax_parseMasks`(0x009d2b46,2007B)、
//   `scheme_keywords`(0x009d1ff6,2223B)、`FUN_00af06e0`(转义解码)。
//   另:`+0x58` 的"按名登记"表类型未复原。

struct SyntaxSchemeHost;

bool syntaxParseScheme(SyntaxSchemeHost *ctx, const QString &yamlPath);
