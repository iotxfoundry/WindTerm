#pragma once

#include <QByteArray>

// UndoRecordNative — 一次文本修改的**撤销记录开启**(WindTerm 自有缓冲区面)。
//
// 出处:0x0092be0a(698B,自由函数,语料名 `editor_undoBegin`)。
//
// 实参:`(ed, position, length, text, insertLength)`
//   · `length == -1` 且 `text != nullptr` 时,**现场 `strlen(text)` 补长度**
//     (即"长度未知,按串算")
//
// 逐句:
//   ① 三道**前置门**(任一不过 → 返回 0,不记撤销):
//        · 行数 < position + insertLength;
//        · length < 1;
//        · text == nullptr。
//      注意 `text == nullptr` 的判定在**后面**,顺序是
//      先算长度/行界、再判空 —— 空串但长度 >0 也会被挡。
//   ② `FUN_009290f8(ed)`(收尾上一次修改);
//   ③ **可重入门**:`if (ed+0x60 != 0) return 0;` 然后 `ed+0x60 = 1`
//      ⇒ 同一时刻只允许一份撤销记录在册;
//   ④ `if (FUN_009290e8(ed))`(只读/保护文档)→ 跳过动作名登记;
//   ⑤ **动作名三选一**(字面实读):
//        insertLength == 0        → **"Insert Text"**
//        insertLength != 0, length == 0 → **"Delete Text"**
//        否则                      → **"Replace Text"**
//      `FUN_009cff30(&tmp, ed, 动作名, &2)` —— 第二个参数是 **2**(标记/类型)。
//      ⇒ 语义是"**先按 insertLength 判插入,再按 length 判删除**",
//        所以"零长插入 + 零长删除"落到 **Insert Text**(insertLength==0 优先)。
//   ⑥ 把本次修改写进 **ed+0x170 起的记录结构**(偏移逐条实读):
//        +0x170 position
//        +0x178 `*(int*)(ed+0x134)`(修改前的某个状态快照)
//        +0x180 length
//        +0x188 insertLength
//        +0x1a8 text
//        +0x190 position 所在行(越界时 = 行数−1)
//        +0x198 position+insertLength 所在行(同上)
//        +0x1a0 **CRLF 被劈开**标志:
//              length>0 && text[0]=='\n'
//              && charAt(position−1)=='\r'
//              && charAt(position)!='\n'
//        ⇒ 在既有 `\r\n` **中间**插一个 `\n` 时置位 —— 撤销要把它们重新拼回去。
//   ⑦ `FUN_0092bd98(ed, &record)` + `FUN_009b45a0(ed+0xe8, &record)`
//      ⇒ 记录入册并通知监听方(视图/标注)。
//
// ⇒ 三条可复用事实:
//   1. **撤销记录结构 = ed+0x170,八个字段**,顺序与语义如上;装配期直接照抄。
//   2. **行号在记录时就算好并缓存**(+0x190/+0x198),且越界一律夹到"最后一行"
//      (`行数−1`)而不是报错。
//   3. **CRLF 劈开标志是撤销正确性的关键**:在 `\r\n` 之间插入 `\n` 会造出
//      `\r\n\n`,撤销必须识别这种"分子跨两个换行"的边界。
//
// ⚠ cited:0x0092801a(行数)、0x009290f8、0x009290e8、0x009cff30、
//   0x00980684(位置→行)、0x009284aa(取字符)、0x0092bd98、0x009b45a0。
//   `+0x134` 的状态字段语义未复原。

// 撤销记录(ed+0x170)
struct UndoRecordNative {
	qint64 position = 0;      // +0x170
	qint64 stateF134 = 0;     // +0x178
	qint64 length = 0;        // +0x180
	qint64 insertLength = 0;  // +0x188
	qint64 lineAtBegin = 0;   // +0x190
	qint64 lineAtEnd = 0;     // +0x198
	bool splitsCrlf = false;  // +0x1a0
	const char *text = nullptr; // +0x1a8
};

// 0x0092be0a(698B)。返回非 0 = 记录已开启。
unsigned editorUndoBeginNative(void *ed, qint64 position, qint64 length, const char *text,
                               qint64 insertLength);
