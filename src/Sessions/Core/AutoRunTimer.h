#pragma once

// AutoRunTimer — 自动执行(autorun)动作的**定时器 tick**。
//
// 出处:0x00967976(1141B,自由函数,语料名 `autorun_applyTimer`)。
//
// 宿主字段(实读):
//   +0x10 → `QList<QVariantMap>`(动作表)
//   +0x30 → `QTimer`;**`+0x30+0x14`** = 本次 tick 的**已过毫秒数**
//
// 逐句(**倒序**遍历动作表):
//   ① `cond = entry["condition"].toInt()`
//      **只有 `cond == 0` 的项参与计时**;非 0 一律跳过
//      ⇒ `condition` 的 0 = "定时(delay)类动作"。
//   ② `delay = entry["delay"].toInt()`(剩余毫秒)
//   ③ `remaining = delay − 已过毫秒`
//      · `remaining < 1` → **到期**:
//           `entry["delay"] = 0`;
//           `trigger_parseJson(host, entry)` ← **执行动作**;
//           **从动作表里删掉该项**(`QListData::remove`)
//      · 否则 → `entry["delay"] = remaining`,
//               并记下**最小剩余**(初值 −1,取 min)
//   ④ 收尾:
//        有最小剩余(≠ −1) → `timer->start()`(带着最小剩余继续跑)
//        没有            → `timer->stop()` + `timer->setInterval(…)`
//
// ⇒ 五条可复用结论:
//   1. **`condition == 0` 是"定时动作"的判据**,其余值(宏/触发器类)在这条腿上
//      完全不处理 —— 所以同一个动作表可以被两种驱动共用。
//   2. **剩余时间是写回配置里的**(`delay` 字段被就地扣减),
//      不是内存中的独立计时器 ⇒ 关闭程序再打开,未到期的延时**会接着走**。
//   3. **到期动作执行后立刻从表里删除** —— 一次性,不重复触发。
//   4. **倒序遍历 + 中途删除**是刻意的:删掉当前项不影响前面待处理的项。
//   5. **只维护一个 QTimer**,间隔取"最小剩余" —— 单定时器多任务,不是每动作一个定时器。
//
// ⚠ cited:`trigger_parseJson`(动作执行)、`FUN_005a0620`(QList detach)。
//   `+0x30+0x14` 的写入方(谁在每 tick 记录已过毫秒)**未定位**。

void autoRunTimerTick(void *host);
