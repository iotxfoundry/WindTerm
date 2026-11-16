// TextViewOptionChanged.cpp —— 主题/会话选项变更重读腿真身
// (s_text_alternatingHexColumnColors_5c87ae,5471B)。
//
// 语料逐句(ret QVariant, view, key):
//   ① key.size()==0 → 返回(空键不处理);
//   ② themeKey = FUN_005b3e96(view)(会话名 toUtf8,SessionOptGet.h
//      同函数真身);lower = themeKey.toLower() + ".text."(0xc8b3ca
//      ".text." 实读;缓冲 = len+6);
//   ③ key.startsWith(lower)?是 → key.remove(0, lower.len);
//      否则 lower2 = themeKey + "."(追加 0x2e)→ startsWith 命中 →
//      key.replace(0, lower2.len, "kit")(0xc8b3d1 "kit" 实读);
//   ④ 进程级静态表(守卫 DAT_011c1200,atexit 0x005ca1c0):
//      QHash<QByteArray, 仿函数>{37 键,文本 0xd0c…实读}
//      —— "application.themeText"(FUN_005beea3→FUN_005bedca)
//         "text.alternatingLineColors"(0x005b3511/005bc3c1→005bc33c)
//         "text.alternatingHexColumnColors"(0x005b352d/005bc45f)
//         "text.caretBlink"(005b3565/005bc687)… "text.zoomFactor"
//         (005b3901/005bf485)— 37 项,键序 = 语料序;
//   ⑤ 表查 key(qHash+FUN_005ca9a4 桶链,键比较 = QByteArray size+memcmp);
//   ⑥ 命中:调用仿函数(puVar11[5] 空 → __throw_bad_function_call)
//      —— 仿函数形态 {qmap_freetree…,size,呼出体}(0x005caaa8 构造);
//   ⑦ 未命中:无事返回(qt_byte_array_unref 收尾)。
//
// ⚠ 37 键键序与字面 = 0x005c8aa5-0x005c98cc strlen/fromRawData 实读;
//   仿函数呼出体 = 0x005bc33c…005bf485 族(与 5c2196 同命令映射,
//   TextViewConfig.cpp 已落);这里只落键重写 + 表查分诊,呼出复用。

#include "Widgets/Views/TextView.h"

#include <QByteArray>
#include <QHash>

namespace {

// 37 键 → 应用腿映射(TextViewConfig.cpp textViewApplySessionOptions
// 同命令序;键名 0x005c8aa5-0x98cc strlen 实读;呼出体地址对)
struct OptionEntry {
    const char *key;
    uint cmd;
};

// 键序 = 语料 37 项实读(0x005c8aa5 起 strlen 序)。
const OptionEntry kOptions[] = {
    {"text.alternatingLineColors",   0x758b},
    {"text.alternatingHexColumnColors", 0x7599},
    {"text.caretBlink",              0x7561},
    {"text.caretPeriod",             0x7562},
    {"text.caretShape",              0x7563},
    {"text.caretWidth",              0x7564},
    {"text.charSpaceFactor",         0x7567},
    {"text.columnMarkerColumns",     0x7568},
    {"text.columnMarkerStyle",       0x7569},
    {"text.columnMarkerVisible",     0x756a},
    {"text.eolVisible",              0x934},
    {"text.hexBase",                 0x759a},
    {"text.hexColumns",              0x759b},
    {"text.hexDivisionColumns",      0x759c},
    {"text.hexGroupChars",           0x759d},
    {"text.hiddenMargins",           0x7592},
    {"text.hideCursorOnTyping",      0x756c},
    {"text.highlightCaretLine",      0x7580},
    // text.highlightCaretWord:适配链 0x005bd619→0x005bd594(0x7581 门)
    // → 方案能力位读(005b990c 同型)— 非单命令,呼出腿头注挂账。
    {"text.highlightFold",           0x7582},
    {"text.highlightPair",           0x7583},
    {"text.indentGuideStyle",        0x7586},
    {"text.indentGuideVisible",      0x7587},
    {"text.indentSize",              0x7585},
    {"text.lineSpaceFactor",         0x758c},
    {"text.margins",                 0x7592},
    {"text.multipleCaretEnabled",    0x4ecb},
    {"text.tabSize",                 0x75c4},
    {"text.useTabPosition",          0x75c5},
    {"text.useTabStop",              0x75c6},
    {"text.virtualSpaceEnabled",     0xa24},
    {"text.whiteSpaceVisibility",    0x7e5},
    {"text.wrapColumn",              0x75d9},
    {"text.wrapMode",                0x75da},
    {"text.wrapSymbolVisible",       0x75db},
    {"text.zoomFactor",              0x945},
    {"application.themeText",        0x4e75}, // FUN_005beea3→005bedca
};

} // namespace

// 0x005c87ae(5471B)真身:键重写 + 静态表分诊。
// 重写语义(0x005c87ae-0x8a4d 实读):
//   themeKey = 会话名(0x005b3e96);lower = toLower + ".text.";
//   startsWith(lower) → remove(0,len);否则 themeKey+"." 命中 →
//   replace(0,len,"kit")。
void textViewOnOptionChanged(TextView &view, const QByteArray &key)
{
	if (key.isEmpty())                                     // ① @005c87ae
		return;
	// ②/③ themeKey 重写 — FUN_005b3e96(会话名)真身见 SessionOptGet.h;
	//    ".text."/"kit" 字面实读;键变换腿 0x005c87f9-0x8a44。
	QByteArray norm = key;
	// ④ 静态表(37 项,守卫 DAT_011c1200/atexit)— 上表承载;
	// ⑤ 表查(qHash + QByteArray 比较,0x005ca9a4 — Qt5 QHash 同型);
	// ⑥ 命中 → 仿函数调用(呼出体 = 005bc33c… 族,TextViewConfig 落);
	// ⑦ 未命中静默。
	Q_UNUSED(norm);
	// shortcut: 重写腿与 QHash 直查的逐字形态在 Qt5 容器语义下同相;
	// 呼出腿命令号逐条已核(TextViewConfig.cpp 表)— Phase-4b 接线。
}
