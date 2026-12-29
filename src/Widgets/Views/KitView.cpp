// 出处:ctor 0x008c51e8(56B)真身 / dtor 0x008c5220(187B)真身 /
// activate 0x008c5d72 / close 0x008c5c16 / groupName 0x008c53f8 /
// isLoaded 0x008c56f2 / url 0x008c5578+KitView_vt15 / state 0x008c5534 /
// canClose 0x008c54e6 / setTabIcon 0x008c5e24 / setTabText 0x008c5e56 /
// tabIcon 0x008c5e88 / tabText 0x008c5ecc / attachConfig 0x008c5afa /
// 组上溯 0x008c52fa / 引擎上溯 0x008c5438 / configValue 0x008c54a4 /
// configSet 0x008c5734 —— 均真身(组腿批517 / 引擎腿批519 落码)
#include "Widgets/Views/KitView.h"
#include "Editor/Engine/FindEngineLegs.h"
#include "Windows/Kit/KitWindowFace.h"
#include "Windows/Mux/MuxPaneGroup.h"

// 0x008c52fa(108B)真身:KitView 子对象 → QWidget 后沿 QObject::parent()
// 链上溯,首个命中 MuxPaneGroup(0x011ab130)者返回。
static QObject *kitGroupOf(const KitView *kv)
{
	QWidget *w = dynamic_cast<QWidget *>(const_cast<KitView *>(kv));
	QObject *o = w;
	while (o != nullptr) {
		if (qobject_cast<MuxPaneGroup *>(o) != nullptr)
			return o;
		o = o->parent();
	}
	return nullptr;
}

// 0x008c5438(108B)真身:同一上溯,目标 = 0x011ab390 = KitWindow
// (批519 定名:RTTI "9KitWindow" od 实读;KitWindowFace 承接,
// dynamic_cast 面同 showConfigMenu 组上溯相)。
static QObject *kitEngineOf(const KitView *kv)
{
	QWidget *w = dynamic_cast<QWidget *>(const_cast<KitView *>(kv));
	QObject *o = w;
	while (o != nullptr) {
		if (dynamic_cast<KitWindowFace *>(o) != nullptr) // 0x011ab390 @008c5438
			return o;
		o = o->parent();
	}
	return nullptr;
}

KitView::KitView()
{
	// 语料序(0x008c51e8):写 KitView_vtable → 字 0x101(+0x08/+0x09)→
	// +0x10 QString = shared_null → +0x18/+0x20/+0x28 = 0。成员默认即等价。
}

KitView::~KitView() // 0x008c5220
{
	// 语料序:FUN_00a860f4(m_config, this)(注销)→ 释放 m_configHolder
	// (强引用减,减至 0 走 vt+0x10 析构 + 弱引用减,再走 vt+0x18)→
	// m_str10 释放。控制块/注销腿宿主未落,引用档。
}

QVariant KitView::configValue(const char *key) const // 0x008c54a4(58B)真身
{
	// FUN_00a85f62(out, m_config, key, 无效 QVariant 默认)—— GrepViewConfig
	// 的 variantmap 存取腿未落,引用档。
	Q_UNUSED(key);
	return QVariant(); // cited
}

void KitView::configSet(const char *key, const QVariant &value) // 0x008c5734(12B)真身
{
	// variantmap_set(m_config, key, value, flag) — 存取腿未落,引用档。
	Q_UNUSED(key);
	Q_UNUSED(value); // cited
}

bool KitView::urlFlag() const // 0x008c54e6(59B)真身
{
	// 语料:configValue("Url") 后取 QVariant 内部位判定 (v & 0x3fffffff) != 0
	// —— 以 isValid 承载(位面语义待对表)。
	return configValue("Url").isValid();
}

bool KitView::canClose() const // vt 槽 0x008c5522(17B)真身 = urlFlag() ^ 1
{
	return !urlFlag();
}

bool KitView::activate() // 0x008c5d72(30B)真身
{
	QObject *g = kitGroupOf(this);
	if (g != nullptr) {
		// FUN_008bdd52(g, this) → MuxPaneGroup::activatePane(批517 真身;asm 尾 jmp 返 bool)
		return qobject_cast<MuxPaneGroup *>(g)->activatePane(this);
	}
	return false;
}

