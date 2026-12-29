// 出处:ctor 0x00891e22(258B)真身 / dtor 0x00891f46(303B)真身 /
// metacall 分发体 0x0091a058(643B,17 case)真身 / prepareForResults
// 0x00891544(164B)真身 / caretVirtualSpace 0x008914ac /
// scrollbackLimit 0x008915f0 / scrollbackLines 0x00891682 真身
#include "Widgets/Views/GrepView.h"
#include "Widgets/Views/GrepViewConfig.h"

GrepView::GrepView(QWidget *parent)
	: QWidget(parent)
{
	// 语料序(0x00891e22):s_TextView_5c6d16(this,3,1,parent)TextView 基构造
	// (形参 3/1 语义待对号;TextView 壳批 188,基构造体不重复落 — cited)
	// → KitView 子对象 ctor(FUN_008c51e8,基构造即等价)→ +0x130 = 0 →
	// setObjectName("GrepView")(0x00891eac)→ operator_new(0x18) +
	// FUN_00891c12(GrepViewConfig)→ FUN_008c5afa(KitView::attachConfig)。
	m_p130 = nullptr;
	setObjectName(QStringLiteral("GrepView"));
	GrepViewConfig *cfg = new GrepViewConfig;
	attachConfig(cfg);
}

GrepView::~GrepView() // 0x00891f46(303B)真身
{
	// 语料释放序:KitView dtor(FUN_008c5220)→ vtable 回写三子对象 →
	// +0x98 引用计数对象减引用 → +0x88/+0x78/+0x68 三 QVariant 析构 →
	// +0x50 QByteArray 释放 → +0xf8 QMap(TextView m_properties)释放 →
	// +0x38 QString → ~QWidget()。成员析构即等价。
}

void GrepView::prepareForResults() // 0x00891544(164B)真身(名待对号)
{
	// 语料序:FUN_005b83b8(this)(行数)< 1 → return;插入 "\n\n"
	// (FUN_005c4e86(this,0,bytearray,1),编辑器腿引用档);
	// FUN_005be77e(this,0,0);FUN_005b7160(this,0,行数)(编辑器腿引用档);
	// +0x130 = 0。
	m_p130 = nullptr; // cited
}

bool GrepView::activate() // case 1
{
	return KitView::activate(); // FUN_008c5d72(+0x100)
}

void GrepView::close(bool flag) // case 2
{
	KitView::close(flag); // FUN_008c5c16(+0x100, arg)
}

void GrepView::close() // case 3
{
	KitView::close(0); // FUN_008c5c16(+0x100, 0)
}

void GrepView::closeMessageBar(void *bar) // case 4(引用档)
{
	// window_closeChildDialogs(+0x100, arg) — 腿未落,cited
	Q_UNUSED(bar); // cited
}

QString GrepView::groupName() // case 5
{
	return KitView::groupName(); // FUN_008c53f8
}

bool GrepView::isLoaded() // case 6
{
	return KitView::isLoaded(); // FUN_008c56f2
}

QString GrepView::path() // case 7
{
	return url(); // KitView_vt15(与 #13 url 同体:map["Url"])
}

void GrepView::setTabIcon(const QIcon &icon) // case 8
{
	KitView::setTabIcon(icon); // FUN_008c5e24
}

void GrepView::setTabText(const QString &text) // case 9
{
	KitView::setTabText(text); // FUN_008c5e56
}

QStringList GrepView::showMessageBar(void *msg) // case 10(引用档)
{
	// s_SessionNotificationMessage_8c6f48(&list, +0x100, arg) — 腿未落,cited
	Q_UNUSED(msg); // cited
	return QStringList();
}

QIcon GrepView::tabIcon() // case 11
{
	return KitView::tabIcon(); // FUN_008c5e88
}

QString GrepView::tabText() // case 12
{
	return KitView::tabText(); // FUN_008c5ecc
}

QString GrepView::url() // case 13
{
	return KitView::url(); // FUN_008c5578
}

int GrepView::caretVirtualSpace() // case 14 / 0x008914ac(129B)真身
{
	// FUN_005b5d68(sendEditor 0x75df,双无效 QVariant 缺省)→ toInt
	return sendEditorRet(0x75df).toInt(); // WT 命令 0x75df
}

int GrepView::scrollbackLimit() // case 15 / 0x008915f0(129B)真身
{
	return sendEditorRet(0x75f2).toInt(); // WT 命令 0x75f2
}

int GrepView::scrollbackLines() // case 16 / 0x00891682(129B)真身
{
	return sendEditorRet(0x75f3).toInt(); // WT 命令 0x75f3
}
