#pragma once

#include <QString>

class QWidget;

// QuickUuidRun — quick 条目触发执行腿(自由函数;宿主 +0x30 宿主槽)。
//
// 出处:0x0056d890 s_quick_uuid_56d890(1318B,0017.c)真身:
//   QAction::data().toString()(uuid);json 根(FUN_008065a2)遍历:
//   "quick.uuid" 命中 → "quick.type"(FUN_006d09f6 = "Send Text" 比较)
//   → "quick.text";text 空或宿主链无终端(FUN_008cabee→cast 011a7470)
//   则跳过;parent 链找 011ab930(FinderPane 型)→ FUN_008d9764 取活动视图
//   → cast 011abb90;cVar=FUN_0083c538(只读门):假 → FUN_005be77e(可编辑
//   0x7fffffffffffffff)/真 → FUN_00842d34;FUN_005be68c(上限还原);
//   FUN_0083e286(文本注入,cited);setFocus(7)。

// 0x0056d890(1318B)真身(结构级;json/终端链 cited 段见体)。
void quickUuidRun(QWidget *host, const QString &uuid);

// 0x0056de16(90B)真身(triggered 闭包):sender→QAction cast →
//   data().toString() → quickUuidRun(host, uuid)。
void quickUuidTriggered(QWidget *host);
