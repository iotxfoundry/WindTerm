// FileLoadProgressBar.cpp —— 文件加载进度条装配腿真身
// (FUN_005c3476,793B;消费点 s_FileLoadProgressBar_5e1e36/5e35f2)。
//
// 语料逐句(host=宿主,name=objectName,value=已完成,total=总量,
// format=格式串,watcher=行内按钮(可空)):
//   ① 宿主 layout() 为空或非 QVBoxLayout → 返回 0;
//   ② findChild<QProgressBar*>(name)已存在 → 直接调 setMaximum(max)
//      (max==INT_MAX 时按 (double)INT_MAX/max*value 定比缩放 — 0x005c3534-58)
//      → setValue(value)→ format 非空 setFormat;
//   ③ 不存在:新建 QHBoxLayout(0x20)+ QProgressBar(0x30,parent=0);
//      name 空 → 直接 setObjectName(name);非空 → watcher 的
//      ExternalRefCountData getAndRef(+1)接 destroyed → FUN_005b3b08
//      (108B:释放时 refcount 回收)— watcher 可 dynamic_cast<QPushButton*>
//      时 setDefault(true)(进度条行内主钮形态);
//      QBoxLayout::insertWidget(0,bar) + addLayout(hbox)。
//
// ⚠ watcher destroyed 接线槽 FUN_005b3b08 体不落(QtSharedPointer
//   引用计数管理面,Qt5 语义等价由 QPointer/destroyed 承接)— cited。

#include <QHBoxLayout>
#include <QProgressBar>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

namespace {
constexpr int kIntMax = 0x7fffffff;
} // namespace

// 0x005c3476(793B)真身。
QProgressBar *ensureFileLoadProgressBar(QWidget *host, const QString &name,
                                        int value, int total,
                                        const QString &format,
                                        QObject *watcher)
{
	QLayout *lay = host->layout();                     // @005c349d
	if (!lay)                                          // @005c34a5
		return nullptr;
	auto *vbox = qobject_cast<QVBoxLayout *>(lay);     // @005c34ac dynamic_cast
	if (!vbox)
		return nullptr;

	QProgressBar *bar = host->findChild<QProgressBar *>(name); // @005c34df
	if (!bar) {                                        // @005c34ea je 5c3566
		auto *row  = new QHBoxLayout;                  // @005c3576 (0x20)
		bar = new QProgressBar(nullptr);               // @005c358d (0x30)
		if (watcher == nullptr) {
			bar->setObjectName(name);                  // @005c3780
		} else {
			// destroyed → FUN_005b3b08(QtSharedPointer ref 回收)— cited
			// @005c35a3-0x36c5(getAndRef +1 / connectImpl / Connection dtor)
			if (auto *btn = qobject_cast<QPushButton *>(watcher)) // @005c36fe
				btn->setDefault(true);                 // @005c3710
			bar->setObjectName(name);                  // @005c373c
		}
		if (auto *w = qobject_cast<QWidget *>(watcher))
			row->addWidget(w, 0, Qt::Alignment());     // @005c374d
		row->insertWidget(0, bar, 0, Qt::Alignment()); // @005c375f(bar 在 0 位)
		vbox->addLayout(row);                          // @005c376c
	}
	// 语料(0x005c34ec-58):total<=INT_MAX → setMaximum(total),setValue(value);
	// total>INT_MAX → value = INT_MAX/total*value(double 定比),
	// setMaximum(INT_MAX)。参数名:value=已完成,total=总量。
	int maxv = value;                                  // rbp @005c34f5
	if (maxv > kIntMax) {                              // @005c34ec jg 5c3534
		const double scaled = (double(kIntMax) / double(maxv)) * double(value);
		value = int(scaled);                           // cvtts2si @005c3556
		maxv = kIntMax;                                // @005c355b
	}
	bar->setMaximum(maxv);                             // @005c34fa
	bar->setValue(value);                              // @005c3505
	if (!format.isEmpty())                             // @005c350a-12
		bar->setFormat(format);                        // @005c351a
	return bar;
}
