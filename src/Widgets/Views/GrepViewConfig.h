#pragma once

#include <QString>
#include <QIcon>
#include <QVariant>

// GrepViewConfig — 搜索视图配置对象(0x18,引用计数持有)。
//
// 出处:vtable 0x011923e8(vtable_scan 实名 GrepViewConfig);
// ctor 0x00891c12(25B)真身(FUN_00a86142 初始化 + 写 vtable);
// sizeof = 0x18(GrepView ctor 0x00891e22 operator_new(0x18));
// 函数 0x00891c2c(482B)与巨型体(metaObject 名 5786B,实为其他体)未落 —— 引用档。
// KitView 经 variantmap 面(configValue)消费本对象(FUN_00a85f62 get /
// variantmap_set 写,键 "Loaded"/"Url"/"State" 串实读)。
class GrepViewConfig {
public:
	GrepViewConfig(); // 0x00891c12

	void *m_08 = nullptr; // +0x08(FUN_00a86142 初始化;attach 侧写 0x100000001 强/弱引用)
	void *m_10 = nullptr; // +0x10(variantmap 存取面,键值布局待对号)
};
