#pragma once

#include <QThread>

// DirScaner — 目录/文件遍历线程(FileGrep 的 +0x38,run 里先于工人启动,
// 优先级 InheritPriority)。
//
// 出处:QMetaObject 0x011aa2e0(class="DirScaner",qmo_extract 实名,
// qt_metacall 0x00919b88);ctor 0x008972f8(79B)真身;
// 路径匹配 0x00897348(476B)引用档(QRegExp 表匹配,宿主模式项布局待对号);
// stopAndJoin 0x00897526(36B)真身;run 体引用档。
class DirScaner : public QThread {
	Q_OBJECT

public:
	DirScaner(void *source, QObject *parent = nullptr); // 0x008972f8
	void stopAndJoin();  // 0x00897526
	void run() override; // 引用档

private:
	bool m_stopped = false;   // +0x10
	void *m_list18 = nullptr; // +0x18 QList(QRegExp 表,键值类型未定,引用档)
	void *m_list20 = nullptr; // +0x20 QList(路径匹配用,0x00897348 读)
	void *m_list28 = nullptr; // +0x28 QList(路径匹配用,0x00897348 读)
	quint8 m_flags30 = 0;     // +0x30(0x00897348 读 bit)
	uint m_u34 = 0;           // +0x34
	void *m_source = nullptr; // +0x38 行源(ctor 第 2 参,与工人共享)
};
