#pragma once

#include <QIcon>

// IconFactory — 从主题 SVG 里按**元素名**渲染图标(保比例、透明底、开启抗锯齿)。
//
// 出处(两个,本批真身):
//   0x007572ac(769B)`King::iconFactory`          —— SVG 渲染成 QIcon
//   0x006a872d(420B)`King::applyMenuShortcut`    —— 菜单动作的快捷键套用
//
// ── 0x007572ac(769B)iconFactory ──
//   逐句:`(themeHost, name, sizePair)` → QIcon
//     ① `resolveIconPaths(themeHost, name)` → `loadIconTheme(...)` 得到 **QSvgRenderer**;
//     ② **SVG 里必须存在名字等于 `name` 的元素**(`elementExists(name)`):
//        取 `boundsOnElement(name)` 算**宽高比**;
//     ③ 尺寸:请求的 `w` 或 `h` **< 1 → 默认 32×32**;
//     ④ **保比例**:`ratio < 1` → `(w*ratio, h)`,否则 `(w, h*ratio)`;
//     ⑤ 画布先 `fill(QColor(0x13))` —— **0x13 = `Qt::transparent`**;
//     ⑥ `QPainter::setRenderHints(5, 1)` —— **5 = Antialiasing|SmoothPixmapTransform**;
//     ⑦ 元素有内容 → 只渲染该元素;否则整幅渲染;
//     ⑧ pixmap 非空 → `QIcon(pixmap)`,否则**空 QIcon**(不报错)。
//   ⇒ 四条:
//     1. **图标 = SVG 里的具名元素**,不是整张图;名字对不上就得到空图标。
//     2. **默认 32×32** 是硬编码兜底,不是从主题里读。
//     3. 背景**透明**、**开抗锯齿**且开平滑缩放 —— 所以图标缩放不会糊边。
//     4. 失败路径**静默返回空 QIcon**,与全线容错风格一致。
//
// ── 0x006a872d(420B)applyMenuShortcut ──
//   `(eventType, ctx)`:`type 0` → 删 `ctx`(0x30,一次性对象);
//   `type 1` → ① `FUN_0056672a(menu, flag, 0, 0)`;
//     ② 沿父链 `dynamic_cast` 找面板;取 `mainPane_currentWidgetCast`;
//     ③ 读动作 id **`"Terminal.ManageTunnels"`**(字面实读,`FUN_00767b36`);
//     ④ 命中 → `mode = King::resolveKeyMode(面板, 1)`;
//        `seq = King::buildKeySequence(对象, 动作, mode)` → `action->setShortcut(seq)`。
//   ⇒ 两条:
//     1. **快捷键是"运行时算出来的"**(按当前 key mode),不是配置里写死的串。
//     2. `"Terminal.ManageTunnels"` 是菜单动作**按 id 取**的实例 ——
//        说明动作表以**点分 id** 为键。

// 0x007572ac(769B)
QIcon iconFromThemeSvg(void *themeHost, const QString &elementName, int w, int h);

// 0x006a872d(420B)
void applyMenuShortcut(int eventType, void *ctx);
