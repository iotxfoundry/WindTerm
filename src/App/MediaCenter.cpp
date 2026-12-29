// 出处:ctor 0x0064bfac(51B)真身;单例 0x0064c170(123B)真身;
// mediaDir 0x0064bfe0(128B)真身;scanDir 0x0064c1f4(405B)真身;
// takeMediaList 0x0064c3ae(42B)真身;QMetaObject 元数据(0x119ff00);
// dtor 0x00900ed0/0x008ff2f0 结构登记(铁律 6)
#include "App/MediaCenter.h"

#include <QDir>

MediaCenter *MediaCenter::instance() // 0x0064c170(123B)真身
{
	// 语料:DAT_011c17c8 < -1 → 0;guard(DAT_011c1788)双检 →
	// FUN_0064bfac(&DAT_011c17a0, 0) → __cxa_atexit(FUN_0064c3d8)。
	static MediaCenter g_instance(nullptr);
	return &g_instance;
}

QString MediaCenter::mediaDir() // 0x0064bfe0(128B)真身
{
	// 语料:QString::fromLatin1_helper("themes/default/audios/",0x16) 前缀 +
	// DAT_011c1240(基路径)经 FUN_005d7cf8 拼接 — 拼接腿引用档。
	return QStringLiteral("themes/default/audios/"); // cited
}

MediaCenter::MediaCenter(QObject *parent)
	: QObject(parent)
{
	// 语料序:写 MediaCenter_vtable → +0x10 = 0 → +0x18 列表 = shared_null →
	// +0x20 QMap = shared_null。成员默认即等价。
}

void MediaCenter::scanDir() // 0x0064c1f4(405B)真身
{
	if (m_scanned)
		return;
	// QDir(mediaDir()).entryList({"*.wav", "*.mp3"}, 2 /*QDir::Files*/) →
	// +0x18 换持(QDir::entryList 语料实读:filters 2 = Files);
	// 尾 +0x10 = 1。
	QDir dir(mediaDir()); // cited
	m_mediaList = dir.entryList(QStringList() << QStringLiteral("*.wav")
	                                          << QStringLiteral("*.mp3"),
		QDir::Files);
	m_scanned = true;
}

QStringList MediaCenter::takeMediaList() // 0x0064c3ae(42B)真身
{
	// 语料:FUN_0064c1f4(param_2)后 qlist_detach_copy_refs2(param_1, +0x18)
	// —— 拷出 +0x18 列表引用。
	scanDir();
	return m_mediaList;
}
