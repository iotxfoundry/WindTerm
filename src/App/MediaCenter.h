#pragma once

#include <QObject>
#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>

// MediaCenter — 音频媒体中心单例(提示音扫描;0x30B 量级,全局 DAT_011c17a0)。
//
// 出处:QMetaObject 0x119ff00(class="MediaCenter",methods=0/signals=0/props=0);
// ctor 0x0064bfac(51B)真身;单例 0x0064c170(123B,guard 双检 + __cxa_atexit
// FUN_0064c3d8)真身;mediaDir 0x0064bfe0(128B,"themes/default/audios/"
// 前缀 DAT_011c1240)真身;scanDir 0x0064c1f4(405B,*.wav/*.mp3)真身;
// 列表拷出 0x0064c3ae(42B)真身;路径+append 0x0064c068(129B,append 实参
// 折叠)引用档;dtor 0x00900ed0(7140B)/ deleting 0x008ff2f0(7135B)结构登记
// (95% 为 +0x20 QMap QVariant 树 5 层内联消偿,铁律 6;helper
// MediaCenter_map_nodes_destroy 0x0064e5d8 129B 引用档)。
class MediaCenter : public QObject {
	Q_OBJECT

public:
	static MediaCenter *instance();   // 0x0064c170
	static QString mediaDir();        // 0x0064bfe0

	void scanDir();                   // 0x0064c1f4
	QStringList takeMediaList();      // 0x0064c3ae

private:
	explicit MediaCenter(QObject *parent); // 0x0064bfac

	bool m_scanned = false;      // +0x10 首字节(ctor 置 0,scanDir 置 1)
	QStringList m_mediaList;     // +0x18(ctor shared_null;scanDir 填 entryList,项 = QString 共享件)
	QMap<QString, QVariant> m_map20; // +0x20(ctor shared_null;dtor 对树消偿)
};
