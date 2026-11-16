#pragma once

#include <QJSValue>
#include <QVariant>

// ItemDecoratorScript — 条目视图的**脚本装饰器**调用(行标题/副标题由 JS 决定)。
//
// 出处:0x0053f14e(901B,自由函数,语料名 `script_callItemDecorator`)。
// 实参:`(view, node, key)`;`node` 是宿主记录:`+0x18` 键表(QStringList)、
// `+0x20` 脚本来源、`+0x28` **已编译函数缓存**。
//
// 逐句:
//   ① 出参初值 = **undefined**(`QJSValue(1)`);没走到调用就原样返回。
//   ② **键过滤**:`node+0x18` 非空且 **不包含 `key`** → 直接返回 undefined
//      (即"只对白名单里的键启用装饰器";表为空 = 全都启用)。
//   ③ `fn = FUN_0053ed3c(view)`(取装饰器);
//      若 `fn` 是 undefined → `FUN_00767a70(&fn, view, node+0x20)` 现编一个,
//      并**写回 `node+0x28` 缓存**(下次不再编)。
//   ④ `fn` 可调用时:
//      取当前行(`currentIndex`),按**三个角色**读同一行数据:
//        **Role 0**      → 属性 `title`
//        **Role 0x101**  → 属性 `subtitle`
//        **Role 0x107**  → 属性 `data`
//      (0x101 / 0x107 = `Qt::UserRole+1` / `+7`,即**自定义角色**)
//      再以 **`(key, model, {title, subtitle, data})`** 三个实参调用 `fn`,
//      返回值就是出参。
//
// ⇒ 四条可复用结论:
//   1. **0x101 / 0x107 是本仓的自定义角色编号**,与 0(DisplayRole)一起构成
//      "标题 / 副标题 / 附加数据"三件套。改角色号必须三处同步。
//   2. **函数是懒编译且缓存在 node+0x28**;但 `FUN_0053ed3c` 每次仍被调一次
//      —— 缓存的是"编好的函数",不是"是否已跳过"。
//   3. **键白名单在 node+0x18**:空表 = 全启用;非空 = 只对列出的键启用。
//      这是"同一装饰器服务多种条目类型"的开关。
//   4. **返回值原样透传 JS 值**(可能是 undefined / 对象 / 字符串),
//      调用方必须自己判类型 —— 本函数不做任何校验或转换。
//
// ⚠ cited:0x0053ed3c(取装饰器)、0x00767a70(编译)、0x0076745c(调用)、
//   0x00582f68(取当前模型)。

QJSValue callItemDecorator(void *view, void *node, const QString &key);
