#pragma once

#include <QColor>
#include <QString>
#include <QVector>

// PaletteColorList — 调色板里的"逗号分隔颜色串"解析。
//
// 出处:0x0094c542(992B,自由函数,语料名 `palette_parseColorList`)。
// 另有三个**同尺寸 992B** 的兄弟:
//   0x0094c958 / 0x0094cd6e / 0x0094d186(`palette_parseColorList2/3/4`)
// 三者的字面串与 0x0094c542 **完全相同**(只有一个 `","`)。
// ⇒ 这是**同一个模板的四份实例化**(元素类型不同),不是四套逻辑。
//   本会话第 6 次命中"多个同尺寸函数 = 模板实例化"这条判据。
//
// 逐句结构:
//   ① `QString s = QString::fromUtf8(*text)`(输入是 std::string,先转 UTF-8);
//   ② `parts = s.split(",")` —— 实参 (0, 1) = KeepEmptyParts + CaseSensitive;
//      **保留空段**(所以 `"a,,b"` 会得到三段,中间那段的 trimmed 为空 → 后面被
//      `setNamedColor` 判无效而丢弃,不是靠 split 丢掉);
//   ③ 逐个 `part.trimmed()` → `QColor::setNamedColor(trimmed)`;
//   ④ **只保留有效颜色**:`if (c.isValid())` 才进容器,无效的静默丢弃;
//   ⑤ 容器是 `shared_ptr<vector<E>>` —— 满则扩容(FUN_0094f712 走
//      "size == capacity 时加倍" 的常规腿);
//   ⑥ 出参 `*out` 拿到那个 shared_ptr。
//
// ⚠ **元素布局未复原**:语料里每元素写入 `4 + 8 + 2 = 14` 字节,而指针步进
//   是 **+16 字节**。Qt5 的 `QColor` 只有 8 字节,与 14/16 都不符。
//   故此处按语义落 `QColor`,并在注释里记下"步进 16 / 写 14"这个矛盾,
//   留到能编译时用 `sizeof` 对表定案。**不按 16 造一个假结构体。**
//
// ⚠ 另一处:`setNamedColor` 在 Qt5 已 deprecated 为 `QColor::fromString`/
//   `setNamedColor` 仍在但语义为 "CSS 颜色名或 #RRGGBB/#AARRGGBB"。
//   这里按语料保留 `setNamedColor`,不换成别的构造方式。
void paletteParseColorList(QVector<QColor> &out, const QString &commaSeparated);
