// 出处:ctor 0x00899fba(104B)真身 / reset 0x00899d2c(653B)真身
#include "Search/Grep.h"

// ctor 语料序:写 vtable → +0x08 置 0 → +0x0c 置 0 → 四 QString = shared_null
// → +0x40/+0x48 QHash = shared_null → +0x50 = 空串 rep → +0x58/+0x60 QHash =
// shared_null → 调 reset(0x00899d2c)。QString/ std::string 默认构造即等价,
// QHash 字段键值类型未定以 void* 承载(原值 &QHashData::shared_null)。
Grep::Grep()
{
	m_hash40 = nullptr;
	m_hash48 = nullptr;
	m_hash58 = nullptr;
	m_hash60 = nullptr;
	reset();
}

// reset 语料序(0x00899d2c):+0x0c = 0 → +0x10 = 1 → 四 QString 释放清空
// → +0x38 = (old & 0xfc) | 1 → +0x50 std::string 清空 → +0x58/+0x60 QHash
// 释放(QHashData::free_helper)后置 shared_null。+0x40/+0x48 不动。
void Grep::reset()
{
	m_flagsC = 0;
	m_mode = 1;
	m_str18.clear();
	m_str20.clear();
	m_str28.clear();
	m_str30.clear();
	m_flags38 = static_cast<quint8>((m_flags38 & 0xfc) | 1);
	m_str50.clear();
	m_hash58 = nullptr;
	m_hash60 = nullptr;
}
