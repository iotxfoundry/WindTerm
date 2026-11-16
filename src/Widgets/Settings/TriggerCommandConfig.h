#pragma once

#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>

// TriggerCommandConfig — 触发器/命令配置(`terminal/configs/triggers.config`)的装载。
//
// 出处(两个自由函数,本批真身):
//   0x0069c3c8(697B)`FUN_0069c3c8`        —— **类型名 → 类型码** 表(11 项)
//   0x0069c6b6(1480B)`config_parse_command_list` —— 逐条读 JSON 并入库
//
// ── 0x0069c3c8(697B)类型表,逐条实读 ──
//     **"Event: after connection"      → 1**
//     **"Event: after disconnection"   → 2**
//     **"Event: before connection"     → 3**
//     **"Event: before disconnection"  → 4**
//     **"Custom link"                  → 5**
//     **"Custom menu"                  → 6**
//     **"Highlight text"               → 8**    ← **跳过 7**
//     **"Play sound"                   → 9**
//     **"Run command"                  → 10**
//     **"Send text"                    → 11**
//     **"Show tooltip"                 → 12**
//   ⇒ **类型码里 7 是空的**(空位,不是笔误 —— 表里就是从 6 直接跳 8)。
//     读配置时 7 永远匹配不到任何名字,所以 `type` 写 7 的条目会被丢弃。
//
// ── 0x0069c6b6(1480B)装载,逐句 ──
//   `yaml_loadFile(path)`;失败或条目数 ≤ 0 → 返回 (false/0)。
//   逐条:
//     ① `type`   —— 名字 → 上表查码;查不到 → **码 = 0**
//     ② `name`
//     ③ `uuid`
//     ④ **三要素门**:`码 != 0 && name 非空 && uuid 非空`
//        缺任意一个 → **整条静默丢弃**(不报错、不计数)
//     ⑤ 去重/替换:`replace == false` 时按 uuid 查已有条目,
//        命中 → **跳过**;`replace == true` 时命中 → 走"替换"腿
//     ⑥ `targetSessions` → QVariant → **toMap()**(键值表)
//     ⑦ `targetSystems`  → QVariant → **toStringList()**
//     ⑧ `description`
//     ⑨ `settings`       → QVariant;
//        其中**每个值 `toBool()`** 再拼成一张 `键 → bool` 表
//        ⇒ settings 里除 `action/text/...` 这些字符串外,
//          **布尔项被单独抽出来**(如 `text.matchRegex: true`)。
//     ⑩ `enabled`        → 经转义解码 `FUN_00af06e0` 得布尔
//   入库:`ctx+0x28` 的 QList,**元素 sizeof = 0x48**;
//        `replace == false` → 追加到表尾;`replace == true` → 替换。
//
// ⇒ 四条可复用结论:
//   1. **`type` 存的是"人类可读名"**(数据面 `triggers.config` 里就是
//      `"type": "Custom link"` 这类),入库时才转成码 —— 配置可读性优先。
//   2. **条目三要素缺一即丢**:type 名认不出(=0)、name 空、uuid 空。
//      这是"静默容错"的典型:整条消失,不报警。
//   3. **`settings` 被拆成两部分**:布尔项单独成表,其余原样保留 ——
//      所以 `text.matchRegex` 这类开关**不在** settings 字符串里重复出现。
//   4. `targetSessions` 是**表(map)**、`targetSystems` 是**列表(list)** ——
//      两者形状不同,不要互换。
//
// ⚠ 元素(0x48 字节)的**字段偏移未复原** —— 语料只暴露
//   `QList` 位于 `ctx+0x28` 与元素尺寸 0x48 两件事。此处按**读取顺序**
//   定义逻辑字段,不编造偏移。

struct TriggerCommandEntry {
	int type = 0;                    // ① 类型码(1..6, 8..12;7 是空位)
	QString name;                    // ②
	QString uuid;                    // ③
	QMap<QString, QVariant> targetSessions; // ⑥ 键值表
	QStringList targetSystems;       // ⑦ 列表
	QString description;             // ⑧
	QMap<QString, QVariant> settings; // ⑨ 原样
	QMap<QString, bool> settingFlags; // ⑨ settings 里各值的 toBool()
	bool enabled = false;            // ⑩
};

// 0x0069c3c8(697B)
QMap<QString, int> commandTypeCodes();

// 0x0069c6b6(1480B)。`replace == false` = 按 uuid 去重后追加;
// `replace == true` = 命中则替换。返回 true = 文件读到了。
bool configParseCommandList(void *ctx, const QString &path, bool replace);
