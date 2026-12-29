// 出处:ctor 0x00885270(60B)真身 / setLeadingTrailingContext 0x00885304(7B)真身 /
// stopAndJoin 0x0088530c(36B)真身;QMetaObject 元数据(0x011aa3a0)
#include "Search/FileScaner.h"
#include "Search/Grep.h"

FileScaner::FileScaner(Grep *config, void *source, QObject *parent)
	: QThread(parent)
	, m_source(source)
	, m_config(config)
{
	// 语料序:写 FileScaner_vtable → +0x10 = 0 → +0x14/+0x18(8 字节)清 0
	// → +0x20 = 行源 → +0x28 = 配置。成员初始化即等价。
}

void FileScaner::setLeadingTrailingContext(int leading, int trailing) // 0x00885304
{
	m_leading = leading;   // +0x14
	m_trailing = trailing; // +0x18
}

void FileScaner::stopAndJoin() // 0x0088530c
{
	if (m_stopped)
		return;
	m_stopped = true;
	wait(0x7fffffffffffffffUL); // 语料字面量(0x0088531e)
}

// run 0x00885330(2631B)引用档 —— 逐行 QRegExp 匹配主体,下一批真身化。
// FUN_008852ac(88B)引用档:emit takeViewSnapshot(路径数据指针, 0) 后经
// FUN_00881692/FUN_00881754 向行源登记。
void FileScaner::run()
{
	// 00885330 — cited
}
