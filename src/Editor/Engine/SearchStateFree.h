#pragma once

// SearchStateFree — 编辑器**搜索状态**的释放(顺带给出该对象的完整布局)。
//
// 出处:0x0098abea(576B,自由函数,语料名 `editor_freeSearchState`)。
//
// 逐句:
//   ① `state = ed+0x120`(语料 `param_1[0x24]`);为空 → 跳过;
//   ② 按**固定顺序**释放:
//        `+0x98` 堆对象 → `+0x78` → `+0x60` → `+0x48`
//        → **`+0x40` 的 QList**:逐项 `QStringMatcher` 析构 + `operator_delete(_, **0x418**)`
//        → **`+0x18` 的 QList**:仅 `QListData::dispose`(元素无析构)
//        → **`+0x00` 的 std::string**(引用计数减一,归零才删)
//        → `operator_delete(state, **0xB0**)`
//   ③ `ed+0x120 = nullptr`,继续释放后续字段(本函数只到这一层)。
//
// ⇒ 五条可复用结论:
//   1. **搜索状态 = `ed+0x120`,大小 `0xB0`** —— 一个独立堆对象,不是内嵌。
//   2. **`QStringMatcher` 是 `0x418` 字节** —— Qt 的 QStringMatcher 内部带
//      Boyer-Moore 跳表(256×2 字节 + 折叠表),0x418 与此吻合;
//      每项都是**独立 new** 的,所以必须逐项删。
//   3. **两个 QList 的释放方式不同**:`+0x40` 要逐项析构(元素是裸指针),
//      `+0x18` 只 dispose(Qt 值类型)。混用会漏析构或双重释放。
//   4. **`+0x00` 是旧 COW `std::string`**(引用计数在 `ptr−8`),与全仓结论一致。
//   5. 释放后**把槽清零**(`= 0`)—— 不是野指针,可安全重复调用(第二次直接跳过)。
//
// ⚠ cited:`QStringMatcher` 的析构与 `QListData::dispose` 是 Qt 侧行为,
//   本仓不逆向;`+0x48/+0x60/+0x78/+0x98` 四个堆对象的**类型**未复原
//   (只知道各自 `operator_delete` 单参,即无 size 的数组/单对象删除)。

// 0x0098abea(576B)
void freeSearchState(void *ed);
