#pragma once

#include <QString>

// SchemeTheme — 配色方案文件(YAML)的解析。
//
// 出处:0x009bd8f6(2602B,**自由函数**,语料名 `scheme_themeParse`)。
//
// **本函数解开的是"WindTerm 配色方案文件的结构"** —— 这是装配主题系统
// 之前必须先知道的事。语料里的字面串只有六个,恰好构成整个 schema:
//
//   styles / name / style        ← 顶层第一段:命名样式表
//   scopes / name / scope / style ← 顶层第二段:作用域(正则)映射
//   "^"                          ← 拼正则时插在开头
//
// 逐句结构(两段高度对称):
//   ① `yaml_loadFile(path, &yaml)` 失败 → 返回 false;
//   ② **第一段 `styles`**:`n = size(styles)`;`for i in 0..n`:
//        item  = styles[i]
//        name  = item["name"];若 name 为空 → **跳过**(不是报错)
//        style = item["style"]
//        v     = resolveStyle(&style)        ← FUN_009bb4fa 按名查样式对象
//        out.insert(name → v)                ← FUN_009c3090
//   ③ **第二段 `scopes`**:`n = size(scopes)`;`for i in 0..n`:
//        item  = scopes[i]
//        name / scope / style 三项;
//        两者都空 → 跳过;
//        `scope` 可能是**字符串也可能是数组**:
//          · 是字符串 → 走单值分支
//          · 是数组   → `for j in 0..size(scope)` 逐个 `arrayAt`
//        拼正则时 `"^"` 插在最前(std::string::insert(pos=0,"^"))。
//
// ⇒ 三条结论:
//   1. **这是 TextMate 风格的配色方案**(`scopes` + 正则 + `styles` 命名表),
//      不是简单的 key=color 列表。所以 `terminal/schemes/` 下的文件是
//      嵌套 YAML,不能按平面 map 读。
//   2. `name` 为空**静默跳过**,不报错 —— 容错设计,原样保留。
//   3. `scope` 允许字符串或数组两种写法(同 TextMate 约定)。
//
// ⚠ 三处未复原,均标 cited:
//   · `resolveStyle`(FUN_009bb4fa,~?B)—— 按 style 名查样式对象;
//   · `out.insert`(FUN_009c3090)—— 插入容器语义(键是 name,值是什么未见);
//   · `FUN_0095210f(vsnprintf, 0x10, DAT_00ceeb10)` 与
//     `std::string::insert(0,"^")` 之间的格式化串(DAT_00ceeb10 未取)。
bool schemeThemeParse(void *out, const QString &yamlPath);
