#pragma once

#include <QString>

class QWidget;

// EditPanelBehavior — TriggerActionEditPanel 行为族(自由函数;宿主
//   TriggerActionEditPanelFace:flags 槽 +0x30、编辑件槽 +0x38/+0x40、
//   +0x48 bool×2、+0x50/+0x58/+0x60 QString、+0x68 kind)。
//
// 出处(真身):
//   0x0056325c s_king__visible_56325c(1268B)init — 造 0x38 编辑件 + 四路旗标接线
//     + keyGuard hash(DAT_00c8a2b0 = {0x1000001,0x1000002})+ 装配腿;
//   0x005637d0 editor_lines_dedup(1488B)— toPlainText→toUtf8→正则面换算 →
//     组名表 → 排序去重 → 与 +0x50 比对 → 信号 #0/#1(namedCaptureGroupsChanged /
//     regexValidated);
//   0x00562fa8(376B)JS 校验 — 旗标 0x1000 门 + 向上找 JsEngine → runScript;
//   0x00562ede(194B)错误 tooltip — cursorRect+showText/tooltip/property/refresh;
//   0x00563135/0x00563188(83B×2)— 信号 0xe/0xf 回调(placeholder+校验+update);
//   0x005631dc/0x0056321c(63B×2)— +0x58/+0x60 写入(旗标 0x800/0x1000 → 占位);
//   0x00562be2(314B)/0x00562a30(425B)— keyGuard hash 建/清(语料 QHash 面);
//   0x00562d1c(94B)keyEvent — hash 命中 → 事件位清(吞键);
//   0x00562a02(46B)PlainTextEdit ctor(基件,EditorParts.h 已落类)。

// 0x0056325c(1268B)真身(结构级;json/hash cited 段见体)。
void editPanelInit(void *panel);
// 0x005637d0(1488B)真身。
void editPanelDedupCaptures(void *panel);
// 0x00562fa8(376B)真身。
void editPanelValidateJs(void *panel);
// 0x00562ede(194B)真身。
void editPanelShowError(void *panel, const QString &text);
// 0x00563135(83B)真身(信号 idx 0xe 回调)。
void editPanelOnTextToggled(void *panel, bool checked);
// 0x00563188(83B)真身(信号 idx 0xf 回调)。
void editPanelOnScriptToggled(void *panel, bool checked);
// 0x005631dc(63B)真身(+0x58 写入)。
void editPanelSetPlaceholder(void *panel, const QString &text);
// 0x0056321c(63B)真身(+0x60 写入)。
void editPanelSetScript(void *panel, const QString &text);
// 0x00562d1c(94B)真身(keyGuard 吞键;vtable 面 0xc34130 引用,cited)。
void editPanelKeyEvent(void *panel, QKeyEvent *event);
