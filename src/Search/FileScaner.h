#pragma once

#include <QThread>
#include <QElapsedTimer>
#include <QSharedPointer>

class Grep;

// FileScaner — 文件扫描工人线程(FileGrep 按 idealThreadCount() 派生,
// 优先级 InheritPriority,run 0x00895fea 实读)。
//
// 出处:QMetaObject 0x011aa3a0(class="FileScaner",methods=2,signals=2,
// qmo_extract 实名);qt_metacall 0x00919ede;信号发射 0x00919e68(#0) /
// 0x00919ea2(#1);ctor 0x00885270(60B)真身;
// setLeadingTrailingContext 0x00885304(7B)真身;stopAndJoin 0x0088530c(36B)真身;
// run = FileScaner_vt12 0x00885330(2631B)引用档(下一批真身化);
// 辅助 0x008852ac(88B,emit #1 + 行源登记)引用档。
class FileScaner : public QThread {
	Q_OBJECT

public:
	FileScaner(Grep *config, void *source, QObject *parent = nullptr); // 0x00885270
	void setLeadingTrailingContext(int leading, int trailing);         // 0x00885304
	void stopAndJoin();  // 0x0088530c
	void run() override; // 0x00885330 引用档

signals:
	// 形参类型待对号:发射器 0x00919e68/0x00919ea2 各传 2 个指针参
	// (consumer lambda 0x00895b00/0x00895b60 对第 2 参 dynamic_cast 至
	// 0x011ab390 视图链;调用点 0x008852ac emit 传路径数据指针 + 栈 0 值)。
	void replaceAllInView(void *a1, void *a2); // #0 0x00919e68
	void takeViewSnapshot(void *a1, void *a2); // #1 0x00919ea2

private:
	bool m_stopped = false;   // +0x10(ctor 置 0)
	int m_leading = 0;        // +0x14
	int m_trailing = 0;       // +0x18(ctor 8 字节写 0 覆盖两 int)
	void *m_source = nullptr; // +0x20 行源(ctor 第 3 参)
	Grep *m_config = nullptr; // +0x28(ctor 第 2 参)
};
