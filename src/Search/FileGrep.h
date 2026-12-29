#pragma once

#include <QThread>
#include <QElapsedTimer>
#include <QByteArray>
#include <QSharedPointer>
#include <vector>

class Grep;
class FileScaner;

// FileGrep — 文件内搜索驱动线程(QThread 派生)。
//
// 出处:QMetaObject 0x011aac40(class="FileGrep",methods=1,signal #0 found);
// qt_metacast 0x0091a45c → QThread::qt_metacast(基类 QThread);
// ctor 0x00896d7a(759B)真身;dtor 0x00895bce(424B)真身 / deleting
// 0x00895d76(23B,operator_delete(_,0x58) → sizeof=0x58);
// run = FileGrep_vt12 0x00895fea(3185B)真身;
// setLeadingTrailingContext 0x00896ce6(61B)真身;stop 0x00896d24(86B)真身;
// emitFound 0x00895d8e(167B)真身;信号发射 0x0091a3f8;
// onFinished 0x00895e46(396B)真身(ctor 经 connectImpl 连自身 QThread::finished,
// type=0);消费点 = s_grep_trailingContextLines 0x005eac66。
//
// 组成(ctor 实读):DirScaner(+0x38,ctor 0x008972f8)+ idealThreadCount() 个
// FileScaner 工人(+0x40 std::vector,ctor 0x00885270,两信号 functor 连接
// connectImpl type=3 = BlockingQueuedConnection,槽体 0x00895b00/0x00895b60)
// + 共享行源(+0x28,0x38 字节自旋锁工作队列,ctor 0x00884484,宿主类未定名)
// + Grep* 配置(+0x20)+ QElapsedTimer(+0x30,operator_new(0x10))。
class FileGrep : public QThread {
	Q_OBJECT

public:
	// groups = 组名 QHash<QString,?>(s_grep_trailingContextLines 0x005eac66
	// 以小写组名建表;值类型未定,引用档)。
	explicit FileGrep(Grep *config, void *groups, QObject *parent = nullptr); // 0x00896d7a
	~FileGrep() override; // 0x00895bce

	void run() override;  // 0x00895fea
	void setLeadingTrailingContext(int leading, int trailing); // 0x00896ce6
	void stop();          // 0x00896d24

signals:
	// #0 found(activate 0x0091a3f8,单参):语料为 0x10 字节持有体
	// (0x0088941a 初始化 + 0x00889566 拷入)+ 0x18 引用计数控制块
	// (清理器 0x00897091,ref 1/1)——按共享 QByteArray 持有建模;
	// consumer 0x005e9500 解两层指针取值。
	void found(QSharedPointer<QByteArray> chunk);

private slots:
	void onFinished(); // 0x00895e46

private:
	void emitFound(const QByteArray &chunk); // 0x00895d8e

	bool m_cancelled = false;         // +0x10(stop 置 1,run 循环判)
	QByteArray m_buffer;              // +0x18 输出缓冲
	Grep *m_config = nullptr;         // +0x20
	void *m_source = nullptr;         // +0x28 行源(宿主类未定名)
	QElapsedTimer *m_timer = nullptr; // +0x30(operator_new(0x10),dtor operator_delete(_,0x10))
	DirScaner *m_dirScaner = nullptr; // +0x38
	std::vector<FileScaner *> m_workers; // +0x40 begin / +0x48 end / +0x50 cap(ctor 0,0,0)
};
