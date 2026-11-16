
// ───────── 收口(2026-11-16)─────────
// QMetaObject 0x011a9940:**methods=0 / signals=0** ⇒ 0 条自有信号槽。
// dtor 0x00918aaa(76B)真身:唯一字段 **+0x18 QString** 减引用 →
//   QProcess 析构。
// deleting 0x00918a58(82B)真身:operator_delete(_, **0x20**)。
// 0x18 + 8 = 0x20 = sizeof ⇒ 自洽,确认只有一个字段。
// metaObject 0x009189f8 / metacast 0x00918a10。
