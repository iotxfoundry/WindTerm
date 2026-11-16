// TextViewCore.cpp —— TextView 壳层新增真身批(lane 0x005c0000):
//   新增命令转发槽(metacall 0x008f3a74 case 200-226 对表)+
//   结构性装配/接线/配置初读面的 anchor 注记(体级装配不重复落,铁律 6)。
//   与 TextView.h(批 188 骨架)同对象;本文件只新增 .cpp 体。

#include "Widgets/Views/TextView.h"

#include <QRect>

// ── 结构 anchor(不落重复体)──────────────────────────────────────
//   ctor 尾链 s_TextView_5c6d16(445B):s_MuxPane_8de0c0 基 → 成员零值化
//   (+0xb0/+0xe0/+0xe8/+0xf0=-1,+0xf8=QMapData::shared_null)→ objectName
//   "TextView" → FUN_005b3c1c(44B 建 +0x58 后端)→ FUN_005b3d16(230B
//   QStackedLayout + currentChanged→FUN_005b391d setFocusProxy)→
//   textView_connectSignals → FUN_005bce74(0x7535)→ FUN_005bef32(0x87b
//   readOnly + 0x7dc undo / 0x7597 对偶)→ s_text_…5c2196(37 键初读)。
//   接线 textView_connectSignals(1103B)八路:
//     aboutToCopy(idx4)→FUN_005c7154 · aboutToDrop(idx7)→0x008f2f52 ·
//     aboutToImeCommit(idx5)/aboutToPaste(idx6)→TextView 信号转发 ·
//     buttonReleased(idx9)→s_text_autoCopySelection_5ba7b5(550B)·
//     highlightPair/Fold(连接类型 0x82)→FUN_005bb7a8(0x7583)/
//     FUN_005bb530(0x7582,true 常量)·
//     SuperApplication::optionChanged→s_text_…5c87ae(5471B)。
//   以上引擎对象在 EditorEngine 侧承载,face 不重复建 — cited。

// ── 200-226 转发槽(metacall case 对表;语料函数 0x005c0d18…0x005c1fca,
//    每槽 = 单 QVariant 装配 → sendEditor → 结果转换)────────────────
void TextView::switchStreamColumn()
{
	// 0x005c0d18(109B):sendEditor(0x4ed4) 无参
	sendEditor(m_result, 0x4ed4, QVariant(), QVariant());   // EXT CMD_20180
}

int TextView::tabSize()
{
	// 0x005c0d8e(129B):sendEditor(0x75c1) → toInt
	const QVariant r = sendEditorRet(0x75c1);   // WT CMD_30145
	return r.toInt();
}

void TextView::toggleFold(bool all)
{
	// 0x005c0fdc(108B):sendEditor(0x7572, all)
	sendEditor(m_result, 0x7572, QVariant(all), QVariant()); // WT CMD_30066
}

void TextView::unfold(long long position, bool select)
{
	// 0x005c105e(108B):sendEditor(0x7575, position, select)
	sendEditor(m_result, 0x7575, QVariant(position), QVariant(select),
	           QVariant());                                   // WT CMD_30069
}

void TextView::unfold(long long start, long long end)
{
	// 0x005c10da(108B):sendEditor(0x7573, start, end)
	sendEditor(m_result, 0x7573, QVariant(start), QVariant(end),
	           QVariant());                                   // WT CMD_30067
}

void TextView::unfold(bool)
{
	// 0x005c1156(1B):语料体 = 空函数(重载吞参 no-op — 原样保留)
}

void TextView::unifyEol(int eol)
{
	// 0x005c11f0(126B):sendEditor(0x757a, eol) 后
	// FUN_008f391e(this, eol)(TextView eolChanged 信号 16 原生发射腿)
	sendEditor(m_result, 0x757a, QVariant(eol), QVariant()); // WT CMD_30074
	// FUN_008f391e — cited(eolChanged 发射)
}

int TextView::useTabPosition()
{
	// 0x005c1384(129B):sendEditor(0x75c2) → toInt
	return sendEditorRet(0x75c2).toInt();                    // WT CMD_30146
}

bool TextView::useTabStop()
{
	// 0x005c16e0(127B):sendEditor(0x75c3) → toBool
	return sendEditorRet(0x75c3).toBool();                   // WT CMD_30147
}

long long TextView::visibleLineEnd()
{
	// 0x005c1770(129B):sendEditor(0x75cd) → toLongLong
	return sendEditorRet(0x75cd).toLongLong();               // WT CMD_30157
}

