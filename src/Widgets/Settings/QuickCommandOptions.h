#pragma once

// QuickCommandOptions — 快捷命令的**选项名白名单**与信号接线。
//
// 出处:0x008d1476(903B,自由函数,语料名 `quickcmd_parseOptions`)。
//
// 逐句:
//   ① 命令对象为空 → 走"无选项"腿;非空则
//      `wrap = new 0x30` + `FUN_0069766e(&wrap, cmd, ctx)` 造一个**执行包装器**;
//   ② 给包装器接**两条信号 → 两个槽**(信号索引实读):
//        **信号 `0x231` → 槽 `FUN_008d5e70`**(`FUN_008fd456` 是信号适配器)
//        **信号 `0x239` → 槽 `FUN_008d5ee0`**
//      两条都用 `connectImpl`,元对象是 `PTR_staticMetaObject_0119f6e0`;
//   ③ **选项名白名单**(字面三串,实读):
//        **`"showHtml"`** · **`"showOutput"`** · **`"showTooltip"`**
//   ④ `name = FUN_00696cb2(cmd)`;`if (白名单.contains(name, CaseSensitive))`
//      → 追加到 `ctx+0x98` 的列表(命中才追加;**其余选项名静默丢弃**)。
//
// ⇒ 五条可复用结论:
//   1. **快捷命令只有三个受支持的选项名**,其余**不报错、直接忽略** ——
//      写错名字等于没写。
//   2. 白名单是**局部 `QStringList` 现拼**的(每次调用建三串),
//      不是静态常量 —— 装配期若想缓存要自己加 static。
//   3. **`contains(…, Qt::CaseSensitive)`** ⇒ `"showhtml"` 不认。
//   4. 两个信号槽是**每个命令都接**:`0x231` 与 `0x239` 是**命令对象元对象**里的
//      信号索引(不是全局常量)—— 换命令类型时索引要跟着换。
//   5. 命令对象为空时**不建包装器、不接线**,但选项列表仍可能被追加。
//
// ⚠ cited:0x0069766e(造包装器)、0x008fd456/0x008fd42c(信号适配器)、
//   0x008d5e70/0x008d5ee0(槽)、0x00696cb2(取选项名)、0x008d7a08(QList detach)。
//   信号 `0x231`/`0x239` 的**名字**未从元对象反查(只有索引)。

// 0x008d1476(903B)
void parseQuickCommandOptions(void *ctx, void **cmd);