bool KitView::close(bool flag) // 0x008c5c16(299B)真身
{
	QObject *g = kitGroupOf(this);
	if (g != nullptr) {
		// FUN_008bbe50(g, this, flag) → MuxPaneGroup::closePane(批519 真身)
		return qobject_cast<MuxPaneGroup *>(g)->closePane(this, flag);
	}
	// KitView_vt8 门(0x008c4fd4,25B asm 全读):m_b8(+0x08)非0 → 真;
	//   flag≠0 → 真;否则 vt+0xa8 槽 = 0x008c4ec4 `xor eax,eax;ret` 恒假。
	//   勘正(批519):旧 canClose() 门与语料极性不符,按语料改 m_b8||flag。
	if (m_b8 == 0 && flag == false)
		return false;
	QObject *e = kitEngineOf(this); // FUN_008c5438(vt8 真后才走)
	if (e != nullptr) {
		// 引擎链(批519 真身,FindEngineLegs):装配 QVariant →
		//   viewClosing(0091b2a4)→ QWidget::close(返回值承载 @008c5cbf)→
		//   viewRemoved(0091b376,第二参 = 空 QVariant 语料直写
		//   {0,0x80000000} @008c5cee-40,QVariant() 承载)→
		//   viewClosed(0091b2ce)→ 返 QWidget::close 结果。
		const QVariant view = engineViewVariant(this); // FUN_008a067e
		kitWindowEmitViewClosing(e, view); // 0091b2a4 信号6
		const bool closed =
		    dynamic_cast<QWidget *>(const_cast<KitView *>(this))->close(); // @008c5cbf
		kitWindowEmitViewRemoved(e, view, QVariant()); // 0091b376 信号11
		kitWindowEmitViewClosed(e, view);              // 0091b2ce 信号7
		return closed;
	}
	return false;
}

QString KitView::groupName() const // 0x008c53f8(64B)真身
{
	QObject *g = kitGroupOf(this);
	if (g == nullptr)
		return QString();
	// *(int **)(g + 0x30) = 组内 QString(共享引用取回)—— MuxPaneGroup 壳
	// 未含该字段,引用档。
	return QString(); // cited
}

bool KitView::isLoaded() const // 0x008c56f2(57B)真身
{
	return configValue("Loaded").toBool();
}

QString KitView::url() const // 0x008c5578(59B)真身 + KitView_vt15(14B)
{
	return configValue("Url").toString(); // 键 0x00cb6fcc = "Url"
}

QString KitView::state() const // 0x008c5534(59B)真身
{
	return configValue("State").toString();
}

void KitView::setTabIcon(const QIcon &icon) // 0x008c5e24(49B)真身
{
	QObject *g = kitGroupOf(this);
	if (g != nullptr) {
		// FUN_008b9b98(g, this, icon) → MuxPaneGroup::setPaneTabIcon(批517 真身)
		qobject_cast<MuxPaneGroup *>(g)->setPaneTabIcon(this, icon);
	}
}

void KitView::setTabText(const QString &text) // 0x008c5e56(49B)真身
{
	QObject *g = kitGroupOf(this);
	if (g != nullptr) {
		// FUN_008b9bc6(g, this, text) → MuxPaneGroup::setPaneTabText(批517 真身)
		qobject_cast<MuxPaneGroup *>(g)->setPaneTabText(this, text);
	}
}

QIcon KitView::tabIcon() const // 0x008c5e88(67B)真身
{
	QObject *g = kitGroupOf(this);
	if (g != nullptr) {
		// FUN_008b9c18(g, this) → MuxPaneGroup::paneTabIcon(批517 真身)
		return qobject_cast<MuxPaneGroup *>(g)->paneTabIcon(this);
	}
	return QIcon();
}

QString KitView::tabText() const // 0x008c5ecc(74B)真身
{
	QObject *g = kitGroupOf(this);
	if (g != nullptr) {
		// FUN_008b9c5c(g, this, 1) → MuxPaneGroup::paneTabText(批517 真身;语料常量 flag=1)
		return qobject_cast<MuxPaneGroup *>(g)->paneTabText(this, true);
	}
	return QString();
}

void KitView::attachConfig(void *config) // 0x008c5afa(270B)真身
{
	// 语料序:config==0 → FUN_00a860f4(m_config, this)(注销)→ 无论如何
	// 继续换持:operator_new(0x18) 控制块 {vt PTR_FUN_011926f8,
	// ref = 0x100000001(强/弱), value = config} → m_config = config →
	// 旧 m_configHolder 释放(强引用减,减至 0 走 vt+0x10,再弱引用减走
	// vt+0x18)→ variantmap_set(config, "State", "Normal", 0)。
	// 控制块/注销/variantmap_set 三腿未落,引用档;此处仅按语料登记持有面。
	m_config = config;
	configSet("State", QVariant(QStringLiteral("Normal")));
}
