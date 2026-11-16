#pragma once

#include <QString>

// TextMateGrammar — TextMate 语法(`*.tmLanguage` 风格)的装载。
//
// 出处:0x009d5bac(1417B,自由函数,语料名 `tmgrammar_parse_scope`)。
//
// 逐句:
//   ① `yaml_loadFile(path)`;失败 → 返回 false。
//   ② **先编两条"反斜杠奇偶"正则**(几乎一字不差,只有结尾 token 不同):
//        `(?<!\\)\\\d|(?:\\\\)+\\\d`   ← 判断 `\d` 是否**未被转义**
//        `(?<!\\)\\G|(?:\\\\)+\\G`     ← 判断 `\G` 是否**未被转义**
//      ⇒ 这是"前面有偶数个反斜杠才算生效"的经典写法,两条被**同时**编译,
//        交给后续的 scope 改写器(它们成对注入一个 std::function)。
//   ③ 新语法节点 **0x88 字节**,`init(node, ctx)`;
//   ④ **节点名来自文件名,不来自配置**:
//        `i1 = path.lastIndexOf(QRegularExpression("[/\\\\]"))`
//        `i2 = path.lastIndexOf('.')`
//        `node+0x20 = path.mid(i1+1, …)`
//      ⇒ 分隔符用**正则**(`/` 或 `\`),与 SessionLogDialog 同一手法。
//   ⑤ `refs`        → `FUN_009d593e(ctx, refs, node+0x78)`
//   ⑥ `scopeName`   → 写进节点**字符串首字段**(`node+0x00`)
//   ⑦ `patterns`    → 取出后与 ⑥ 的名字**组装成一个 JSON 对象**
//      (形如 `{"name": <scopeName>, "patterns": <patterns>}`)再喂给处理腿 ——
//      即"顶层 pattern 列表"和"具名 pattern"走**同一条**处理函数。
//   ⑧ `repository`  → **逐项**(键 = 名字,值 = 该 pattern)再走同一条处理腿,
//      键名通过 `FUN_00af6670` 取出。
//
// ⇒ 四条可复用结论:
//   1. **语法文件是 TextMate 风格**:`scopeName` / `patterns` / `repository` /
//      `refs` 四个键,与配色方案的 `styles/scopes`(见 SchemeTheme)是**不同**结构,
//      不要混。
//   2. **节点名 = 文件名主干**(去目录、去扩展名)。所以改文件名会改语法标识,
//      配置里改不了。
//   3. **顶层 patterns 与 repository 里的具名 pattern 共用一条处理链** ——
//      前者被包装成 `{"name": scopeName, "patterns": …}` 伪装成"一个具名 pattern"。
//   4. 两条反斜杠正则**不是**用来匹配用户的文本,而是用来判断 scope 正则里
//      `\d` / `\G` 是否真的生效(被转义的就失效)。
//
// ⚠ cited:0x009d0fb0(编译)、0x009dc205/0x009d01cb(处理腿,经 std::function)、
//   0x009d593e(refs)、0x00a0edd6(节点构造)、0x00af6670(取键)。
//   节点 0x88 的**完整字段表未复原**,只知 +0x00 = 名字串、+0x20 = 文件名主干、
//   +0x78 = refs。

bool textMateParseScope(void *ctx, const QString &path);
