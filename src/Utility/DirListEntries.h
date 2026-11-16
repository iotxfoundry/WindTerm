#pragma once

#include <QList>
#include <QString>

class FileSystemItemFace;

// DirListEntries — 本地目录枚举(POSIX opendir/readdir/lstat)。
//
// 出处:0x008e44ae(997B,自由函数,语料名 `dir_listEntries`)。
//
// 逐句:
//   ① `if (!QFileInfo::exists(path)) return false;`
//   ② `d = opendir(path.toUtf8())`;失败 → false
//   ③ `while (e = readdir(d))`:
//        · 跳过 **"." 与 ".."**(语料是内联 2/3 字节比较,字面 0xc9dabd="." /
//          0xcba0c9="..",已实读)
//        · `includeHidden == false` 且 名字以 '.' 开头 → 跳过
//          **注意**:上一条已挡掉 "." 和 "..",所以这里挡的是 `.git` 之类
//        · `child = QDir::cleanPath(path + "/" + name)`
//        · `lstat(child, &st)` —— **用 lstat 不是 stat**
//          ⇒ **符号链接不被跟随**,链接本身作为条目列出
//        · lstat 失败 → **静默跳过**(与配色/配置解析同一容错风格)
//        · 成功 → `new 0xb0`(0xb0 = **LocalFileSystemItem 的尺寸**)
//          交给构造腿 0x006345b2(76B)填充,再 append 进结果表
//   ④ `closedir(d)`
//
// ⇒ 两条结构性结论:
//   1. **本函数是 LocalFileSystemItem 的唯一批量构造点** ——
//      `operator_new(0xb0)` 与已知的 LocalFileSystemItem sizeof 完全吻合,
//      构造腿交接的 4 个实参是 (this, &path, &name, &stat)。
//      装配本地浏览器时,这里就是"目录内容"的入口。
//   2. **lstat 而非 stat** 是刻意的:资源管理器里符号链接必须显示为链接,
//      不能伪装成目标。改成 stat 会让循环链接无限展开。
//
// ⚠ 两处未定,已标 cited:
//   · 出参形状(语料是"入参 char* + 第二个 undefined8",疑似
//     `bool(out-list, ctx, path, includeHidden)` 的 sret 形);
//   · 结果表的元素类型(推断 `LocalFileSystemItem*`,但未从 dtor 侧互证)。
bool dirListEntries(QList<FileSystemItemFace *> &out,
                    const QString &path,
                    bool includeHidden);