long long TextView::visibleLineFromLine(long long line)
{
	// 0x005c1802(124B):sendEditor(0x75ce, line) → toLongLong
	return sendEditorArg(0x75ce, QVariant(line)).toLongLong(); // WT CMD_30158
}

long long TextView::visibleLineFromPosition(long long pos)
{
	// 0x005c189c(124B):sendEditor(0x75cf, pos) → toLongLong
	return sendEditorArg(0x75cf, QVariant(pos)).toLongLong(); // WT CMD_30159
}

int TextView::visibleLineFromPoint(const QPoint &pt)
{
	// 0x005c1936(124B):QVariant(QPoint) → sendEditor(0x75d0) → toInt
	return sendEditorArg(0x75d0, QVariant(pt)).toInt();      // WT CMD_30160
}

long long TextView::visibleLineStart()
{
	// 0x005c1a80(124B):sendEditor(0x75d2) → toLongLong
	return sendEditorRet(0x75d2).toLongLong();               // WT CMD_30162
}

QRect TextView::visibleRectFromPoint(const QPoint &pt)
{
	// 0x005c1b1a(136B):sendEditor(0x75d3, pt) → toRect
	return sendEditorArg(0x75d3, QVariant(pt)).toRect();     // WT CMD_30163
}

QRect TextView::visibleRectFromPosition(long long pos)
{
	// 0x005c1bc0(136B):sendEditor(0x75d4, pos) → toRect
	return sendEditorArg(0x75d4, QVariant(pos)).toRect();    // WT CMD_30164
}

void TextView::wordSeparators(bool /*set*/, const QVariant &separators)
{
	// 0x005c1c66(132B):sendEditor(0x75d5, separators) — 两 moc 记录
	// (argc 1/2)共用一体;set为 moc 克隆的默认实参占位,不下发
	sendEditor(m_result, 0x75d5, QVariant(separators), QVariant()); // WT CMD_30165
}

long long TextView::wordStart(long long pos, bool next)
{
	// 0x005c1d08(124B):sendEditor(0x8da, pos, next) → toLongLong
	return sendEditorArg2(0x8da, QVariant(pos), QVariant(next)).toLongLong(); // SCI 2266
}

long long TextView::wordEnd(long long pos, bool next)
{
	// 0x005c1d9c(124B):sendEditor(0x8db, pos, next) → toLongLong
	return sendEditorArg2(0x8db, QVariant(pos), QVariant(next)).toLongLong(); // SCI 2267
}

int TextView::wrapMode()
{
	// 0x005c1e30(129B):sendEditor(0x75d8) → toInt
	return sendEditorRet(0x75d8).toInt();                    // WT CMD_30168
}

int TextView::zoomFactor()
{
	// 0x005c1ec2(129B):sendEditor(0x946) → toInt
	return sendEditorRet(0x946).toInt();                     // SCI SCI_GETZOOM
}

void TextView::zoomIn()
{
	// 0x005c1f54(109B):sendEditor(0x91d)
	sendEditor(m_result, 0x91d, QVariant(), QVariant());     // SCI SCI_ZOOMIN
}

void TextView::zoomOut()
{
	// 0x005c1fca(109B):sendEditor(0x91e)
	sendEditor(m_result, 0x91e, QVariant(), QVariant());     // SCI SCI_ZOOMOUT
}

// ── 辅助(公有 sendEditor 模板的薄返回包装;体 = sendEditor + m_result 读)──
//   注:0x005c1770 等语料体直接取 sendEditor 的 ret 参;此包装同形。
QVariant TextView::sendEditorRet(uint cmd)
{
	sendEditor(m_result, cmd, QVariant(), QVariant());
	return m_result;
}

QVariant TextView::sendEditorArg(uint cmd, const QVariant &a)
{
	sendEditor(m_result, cmd, a, QVariant());
	return m_result;
}

QVariant TextView::sendEditorArg2(uint cmd, const QVariant &a, const QVariant &b)
{
	sendEditor(m_result, cmd, a, b);
	return m_result;
}

// ── lineFromPoint(FUN_005c19d0,21B)──────────────────────────────
//   line = FUN_005c1936(this, pt)(0x75d0 → toInt);
//   gotoPosition = FUN_005b8626(this, line)(0x75aa 同命令转发)。
void TextView::lineFromPoint(const QVariant &pt)
{
	const int line = sendEditorArg(0x75d0, pt).toInt();   // 0x005c1936
	sendEditor(m_result, 0x75aa, QVariant((long long)line),
	           QVariant());                                // 0x005b8626
}
