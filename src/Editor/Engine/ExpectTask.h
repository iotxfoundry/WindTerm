#pragma once

#include <QObject>
#include <QList>
#include <QVariant>
#include <QMap>

// ExpectTask — 编辑器 expect/自动化任务(0x48B,0x753a 链接目标注册消费)。
//
// 出处:QMetaObject 0x011aea40(class="ExpectTask",methods=0/signals=0/props=0);
// metacast 0x00a181d2(66B)/ metacall 0x00a18214(5B 纯转发);
// ctor 0x00963cf0(95B)真身;dtor 0x00a1a0c0(7815B)/ deleting 0x00a18220
// (7831B,尾 operator_delete(_,0x48) → sizeof=0x48)—— 两体 ~95% 为
// +0x10 列表逐项 QMap<QString,QVariant> 树的 5 层内联消偿展开
// (铁律 6:只登记结构,见 ExpectTaskDtor 注记);
// 列表消偿 helper FUN_00963d50(8532B,同型展开)。
//
// 字段(ctor 实读):+0x10 QList<QMap*>(expect 规则表,项 8 字节 =
// 独立 QMap 对象,operator_delete(_,8) 逐个删);+0x18 = 0;+0x20 = -1;
// +0x28 = 属主对象;+0x30/+0x38 = 0;+0x40 = shared_ptr 控制块
// (dtor:_Sp_counted_base 强/弱两段消偿,_M_destroy 特判)。
//
// 消费点:FUN_0092ed32(430B,编辑器命令 0x753a = 链接目标注册,
// EditorEngine.cpp:1707 锚):状态门 +0x2c0/0x2c8/0x2d0 → new ExpectTask(0x48)
// → QtSharedPointer::getAndRef 存 +0x2c8 → trigger_fire(任务, 参数表);
// 随后按参数表 "type" 键 == 7 分支走 FUN_0092e708。
class ExpectTask : public QObject {
	Q_OBJECT

public:
	explicit ExpectTask(QObject *owner); // 0x00963cf0
	~ExpectTask() override;              // 0x00a1a0c0(结构登记)

private:
	QList<QMap<QString, QVariant> *> m_rules; // +0x10(项 8 字节独立 QMap)
	void *m_p18 = nullptr;                    // +0x18
	qint64 m_i20 = -1;                        // +0x20
	QObject *m_owner = nullptr;               // +0x28
	void *m_p30 = nullptr;                    // +0x30
	void *m_p38 = nullptr;                    // +0x38
	void *m_holder40 = nullptr;               // +0x40(shared_ptr 控制块,dtor 消偿)
};
