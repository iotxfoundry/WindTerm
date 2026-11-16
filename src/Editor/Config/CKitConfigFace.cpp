// CKitConfigFace.cpp — Kit(工作区)配置(非 QObject)。

#include "Editor/Config/CKitConfigFace.h"

// 出处:RTTI "CKitConfig";两个语料 entry 都不是析构(见头注),
// 故本类没有 dtor 证据,ctor 也无独立 entry。
CKitConfigFace::CKitConfigFace() = default;
CKitConfigFace::~CKitConfigFace() = default;

// 0x005df820(11B)真身:一句 `return "Editor";`。
// ⚠ 返回值是 "Editor" 而类名是 CKitConfig —— 语料如此,原样保留。
const char *CKitConfigFace::className()
{
	return "Editor";
}

// 0x008a94aa(572B)loadRecentKits 真身(结构段):
//   node = FUN_008a580a(configNode, QByteArray("recent"));
//   for (i = 0; i < FUN_008ace58(node); ++i) {
//       条目 = FUN_008ace52(node)[i];      // 先 detach(Qt 写时复制纪律)
//       两层引用计件各自减一;
//       追加进结果 QList;
//   }
QStringList CKitConfigFace::loadRecentKits(void *configNode)
{
	Q_UNUSED(configNode);
	return QStringList(); // cited:节点层函数未开批
}
