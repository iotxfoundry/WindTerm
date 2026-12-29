// 出处:ctor 0x00896d7a(759B)真身;run 0x00895fea(3185B)真身;
// setLeadingTrailingContext 0x00896ce6(61B)真身;stop 0x00896d24(86B)真身;
// emitFound 0x00895d8e(167B)真身;onFinished 0x00895e46(396B)真身;
// dtor 0x00895bce(424B)真身
#include "Search/FileGrep.h"
#include "Search/Grep.h"
#include "Search/FileScaner.h"
#include "Search/DirScaner.h"

// ---- 行源(0x38 字节自旋锁工作队列;宿主类未定名,引用档) ----
// 语料:ctor 0x00884484(175B,+0x00 自旋字节 / +0x08 配置 / +0x18 QList
// 工作项 / +0x20 组名 QHash detach(FUN_00570c00 克隆)/ +0x14 bool /
// +0x28/+0x2c/+0x30 计数)。hasNext 0x008843ec(23B)真身转写于下方;
// 认领 0x0088488e(223B,自旋 3→yield 13→nanosleep 100ns/10μs 退避)与
// 取行 0x00884972(804B)引用档,随宿主类开批收口。
static void *createSource(Grep *config, void *groups) // 0x00884484 引用档
{
	(void)config;
	(void)groups;
	return nullptr; // 00884484 — cited
}

static bool sourceHasNext(void *src) // 0x008843ec(23B)真身
{
	char *p = static_cast<char *>(src);
	if (p[0x14] == '\0')
		return true;
	int v;
	__builtin_memcpy(&v, p + 0x2c, sizeof(v));
	return v != 0;
}

static bool sourceClaim(void *src) // 0x0088488e(223B)引用档
{
	(void)src;
	return false; // 0088488e — cited
}

static void sourceTakeLine(void *src, QByteArray *out) // 0x00884972(804B)引用档
{
	(void)src;
	(void)out; // 00884972 — cited
}

static void stopSource(void *src) // 语料 dtor 释放序引用档,见 FileGrep::~FileGrep
{
	(void)src; // cited
}

FileGrep::FileGrep(Grep *config, void *groups, QObject *parent)
	: QThread(parent)
	, m_config(config)
{
	// 语料序(0x00896d7a):QThread(parent) → 写 FileGrep_vtable → +0x10 = 0
	// → +0x18 QByteArray → +0x20 = 配置 → +0x40/+0x48/+0x50 = 0,0,0 →
	// new QElapsedTimer(0x10,双 qword 写 0x8000000000000000 = 无效态) →
	// new 行源(FUN_00884484(配置, groups)) → new DirScaner(行源, this) →
	// idealThreadCount() 次 new FileScaner(配置, 行源, this),各连两条
	// functor 信号(connectImpl type=3 = BlockingQueuedConnection,
	// 槽体 0x00895b00/0x00895b60)→ 连自身 QThread::finished(type=0)。
	m_timer = new QElapsedTimer;
	m_timer->invalidate(); // 语料 0x00896de6 区段:双 qword = 0x8000000000000000
	m_source = createSource(m_config, groups);
	m_dirScaner = new DirScaner(m_source, this);

	const int n = QThread::idealThreadCount();
	for (int i = 0; i < n; ++i) {
		FileScaner *w = new FileScaner(m_config, m_source, this);
		connect(w, &FileScaner::replaceAllInView, this,
			[this](void *a1, void *a2) {
				// FUN_00895b00(96B)真身:a2 dynamic_cast 至 0x011ab390 视图链
				// → FUN_008d2ad2(视图, a1, *a2)。视图链未落,引用档。
				Q_UNUSED(a1);
				Q_UNUSED(a2);
			},
			Qt::BlockingQueuedConnection);
		connect(w, &FileScaner::takeViewSnapshot, this,
			[this](void *a1, void *a2) -> void * {
				// FUN_00895b60(110B)真身:a2 dynamic_cast 至 0x011ab390 视图链
				// → FUN_008d2b60(视图, a1),返回值写入连接的返回槽。
				// 视图链未落,引用档。
				Q_UNUSED(a1);
				Q_UNUSED(a2);
				return nullptr;
			},
			Qt::BlockingQueuedConnection);
		m_workers.push_back(w); // FUN_008970c0(299B)push_back
	}
	connect(this, &QThread::finished, this, &FileGrep::onFinished);
}

FileGrep::~FileGrep() // 0x00895bce(424B)真身
{
	// 语料释放序:+0x28 行源(+0x20 QHash 引用释放 → +0x18 QList(0x20 字节项)
	// dispose → operator_delete(行源,0x38))→ m_source = 0 →
	// operator_delete(m_timer,0x10) → m_timer = 0 → operator_delete(+0x40
	// 向量数据;std::vector 析构即等价,本体由 onFinished deleteLater 释放)
	// → +0x18 QByteArray 释放 → ~QThread()。行源宿主类未定名,引用档。
	stopSource(m_source);
	delete m_timer;
	m_timer = nullptr;
}

