#pragma once

// ViewTitleWrap — 视图标题的"换行"更新(薄包装)。
//
// 出处:0x00580112(90B,自由函数,语料名 `view_updateTitleWrap`)。
//
// 逐句:`(view, arg)` → 造一个**空 QString** 作临时参数,
//   调 `FUN_005800b0(view, &临时串, arg)`(真正的更新腿),
//   返回后释放临时串。
//
// ⇒ 结论:**本函数只做"传一个空串过去"**,真正的逻辑在 0x005800b0。
//   空串在这里是"用默认值/不覆盖"的哨兵 —— 同族里应还有一个
//   "带自定义标题"的重载(未在本函数出现)。
//
// ⚠ cited:0x005800b0。

void viewUpdateTitleWrap(void *view, void *arg);
