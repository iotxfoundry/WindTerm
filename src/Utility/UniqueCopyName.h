#pragma once

#include <QString>

// UniqueCopyName — 给"复制/另存"生成一个不冲突的文件名。
//
// 出处:0x008ebe4e(1073B,自由函数,语料名 `file_uniqueCopyName`)。
//   ⚠ 语料的第二形参(param_2)**从头到尾没被读过** —— 5 个形参里只有
//     (out, dir, name, flags) 四个有用;此处按自由函数落 3 个入参。
//
// 逐句(实读):
//   out = name;                                  ← 出参初值就是原名
//   fi  = QFileInfo(QDir(dir), out);
//   for (n = 0; fi.exists(); ++n):
//       suffix = n == 0 ? " - Copy" : QString(" - Copy(%1)").arg(n, 0, 10, ' ')
//       if ((flags & ~0x4) == 1)
//           out = name + suffix;                 ← "a.txt - Copy"
//       else
//           out = fi.baseName() + suffix + "." + fi.completeSuffix();
//                                                ← "a - Copy.txt"
//       fi.setFile(QDir(dir), out);              ← 回到循环头再判 exists
//   return out;
//
// ⇒ 四条结论:
//   1. **两种命名风格由 flags 选**:
//        `(flags & ~0x4) == 1` → 追加到**全名之后**("a.txt - Copy");
//        其余                  → 插在**扩展名之前**("a - Copy.txt")。
//      注意 `~0x4` 掩掉了 bit2 —— flags 里另有一个 0x4 位**不参与**本判断。
//      比较是 `== 1` 而不是 `& 1`,所以 flags 若为 3 也走"扩展名前"分支。
//   2. 序号从 0 起:第一候选后缀是 **" - Copy"**(无号),
//      之后才是 " - Copy(1)"、" - Copy(2)" —— 注意**没有 " - Copy(0)"**。
//      `.arg(n, 0, 10, ' ')` 的 fieldWidth=0 等于不补齐。
//   3. exists 判定用的是**上一轮**的 QFileInfo(循环尾 setFile),
//      所以是"先判后改",不存在时循环退出、返回当前 out。
//   4. ⚠ **原版怪癖(勿修,已记 quirks)**:无扩展名文件会得到**尾随点** ——
//      `fi.completeSuffix()` 为空时仍无条件插 '.',结果 "readme - Copy."。
//      语料里那句 `QString::insert(0, '.')` 是**无条件**的。
QString uniqueCopyName(const QString &dir, const QString &fileName, int flags);
