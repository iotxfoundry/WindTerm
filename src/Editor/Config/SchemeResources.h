#pragma once

#include <QString>

#include <string>

// SchemeResources — 一个"配色/语法方案"目录的**资源装载**。
//
// 出处:0x0080a4de(1055B,自由函数,语料名 `cfg_loadAppletFiles`)。
//
// ⚠ 语料名里的 "applet" 只是**八种资源之一**,函数整体装的是"方案目录"的
//   全部资源。定名与归属靠两条独立证据:
//     · 八条后缀字面串(见下);
//     · **数据面对表**:`terminal/schemes/powershell/` 里正好躺着
//       powershell.{lexer,appletbar,command,complete,fold,outline,pair,system}
//       —— 与本函数的装载清单逐项对上(见 docs)。
//
// 逐句(实读):
//   mutex_lock(0x011be720)                        ← 全局互斥,装载一次性
//   if (ctx == nullptr || ctx->+0x51)  return false;   ← **+0x51 = 已装载标志**
//   path = QString::fromUtf8(ctx->+0x00)          ← +0x00 是 std::string 目录
//   dir  = QDir(path)
//   base = dir.absolutePath() + "/" + dir.dirName()
//   ⇒ **base 是"目录路径 + '/' + 目录名"**,即**方案文件的主干**
//     (例:`…/schemes/powershell/powershell`)。所以后面
//     `base + ".command"` 就得到 `…/powershell/powershell.command`。
//     看着像"目录名重复了一遍",其实正是 `<dir>/<name>.<ext>` 命名约定
//     —— 不是冗余(此处曾疑为怪癖,已用数据面对表否定)。
//
//   ┌ ① `dir.entryList({"*.lexer"}, filters=0xffffffff)`  ← **唯一通配装载**
//   │   逐个 `FUN_009d61d6(ctx, dir.absoluteFilePath(f))`
//   │   ⇒ lexer 允许多份(方案目录里可放多个 .lexer)
//   ├ ② base + ".appletbar" → cfg_parseImport(941B)
//   ├ ③ base + ".command"   → FUN_009d534e(1411B)
//   ├ ④ base + ".complete"  → FUN_009d43ee(2636B)
//   ├ ⑤ base + ".fold"      → syntax_parseRegion(1572B)
//   ├ ⑥ base + ".mark"      → cfg_parseMarksSchema(891B)
//   ├ ⑦ base + ".outline"   → FUN_009de1ce(3759B)
//   ├ ⑧ base + ".pair"      → FUN_009d7e6e(797B)
//   └ ⑨ base + ".tools"     → FUN_009d0860(19B)
//   ctx->+0x51 = true;  return true;
//
// ⇒ 三条结论:
//   1. **装载顺序固定**且是"八条后缀硬编码"—— 加一种资源要改代码,
//      不是扫描目录。只有 lexer 走通配。
//   2. `.system` **不在本函数清单里**(数据面 8 个方案目录全有 .system,
//      共 8 份),说明它由**别处**装载。查"方案加载"时不要只盯这一个函数。
//   3. `.mark` / `.tools` 在数据面**一份都不存在**(终端方案里没有),
//      所以这两条装载在出厂数据上走的是"文件不存在"分支 —— 属预留。
//   4. **+0x51 是"已装载"门**:同一 ctx 重复调用直接返回 false(不是重新装),
//      且**失败也置位**(本函数只要走到末尾就 `= 1`),所以**装载失败不会重试**。
//
// ⚠ 三个未复原处(均标 cited):
//   · `QDir::entryList` 的 filters = **0xffffffff**(全位),按字面保留数值,
//     不逐个展开成 `QDir::Filters` 枚举;
//   · 九个被调方全部**尚未转写**,此处只落调用面(各自地址已记);
//   · ctx 的真实类名未定(只知道 +0x00 是 std::string、+0x51 是 bool),
//     故用 `SchemeResourceHost` 承接。

struct SchemeResourceHost {
	std::string path;      // +0x00(std::string)
	quint8 unknown[0x31];  // +0x20..+0x50(未复原)
	bool loaded;           // +0x51(已装载标志)
};

bool loadSchemeResources(SchemeResourceHost *ctx);

// ── 第二个装载入口(编辑器侧)──────────────────────────────────────────
// 出处:0x005dfc2c(2122B,语料名 `lexer_scanDir`)。
//
// **与上面那个是同一族的另一条入口** —— 同样三件套(全局互斥
// 0x011be720 / `+0x51` 已装载门 / `base = abs + "/" + dirName`),
// 但资源清单不同:
//   ① `*.lexer` 通配      → FUN_009d61d6(476B)
//   ② `.complete`         → FUN_009d43ee(2636B)
//   ③ `.fold`             → syntax_parseRegion(1572B)
//   ④ **`.indent`**       → syntax_parseScheme(1732B)   ← 本入口独有
//   ⑤ `.mark`             → cfg_parseMarksSchema(891B)
//   ⑥ `.outline`          → FUN_009de1ce(3759B)
//   ⑦ `.pair`             → FUN_009d7e6e(797B)
//   ⑧ **`.snippet`**      → FUN_009d1a4a(?)             ← 本入口独有
//   ⑨ `.tools`            → FUN_009d0860(19B)
//
// ⇒ 四个结论:
//   1. **两个入口共用同一个 `+0x51` 门** ⇒ 同一个 ctx 只会被其中一条
//      装载一次;先到者生效,后到者**直接返回 false**(不是补装剩余项)。
//      所以"哪条入口先跑"决定了 ctx 拿到哪一套资源 —— 这是原版行为,
//      装配时**顺序敏感**。
//   2. 编辑器侧清单比会话侧多 `.indent` / `.snippet`,
//      少 `.appletbar` / `.command`;两边共有的是
//      `*.lexer .complete .fold .mark .outline .pair .tools`(7 项)。
//   3. `.indent` 由 `syntax_parseScheme` 解析(它的键是
//      block/blocks/branches/delimiter/lineBreak/masks)——
//      即**缩进/块结构方案**,与 `.fold` 的 region 解析分工不同。
//   4. 数据面里**没有** `.indent` / `.snippet` 文件(全仓 find 为空)⇒
//      出厂数据走"文件不存在"分支,属预留/用户自建。
bool loadLexerResources(SchemeResourceHost *ctx);
