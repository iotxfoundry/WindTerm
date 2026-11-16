// ConfigProfilePaths.cpp — 配置文件路径拼面(带 0x008a0000 段)。
//
// 出处:0x008a5a8e(489B)configPath 真身(读侧)/0x008a58f0(390B)
// configDir 真身(目录侧);CTerminalConfig/CEditorConfig 两腿单例
// 共用(基构造 FUN_008a71e4 的 vt+8 selfName 虚槽消费面)。
//
// FUN_008a58f0(390B)configDir(0027.c:60279 全读):
//   dir = QCoreApplication::applicationDirPath()(@008a5923);
//   dir += "/"(DAT_00cba75c = "/" 单字符 QStringData 实读);
//   self = vt+8 vcall(@008a594e `(**(code **)(*param_2 + 8))(param_2)`
//   — CTerminalConfig 返回 "Terminal",CEditorConfig 返回 "Editor");
//   self → QString::fromAscii_helper → toLower_helper(@008a5967-81);
//   dir += toLower(self)(append @008a5981);dir += tail(@008a5986-8e)。
//   ⇒ 拼序 = appdir + "/" + selfLower + tail(tail 自含全段,如
//     "/configs/menu.config";strace 实证 editor/configs/menu.config)。
//
// FUN_008a5a8e(489B)configPath(0027.c:60369 全读):
//   同 FUN_008a58f0 前四段(toLower self @008a5ae9-81);
//   尾段不同:QtPrivate::argToQString("%1%2", 2 args)
//     (DAT_00cb9e00 QStringData:size 4,数据 "%1%2" UTF-16 实读
//     @0x00cb9e18;local_68/local_48 双 arg 槽:arg1 = toLower(self)、
//     arg2 = tail,@008a5b3x-63)+ cfg_ensureProfileDir(DAT_011c1240
//     guard,@008a5bca;005d7dae 438B = "%1/profiles/%2/%3" mkpath 面,
//     StateStore.cpp:412 判例)→ 返回拼好的路径。
//
// tail 字面(消费点实读):
//   "/reopen.history"(15)— FUN_008aa6fc/008aa8e4(0x008aa734/008aa91c
//     fromLatin1_helper 实读);
//   "/configs/menu.config"(20)— FUN_008a99de Groups 装载腿;
//   "/configs/toolbar.confi"(22,尾差一位怪癖 — DAT_00cb9d40 槽
//     size 0x17 原样,批 140 quirks 登记)— FUN_008aa39e Views 装载腿;
//   "/schemes"(8)— FUN_005e1732 Editor 方案扫描。
//   (groups 装载的 "configs" 段由 tail 全段承载;DAT_00cb9d40 顶层
//    "/configs/toolbar.config" 的截断怪癖见 CGlobalConfigFace.cpp
//    loadViews 注。)
//
// 消费点(汇编/cg 实证):
//   FUN_008a99de @008a9a1d、FUN_008aa39e @008aa3dd(两 yaml 装载腿
//   configPath 入口);FUN_008aa6fc/008aa8e4 reopen.history 两腿;
//   CKitConfig "recent" 加载链。现役对偶 = CGlobalConfigFace::configPath
//   (已落库,批 140;本文件不改他车道文件 — 本面为 0x008a5a8e/0x008a58f0
//   两地址的真身登记 + profiles 目录腿的 DAT_011c1240 实读面)。

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QString>

namespace ConfigProfilePaths {

// 出处:0x008a58f0(390B)— configDir 真身:appdir + "/" +
// toLower(selfName) + tail。tailLen < 0 = strlen 面(fromAscii
// strlen 腿 @008a5967-9x)。
QString configDir(const QString &selfName, const char *tail, int tailLen)
{
	QString path = QCoreApplication::applicationDirPath(); // @008a5923
	path += QLatin1Char('/');                              // DAT_00cba75c
	path += selfName.toLower();                            // @008a5967-81
	path += QString::fromLatin1(tail, tailLen < 0 ? -1 : tailLen); // @008a5986
	return path;
}

// 出处:0x008a5a8e(489B)— configPath 真身:同 configDir 前段;
// 尾段 "%1%2".arg(toLower(self), tail)(DAT_00cb9e00 实读)+
// profiles 目录确保腿(cfg_ensureProfileDir 尾 @008a5bca:QFileInfo
// 绝对路径 → QDir::mkpath @005d7e9e-f2;DAT_011c1240 profileDir/
// profileName 双 +0x28/+0x30 槽宿主侧未建模 — 以 "global" 现役对偶
// 承载,startupReopenHistoryPath 判例批 150)。
QString configPath(const QString &selfName, const char *tail, int tailLen)
{
	QString path = QCoreApplication::applicationDirPath(); // @008a5abx 同前段
	path += QLatin1Char('/');
	path += selfName.toLower();
	path += QString::fromLatin1(tail, tailLen < 0 ? -1 : tailLen);
	// 尾段 = "%1%2".arg(...) 产物同串(槽内拼序同相,argToQString 面);
	// profiles 目录确保(@008a5bca 腿):
	QFileInfo fi(path);
	QDir().mkpath(fi.absolutePath()); // @005d7e9e-f2(005d7dae 尾段)
	return path;
}

} // namespace ConfigProfilePaths