void FileGrep::run() // 0x00895fea(3185B)真身
{
	m_timer->start(); // 0x00896012(QElapsedTimer::start,this = +0x30)
	m_dirScaner->start(QThread::InheritPriority); // 0x00896024(esi=7)
	for (FileScaner *w : m_workers)
		w->start(QThread::InheritPriority); // 0x00896029..0x0089604d

	// 头部组装(0x0089607b..0x00896396):
	// esc = mode==2 ? "\x1b\b1" : "\x1b\b2"(0x0089607b/0x00896744);
	// 两包裹串 = "%1%2%1"(0xcb9945 区段)夹持 — arg 顺序按栈面判读取
	// esc 夹持语义(0x008965eb/0x008964ac);
	// tr 串实读:0xcb9919 "Replace %1 with %3 in \"%2\"" /
	// 0xcb9950 "Preview of replace %1 with %3 in \"%2\"" /
	// 0xcb9934 "Find %1 in \"%2\"" / 0xca995c "\n";
	// arg 序按 tr 占位语义判读(描述符栈面顺序与其相反,0x008962d4/0x008969ed,
	// 已记 handoff)。
	const char *esc = (m_config->m_mode == 2) ? "\x1b\b1" : "\x1b\b2";
	const QString escS = QString::fromLatin1(esc);
	const QString wrappedFind =
		QString::fromLatin1("%1%2%1").arg(escS, m_config->m_str18);
	const QString wrappedReplace =
		QString::fromLatin1("%1%2%1").arg(QString::fromLatin1("\x1b\b3"), m_config->m_str20);

	QString header;
	if (m_config->m_mode == 4 || m_config->m_mode == 5) {
		header = (m_config->m_mode == 4)
			? FileGrep::tr("Replace %1 with %3 in \"%2\"")
			: FileGrep::tr("Preview of replace %1 with %3 in \"%2\"");
		header += QString::fromUtf8("\n");
		header = header.arg(wrappedReplace, m_config->m_str28, wrappedFind);
	} else {
		header = FileGrep::tr("Find %1 in \"%2\"");
		header = header.arg(m_config->m_str28, wrappedFind);
	}
	header = QString::fromLatin1("[%1]\n").arg(header); // 0x00896332
	emitFound(header.toUtf8());                         // 0x0089638b/0x00896396

	m_buffer.clear(); // 0x008963c3
	// 栈面 QElapsedTimer(0x00896008:双 qword = 0x8000000000000000,永不过期态;
	// 首次 flush 后 restart 起走 1000ms 节奏)
	QElapsedTimer flushTimer;
	flushTimer.invalidate();

	// 主循环(0x00896420..):hasNext && !cancelled → claim → 取行 →
	// 追加;末字符非 \r/\n 补 "\n"(全局指针 0x01181938 → "\n"@0xca995c);
	// 缓冲非空且(>1000000 字节或 1000ms 到期)→ emitFound + clear + restart;
	// 每轮 yieldCurrentThread。
	while (sourceHasNext(m_source) && !m_cancelled) { // 0x008843ec / +0x10
		if (sourceClaim(m_source)) {                  // 0x0088488e 引用档
			QByteArray line;
			sourceTakeLine(m_source, &line);          // 0x00884972 引用档
			if (!line.isEmpty()) {                    // 0x0089675b
				m_buffer.append(line);                // 0x0089676b appendERKS_
				const char last = line.constData()[line.size() - 1];
				if (last != '\r' && last != '\n')     // 0x008967b7..0x008967c6
					m_buffer.append("\n");            // 0x008967d9(实参 = *(0x01181938) = "\n")
			}
			if (!m_buffer.isEmpty() &&
				(m_buffer.size() > 1000000 || flushTimer.hasExpired(1000))) {
				// 0x0089643d(0xf4240)/0x0089644c(0x3e8 = 1000ms)
				emitFound(m_buffer);                  // 0x0089645b
				m_buffer.clear();                     // 0x00896463
				flushTimer.restart();                 // 0x0089646b
			}
		}
		QThread::yieldCurrentThread();                // 0x00896470 区段
	}
	// 循环后释放包裹串(语料 0x008968xx 引用计数链;QString 析构即等价)
}

void FileGrep::setLeadingTrailingContext(int leading, int trailing) // 0x00896ce6(61B)真身
{
	for (FileScaner *w : m_workers)
		w->setLeadingTrailingContext(leading, trailing); // FUN_00885304
}

void FileGrep::stop() // 0x00896d24(86B)真身
{
	m_dirScaner->stopAndJoin(); // FUN_00897526
	for (FileScaner *w : m_workers)
		w->stopAndJoin(); // FUN_0088530c
	m_cancelled = true;   // +0x10 = 1
	wait(0x7fffffffffffffffUL); // 语料字面量(0x00896d5f 区段)
}

void FileGrep::emitFound(const QByteArray &chunk) // 0x00895d8e(167B)真身
{
	if (chunk.isEmpty()) // *(int *)(*param_2 + 4) == 0
		return;
	// 语料:0x10 持有体(FUN_0088941a)+ 拷入(FUN_00889566)+ 0x18 控制块
	// (ref 1/1,清理器 0x00897091 → FUN_00888882 + delete)→ 发射 → 减引用。
	// 以 QSharedPointer<QByteArray>::create 等价承载。
	emit found(QSharedPointer<QByteArray>::create(chunk)); // 0x0091a3f8
}

void FileGrep::onFinished() // 0x00895e46(396B)真身
{
	// DirScaner 停止 + deleteLater(隐藏 this = +0x38)
	m_dirScaner->stopAndJoin(); // FUN_00897526
	m_dirScaner->deleteLater();
	for (FileScaner *w : m_workers) {
		w->stopAndJoin();       // FUN_0088530c
		w->deleteLater();
	}
	if (m_cancelled)
		m_buffer.append("[User Canceled] "); // 0x00895faf:rsi = 0xcb98f1 = "[User Canceled] "
	const QString tail = FileGrep::tr("[Elapsed: %1ms]") // 0xcb996f(fromAscii "[Elapsed: %1ms]",15)
		.arg(m_timer->elapsed());                        // QElapsedTimer::elapsed(+0x30)
	m_buffer.append(tail.toUtf8());                      // 0x00895ef6/0x00895efa
	emitFound(m_buffer);                                 // 0x00895f45 → FUN_00895d8e
	deleteLater();                                       // 0x00895fxx(this)
}
