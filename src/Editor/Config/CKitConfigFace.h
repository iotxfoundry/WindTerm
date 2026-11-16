#pragma once

#include <QString>
#include <QStringList>

// CKitConfigFace — Kit(工作区)配置(**非 QObject**,纯 C++ 类)。
//
// 出处:RTTI "CKitConfig";
// **语料名整族错位,两个 entry 都不是 dtor**:
//   `CKitConfig_dtor`(0x005df820,**11B**)→ 实为 `className()` 类访问器,
//      函数体就一句 `return "Editor";`(注意:返回的是 "Editor",不是 "CKitConfig")
//   `CKitConfig_dtor_deleting`(0x008a94aa,**572B**)→ 实为 **"recent" 列表加载器**
// 判据:前者返回字符串常量;后者首句是 `QByteArray("recent")` 再走
//   `FUN_008a580a(配置节点, "recent")`,完全没有 vptr 复位或 operator_delete。
// ⇒ **本类在这两个 entry 里根本没有暴露析构**,故 sizeof 未知、字段表不可得。
//
// 加载器语义(0x008a94aa 实读):
//   1. `QByteArray("recent")` → `FUN_008a580a(配置对象, "recent")` 取子节点;
//   2. `FUN_008ace58(node)` 取条目数,`for i in 0..n` 逐条取
//      `FUN_008ace52(node)` 的数组元素(**先 detach 再取**,即 Qt 写时复制纪律);
//   3. 结果累积进一个 **QList**(首句 `*param_1 = &QListData::shared_null`);
//   4. 每组元素还要处理两层引用计件 —— 与 Grep / Tools / SshExecutor 同族。
// ⇒ "recent" 是**最近打开的 Kit 列表**,与 CEditorConfig 的
//   "reopen.history"(上限 999)是**两个不同的历史**:一个记 Kit、一个记文件。
//
// ⚠ **一处值得记的坑**:`className()` 返回 "Editor" ——
//   如果按名字去认这个类,会把它当成编辑器配置。**以 RTTI 名 "CKitConfig" 为准。**
class CKitConfigFace {
public:
	CKitConfigFace();
	~CKitConfigFace();

	// 0x005df820(11B)真身:`return "Editor";` —— 类访问器(名字与返回值不符,见注)
	static const char *className();

	// 0x008a94aa(572B)真身:加载 "recent"(最近 Kit)列表
	QStringList loadRecentKits(void *configNode);
};
