#pragma once

#include <QString>
#include <QWidget>

class QAction;

// QuickBarMenu — QuickBar 菜单/对话框槽族(自由函数;宿主 QuickBarFace 字段:
//   +0x30 宿主 + +0x38 布局 + +0x58 QMenu* + +0x68 QStringList 显示组)。
//
// 出处(真身):
//   0x0056efde(265B)开 QuickDialog — new QuickDialog(0xc0)+ finished 接线;
//   0x00570970(164B)移除项 — json 增删 + 保存 + 刷新;
//   0x005708b5(179B)finished 槽 — code==1 且列表空 → append(currentText);
//   0x005708ad/0x00570ac8/0x00570ad0(各 8B)thunk — 仅调刷新主腿;
//   0x0056f17d(92B)/0x00570a24(92B)闭包 — 默认实参转发(带 QString 删);

// 0x0056efde(265B)真身:openQuickDialog — new QuickDialogFace(0xc0,
//   FUN_006d3630 ctor);connect finished→0x005708b5 闭包;参数 text 空 →
//   +0x68 首项 setCurrentText(FUN_006d0afc),非空 → s_quick_group_6d0dee
//   (按组定位);尾 vt+0x1a0 虚调(≈show)。
void quickBarOpenDialog(QWidget *quickbar, const QString &text);

// 0x00570970(164B)真身:removeQuickItem — quickJson(DAT_011c2200 →
//   FUN_008065a2)→ s_quick_uuid_806612(uuid 查下标,命中 -1 直返)→
//   json_value_remove_take → 保存(FUN_00806700 = /quickbar.config)→
//   刷新主腿(0x0056f866)。配置面未建模 — cited。
void quickBarRemoveItem(QWidget *quickbar, const QString &uuid);

// 0x005708b5(179B)真身:QuickDialog finished(int code) 槽 —
//   code != 1 直返;+0x68 空(build +0x68 begin==end 相等,@5708ff
//   cmp 0xc/0x8 实读)→ currentText(FUN_006d0408)append 到 +0x68;
//   尾刷新主腿。
void quickDialogOnFinished(QWidget *quickbar, void *dialog, int code);

// 0x005708ad / 0x00570ac8 / 0x00570ad0(各 8B)thunk 真身:调刷新主腿
//   s_king__config_56f866(*param_2)。刷新主腿本体未转写 — 调用点以
//   quickBarRefresh() 承接(见 QuickBarRefresh.h)。
void quickBarRefreshThunk(QWidget *quickbar);

// 0x0056f0ef(128B)真身(闭包):空串出参 → openQuickDialog(host,"")。
void quickBarOpenDialogEmpty(QWidget *quickbar);
