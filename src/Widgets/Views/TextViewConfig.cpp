// TextViewConfig.cpp —— TextView 37 键会话配置初读真身
// (s_text_alternatingHexColumnColors_5c2196,3367B)。
//
// 语料逐键(param_1 = 视图;每腿 = QVariant 默认值 → sessionOptionGet
// (0x005b56b6,"text." 前缀门)→ 结果转换 → 应用腿):
//
//   key                          默认        转换      应用腿(cited)
//   ──────────────────────────── ────────── ──────── ─────────────────────
//   text.alternatingLineColors   false      toBool   FUN_005bc33c(0x758b)
//   text.alternatingHexColumn…   false      toBool   FUN_005bc3da(0x7599)
//   text.caretBlink              true       toBool   FUN_005bc602(0x7561)
//   text.caretPeriod             0.5        toFloat  FUN_005bc6c0(0x7562)
//   text.caretShape              0          toInt    FUN_005bc758(0x7563)
//   text.caretWidth              1.0        toReal   FUN_005bc814(0x7564)
//   text.charSpaceFactor         1.0        toReal   FUN_005bc8ac(0x7567)
//   text.columnMarkerColumns     ""    →split(',')→JsonArray→toList
//                                                    FUN_005bc948(0x7568)
//   text.columnMarkerStyle       0          toInt    FUN_005bc9ca(0x7569)
//   text.columnMarkerVisible     false      toBool   FUN_005bca64(0x756a)
//   text.eol                     (无)       toInt    FUN_005bcf78(0x7579)
//   text.eolVisible              false      toBool   FUN_005bd03a(0x934)
//   text.hexBase                 16         toInt    FUN_005bd0e8(0x759a)
//   text.hexColumns              16         toInt    FUN_005bd182(0x759b)
//   text.hexDivisionColumns      4          toInt    FUN_005bd21c(0x759c)
//   text.hexGroupChars           1          toInt    FUN_005bd2b6(0x759d)
//   text.hideCursorOnTyping      true       toBool   FUN_005bd458(0x756c)
//   text.highlightCaretLine      true       toBool   FUN_005bd4f6(0x7580)
//   text.indentGuideStyle        0          toInt    FUN_005bd7ee(0x7586)
//   text.indentGuideVisible      false      toBool   FUN_005bd888(0x7587)
//   text.indentSize              4          toInt    FUN_005c1416(0x7585)
//   text.lineSpaceFactor         0.1        toFloat  FUN_005bdb5e(0x758c)
//   text.margins                 (无)→toList        s_text_hiddenMargins_5c207a
//                                 (FUN_005b95b4 全隐 → 逐项 FUN_005bdc2e
//                                  0x7592 → 键值 toStringList → 0x7592)
//   text.multipleCaretEnabled    true       toBool   FUN_005bdd08(0x4ecb)
//   text.tabSize                 4          toInt    FUN_005c1504(0x75c4)
//   (随序)FUN_005bedca(0x4e75 margin face)— 键间固定一步
//   text.useTabPosition          1          toInt    FUN_005c15f2(0x75c5)
//   text.useTabStop              false      toBool   FUN_005befd8(0x75c6)
//   text.virtualSpaceEnabled     false      toBool   FUN_005bf076(0xa24)
//   text.whiteSpaceVisibility    0          toInt    FUN_005bf114(0x7e5)
//   text.wrapColumn              0          toInt    FUN_005bf22a(0x75d9)
//   text.wrapMode                0          toInt    FUN_005bf2c4(0x75da)
//   text.wrapSymbolVisible       false      toBool   FUN_005bf35e(0x75db)
//   text.zoomFactor              0          toInt    FUN_005bf3fc(0x945)
//
// indentSize/tabSize/useTabPosition 三腿在 sendEditor(0x7585/75c4/75c5)
// 返回 toBool 后,若真则重发 (indentSize,useTabPosition,tabSize) 三元组
// (FUN_005c0d8e 0x75c1 / FUN_005b7a54 0x7584 / FUN_005c1384 0x75c2)
// → FUN_008f3954(indentChanged 信号 30 发射)。
//
// ⚠ 应用腿(FUN_005bc33c…005bf3fc)均单命令 sendEditor,体随 0x005b5d68
//   分发面,不重复落 — cited。sessionOptionGet 见 SessionOptGet.h 真身。

#include "Widgets/Views/TextView.h"

#include <QJsonArray>
#include <QStringList>
#include <QVariant>

#include "Editor/Config/SessionOptGet.h"

