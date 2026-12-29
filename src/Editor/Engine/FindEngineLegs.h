#pragma once

#include <QVariant>

class KitView;
class QObject;

// FindEngineLegs —— 引擎链腿(KitWindow 信号发射器 ×3 + 视图/组 QVariant 装配 ×2)。
//
// 宿主判定(批519 实证):发射器三件皆为
//   QMetaObject::activate(emitter,&PTR_staticMetaObject_011ab660,idx,args)
// —— smeta 0x011ab660 = KitWindow(RTTI 0x011ab390 = "9KitWindow" od 实读;
//   13 信号名 KitWindowFace.h 元对象 API 面串表实读:0 doSearch …
//   6 viewClosing / 7 viewClosed / 11 viewRemoved)。TextView.h 记为
//   "find-engine 属主"的 0x011ab390 即 KitWindow(同 typeinfo)。
// KitWindowFace.h 非本车道写域且其 signals 段未声明(Q_OBJECT 缺,
//   13 信号仅注释契约)→ 发射器落为文件级真身壳:签名/索引/实参布局
//   钉死(串表实名,非自造),activate 体 cited 待 face 声明后回填。
//
// 出处总表:
//   engineViewVariant        0x008a067e(798B,decomp-part-0027.c:56973)
//   engineGroupVariant       FUN_0089e148(350B,decomp-part-0027.c:55633)
//   kitWindowEmitViewClosing FUN_0091b2a4(42B,decomp-part-0030.c:11530)
//   kitWindowEmitViewClosed  FUN_0091b2ce(42B,decomp-part-0030.c:11545)
//   kitWindowEmitViewRemoved FUN_0091b376(47B,decomp-part-0030.c:11605)
// 消费面:KitView::close(0x008c5c16)/ MuxPaneGroup::closePane(0x008bbe50);
//   同族发射器 0x0091b198(doSearch,信号0)/ 0x0091b1d2…(信号1..5,
//   8..12)同 smeta,归 KitWindowFace 属主批,本文件不展开。

QVariant engineViewVariant(const KitView *view); // 0x008a067e(视图三分支装配)
QVariant engineGroupVariant(void *group);        // FUN_0089e148(KitGroup smeta 包装)

// —— KitWindow 信号发射器(签名 = 语料实参布局;0x011ab660 smeta)——
void kitWindowEmitViewClosing(QObject *kitWindow, const QVariant &view); // FUN_0091b2a4(信号6)
void kitWindowEmitViewClosed(QObject *kitWindow, const QVariant &view);  // FUN_0091b2ce(信号7)
void kitWindowEmitViewRemoved(QObject *kitWindow, const QVariant &view,
                              const QVariant &group);                    // FUN_0091b376(信号11)
