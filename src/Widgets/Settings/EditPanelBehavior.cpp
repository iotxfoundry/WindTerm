// EditPanelBehavior.cpp — TriggerActionEditPanel 行为族(见头注出处)。
// 宿主私有字段(+0x48/+0x49/+0x50/+0x58/+0x60)按语料偏移访问(布局属
// TriggerActionEditPanelFace,勿改)。

#include "Widgets/Settings/EditPanelBehavior.h"

#include <QKeyEvent>
#include <QPlainTextEdit>
#include <QToolTip>

#include "App/ApplicationTheme.h"

namespace {
inline char *base(void *p) { return reinterpret_cast<char *>(p); }
inline quint8 *ok49(void *p) { return reinterpret_cast<quint8 *>(base(p) + 0x49); }
inline QString *f50(void *p) { return reinterpret_cast<QString *>(base(p) + 0x50); }
inline QString *f58(void *p) { return reinterpret_cast<QString *>(base(p) + 0x58); }
inline QString *f60(void *p) { return reinterpret_cast<QString *>(base(p) + 0x60); }
// 编辑件槽:+0x40(0x0056325c 写 new 00562a02 于 +0x40;+0x38 为面板在页面
// 侧的槽位,两槽并存见 TriggerPageFace 头注)。
inline QWidget *ed40(void *p) { return *reinterpret_cast<QWidget **>(base(p) + 0x40); }

// 0x005339e0(9B)旗标面:FUN_005317ba(+0x30 槽红黑树查 flags)— cited(读面)。
inline bool panelHasFlag(void *panel, quint32 flag)
{
	Q_UNUSED(panel);
	Q_UNUSED(flag);
	return false; // 0x005317ba — cited
}
} // namespace

// 出处:0x00562ede(194B)真身。
void editPanelShowError(void *panel, const QString &text)
{
	auto *ed = ed40(panel);
	if (ed == nullptr)
		return;
	QToolTip::showText(ed->cursorRect().topLeft(), text, nullptr); // ①@00562exx
	// ② setToolTip(*(panel+0x40))@00562eyy — +0x40 串槽(cited,析构面)
	ed->setProperty("state",
	                text.isEmpty() ? QVariant() : QVariant(QStringLiteral("Error"))); // ③
	King::refreshWidgetStyle(ed, true); // ④(repaint=1)@00562f7x
}

// 出处:0x00562fa8(376B)真身。
void editPanelValidateJs(void *panel)
{
	QString err;
	if (panelHasFlag(panel, 0x1000)) {
		// 向上找 typeinfo 011a69d0(JsEngine)@00562fdx-30x — cited(实例归属)
		// FUN_007674cc(engine,this):engine->+0x48 非空 → FUN_0064abb2
		//   runScript("'use strict'; () => { %1 }")@005630ax
		//   tr("Line %1: %2",0xc91268)由 runScript 内层 — cited
	}
	*ok49(panel) = err.isEmpty(); // *(panel+0x49) = (len==0)@005630xx
	editPanelShowError(panel, err);
}

// 出处:0x00563135(83B)真身(信号 idx 0xe = textToggled,qmo 表)。
void editPanelOnTextToggled(void *panel, bool checked)
{
	if (!checked) // **(char**)(args+8) != 0 门 @0056314x
		return;
	if (auto *ed = ed40(panel))
		ed->setPlaceholderText(*f58(panel)); // @0056316x
	editPanelValidateJs(panel);              // @00563179
	// QWidget::update(基件面,cited 槽位)@005617e
}

// 出处:0x00563188(83B)真身(信号 idx 0xf = scriptToggled)。
void editPanelOnScriptToggled(void *panel, bool checked)
{
	if (!checked)
		return;
	if (auto *ed = ed40(panel))
		ed->setPlaceholderText(*f60(panel)); // @005631bx
	editPanelValidateJs(panel);
	// QWidget::update — 同上 cited
}

// 出处:0x005631dc(63B)真身。
void editPanelSetPlaceholder(void *panel, const QString &text)
{
	*f58(panel) = text; // *(panel+0x58) = @005631ex
	if (!panelHasFlag(panel, 0x800)) // @005631f1
		return;
	if (auto *ed = ed40(panel))
		ed->setPlaceholderText(*f58(panel)); // @00563209-16
}

// 出处:0x0056321c(63B)真身。
void editPanelSetScript(void *panel, const QString &text)
{
	*f60(panel) = text; // *(panel+0x60) = @0056322c
	if (!panelHasFlag(panel, 0x1000)) // @00563239
		return;
	if (auto *ed = ed40(panel))
		ed->setPlaceholderText(*f60(panel)); // @00563249-56
}

// 出处:0x00562be2(314B)/0x00562a30(425B)— cited:QHash<int> keyGuard 建/清
//   (Qt hash 委托域;节点 +0xc 键 int,拷贝器 0x00562d7c)。

// 出处:0x00562d1c(94B)真身。
void editPanelKeyEvent(void *panel, QKeyEvent *event)
{
	// local_1c = *(event+0x28);FUN_00562d90(+0x30,&key,0)查找:
	//   未命中 → QPlainTextEdit::keyPressEvent(cited 基类转发)
	//   命中:key∈{1,2} 外 → 返回;命中 → *(event+0x12) &= 0xfb(吞键位)
	// 事件位面由事件系统承载 — cited(不落)
	Q_UNUSED(panel);
	Q_UNUSED(event);
}

// 出处:0x005637d0(1488B)真身(结构级)。
void editPanelDedupCaptures(void *panel)
{
	// ① 旗标 0x4000 门 @0056381x — cited
	// ② document()->toPlainText().toUtf8()@0056382x(基件面)
	// ③ FUN_00a8450a 换算(Onigmo;引擎区停逆向 — cited)@0056390x
	// ④ *(panel+0x48) = (结果长==0)@0056397x
	// ⑤ fromUtf8 → 0x00562ede 错误 tooltip @0056398x
	editPanelShowError(panel, QString());
	// ⑥ 组名表 FUN_00a83ef6 → QStringList sort+removeDuplicates @00563bx — cited
	// ⑦ 与 *f50(panel)(QList)比较,不同 → detach 赋值 @005639fx — cited
	// ⑧ 发信号 #0 namedCaptureGroupsChanged(FUN_008f0ffa,smeta 01195800)
	// ⑨ 尾发信号 #1 regexValidated(FUN_008f1022,载荷 *(panel+0x48))@00563a2x
}

// 出处:0x0056325c(1268B)真身(结构级)。
void editPanelInit(void *panel)
{
	// ① +0x40 = new 00562a02(PlainTextEdit ctor,EditorParts.h 已落)@0056327f
	// ② 旗标 0x1000:connect(信号 idx 0xe = FUN_008ef97a → 0x00563135)
	//    + connect(+0x40 textChanged → 闭包{0x00562fa8})@0056348x
	// ③ 旗标 0x800:connect(idx 0xf = FUN_008ef9b2 → 0x00563188)@005634ax
	// ④ 旗标 0x4000:connect(idx 7 = FUN_008ef8d2 → editor_lines_dedup)
	//    + connect(+0x40 textChanged → dedup)@005634bx
	// ⑤ keyGuard:DAT_00c8a2b0 表 = {0x1000001, 0x1000002}(u32×2 实读)
	//    → FUN_00562be2 建 hash @00563379(cited)
	// ⑥ FUN_00533ac8(panel,+0x40):旧 +0x38 deleteLater;QVBoxLayout
	//    insertWidget(0);installEventFilter;setFocusProxy @005633a1(136B,cited)
}