namespace {

// 语料形态:QVariant(default) + QByteArray(key,-1) + sessionOptionGet
// → 转换。应用腿一律 sendEditor(单命令),view 上直接转发。
QVariant opt(TextView &view, const char *key, const QVariant &dflt)
{
	return sessionOptionGet(&view, QByteArray(key), dflt); // 0x005b56b6 真身
}

// 单命令应用(应用腿 0x005bc33c…005bf3fc 的公共形态)
void apply1(TextView &view, uint cmd, const QVariant &v)
{
	QVariant result;
	view.sendEditor(result, int(cmd), v, QVariant());
}

} // namespace

// 0x005c2196(3367B)真身:37 键依序初读(顺序 = 语料顺序,勿重排)。
void textViewApplySessionOptions(TextView &view)
{
	apply1(view, 0x758b, opt(view, "text.alternatingLineColors", false).toBool());
	apply1(view, 0x7599, opt(view, "text.alternatingHexColumnColors", false).toBool());
	apply1(view, 0x7561, opt(view, "text.caretBlink", true).toBool());
	apply1(view, 0x7562, opt(view, "text.caretPeriod", 0.5).toFloat());
	apply1(view, 0x7563, opt(view, "text.caretShape", 0).toInt());
	apply1(view, 0x7564, opt(view, "text.caretWidth", 1.0).toReal());
	apply1(view, 0x7567, opt(view, "text.charSpaceFactor", 1.0).toReal());

	// text.columnMarkerColumns:toString → split(',',KeepEmpty,CaseSensitive)
	// → QJsonArray::fromStringList → toVariantList(语料三步,0x005c24ca-f9)
	const QString cols = opt(view, "text.columnMarkerColumns", QString()).toString();
	const QVariantList colList = QJsonArray::fromStringList(
	    cols.split(QLatin1Char(','), Qt::KeepEmptyParts)).toVariantList();
	apply1(view, 0x7568, colList);

	apply1(view, 0x7569, opt(view, "text.columnMarkerStyle", 0).toInt());
	apply1(view, 0x756a, opt(view, "text.columnMarkerVisible", false).toBool());
	apply1(view, 0x7579, opt(view, "text.eol", QVariant()).toInt());
	apply1(view, 0x934, opt(view, "text.eolVisible", false).toBool());
	apply1(view, 0x759a, opt(view, "text.hexBase", 0x10).toInt());
	apply1(view, 0x759b, opt(view, "text.hexColumns", 0x10).toInt());
	apply1(view, 0x759c, opt(view, "text.hexDivisionColumns", 4).toInt());
	apply1(view, 0x759d, opt(view, "text.hexGroupChars", 1).toInt());
	apply1(view, 0x756c, opt(view, "text.hideCursorOnTyping", true).toBool());
	apply1(view, 0x7580, opt(view, "text.highlightCaretLine", true).toBool());
	apply1(view, 0x7586, opt(view, "text.indentGuideStyle", 0).toInt());
	apply1(view, 0x7587, opt(view, "text.indentGuideVisible", false).toBool());
	apply1(view, 0x7585, opt(view, "text.indentSize", 4).toInt());
	apply1(view, 0x758c, opt(view, "text.lineSpaceFactor", 0.1).toFloat());

	// text.margins:toList → FUN_005b95b4(全部隐藏)→ 逐项 FUN_005bdc2e
	// (0x7592)→ 键值 toStringList → 0x7592(s_text_hiddenMargins_5c207a)
	const QVariantList margins = opt(view, "text.margins", QVariant()).toList();
	// FUN_005b95b4 / FUN_005bd3d6(0x7592)— cited(键值对表在 5b95b4 内)

	apply1(view, 0x4ecb, opt(view, "text.multipleCaretEnabled", true).toBool());
	apply1(view, 0x75c4, opt(view, "text.tabSize", 4).toInt());
	// 语料固定步:FUN_005bedca(0x4e75 margin face)— cited
	apply1(view, 0x75c5, opt(view, "text.useTabPosition", 1).toInt());
	apply1(view, 0x75c6, opt(view, "text.useTabStop", false).toBool());
	apply1(view, 0xa24, opt(view, "text.virtualSpaceEnabled", false).toBool());
	apply1(view, 0x7e5, opt(view, "text.whiteSpaceVisibility", 0).toInt());
	apply1(view, 0x75d9, opt(view, "text.wrapColumn", 0).toInt());
	apply1(view, 0x75da, opt(view, "text.wrapMode", 0).toInt());
	apply1(view, 0x75db, opt(view, "text.wrapSymbolVisible", false).toBool());
	apply1(view, 0x945, opt(view, "text.zoomFactor", 0).toInt());
}
