#pragma once

#include <QString>

class QWidget;

// SessionLogDialog — "保存会话日志"对话框的**结果处理**(对话框已关闭后)。
//
// 出处:0x0070c15e(936B,自由函数,语料名 `log_showSaveDialog`)。
//
// 实参:`(result, ctx)` —— result 0 = 取消,1 = 接受(其余值不处理)。
//   · result 0 且 ctx 非空 → **删掉 ctx(0x20 字节)** —— 取消即自毁;
//   · result 1 → 走下面全程。
//
// 逐句:
//   ① `name = lineEdit->text()`;`fi = QFileInfo(name)`
//   ② 过滤器字面(长 0x20 = 32 ✓):
//      **"Log Files (*.log);;Any Files (*)"**
//   ③ **文件不存在**时把输入框内容**拆成"目录 / 文件名"**:
//      · `name.lastIndexOf(QRegularExpression("[/\\\\]"))` —— **用正则匹配
//        斜杠或反斜杠**(不是 indexOf('/')),所以 Windows 反斜杠也算分隔;
//      · 拆出 dir(`left`)与 base(`mid`);
//      · **base 为空**(用户只给了目录)→ base = **"%n_%Y-%m-%d_%H-%M-%S.log"**
//        (0xc9d65d);`%n` 是**会话名占位**、其余是 `QDateTime` 格式;
//      · **dir 不存在** → dir = `QStandardPaths::writableLocation(1)`
//        (**1 = DocumentsLocation**);
//      · `name = QString("%1/%2").arg(dir, base)`。
//   ④ **文件已存在且是目录** → `dir + "/" + "%n_%Y-%m-%d_%H-%M-%S.log"`。
//   ⑤ `QFileDialog::getSaveFileName(parent = ctx+0x10,
//                                   caption = tr("Session Log")(0xca0540),
//                                   dir = name, filter = ②, 0, 0)`
//   ⑥ 返回路径非空 → `filterline_setText(ctx+0x18, 路径)`(回填过滤行)。
//
// ⇒ 四条结论:
//   1. **默认文件名模板是 `%n_%Y-%m-%d_%H-%M-%S.log`** ——
//      `%n` = 会话名,其余照 `QDateTime::toString` 展开。
//   2. 目录拆分用 `QRegularExpression("[/\\\\]")`(匹配 `/` 或 `\`),
//      **同时兼容两种分隔符**;用 `indexOf('/')` 会在 Windows 路径上失效。
//   3. **取消 = 销毁对话框对象**(那句 `operator_delete(param_2,0x20)`)——
//      对话框是"用一次就丢"的一次性对象。
//   4. 目录缺失时回落到 **Documents**,不是当前工作目录、也不是家目录。
//
// ⚠ cited:`filterline_setText`、`FUN_0069e842`(拼接腿)。
//   拆分的两个下标(mid/left 的实参)被 Ghidra 折叠,此处按"dir=left(idx)、
//   base=mid(idx+1)"落 —— 与 `%1/%2` 的拼法互证,但**未回 asm 核**。

// ctx 布局(实读到两处):+0x10 = 对话框父窗口;+0x18 = 过滤行控件
void logDialogResult(int result, void *ctx);
