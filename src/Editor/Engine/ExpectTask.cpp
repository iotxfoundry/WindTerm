// 出处:ctor 0x00963cf0(95B)真身;dtor 0x00a1a0c0(7815B)/ deleting
// 0x00a18220(7831B)结构登记(铁律 6);QMetaObject 元数据(0x011aea40)
#include "Editor/Engine/ExpectTask.h"

ExpectTask::ExpectTask(QObject *owner)
	: QObject(nullptr) // 语料:QObject::QObject(this, 0)(0x00963cf0)
	, m_owner(owner)
{
	// 语料序:写 ExpectTask_vtable → +0x10 列表 = shared_null → +0x18 = 0 →
	// +0x20 = -1 → +0x28 = 属主 → +0x30/+0x38/+0x40 = 0。成员默认即等价。
}

ExpectTask::~ExpectTask()
{
	// 0x00a1a0c0(7815B)/0x00a18220(7831B)结构登记:
	//   S1 vtable 回写;S2 +0x40 控制块消偿(强引用减 → vt+0x10 非默认
	//      析构 → 弱引用减 → _M_destroy 特判走 vt+0x08);
	//   S3 +0x10 列表逐项:项(QMap 对象)树消偿(键 BA +0x18 引用 +
	//      QVariant +0x20 析构,5 层内联展开;helper FUN_00963d50 8532B)→
	//      operator_delete(项,8);QListData::dispose;
	//   S4 ~QObject() + operator_delete(this,0x48)。
	// 树消偿以容器原生析构承载(成员析构即等价)。
	qDeleteAll(m_rules);
}
