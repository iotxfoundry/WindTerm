// 出处:ctor 0x008972f8(79B)真身 / stopAndJoin 0x00897526(36B)真身;
// QMetaObject 元数据(0x011aa2e0)
#include "Search/DirScaner.h"

DirScaner::DirScaner(void *source, QObject *parent)
	: QThread(parent)
	, m_source(source)
{
	// 语料序:写 DirScaner_vtable → +0x10 = 0 → +0x18/+0x20/+0x28 三 QList =
	// shared_null → +0x30 字节 = 0 → +0x34 = 0 → +0x38 = 行源。成员初始化即等价。
}

void DirScaner::stopAndJoin() // 0x00897526
{
	if (m_stopped)
		return;
	m_stopped = true;
	wait(0x7fffffffffffffffUL); // 语料字面量
}

// 路径匹配 0x00897348(476B)引用档:path 归一('\','/')后按 +0x20/+0x28
// QRegExp 表做 lastIndexIn + 斜杠计数匹配,返回排除旗标。
// run 体引用档。
void DirScaner::run()
{
	// cited
}
