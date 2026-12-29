#pragma once

#include <QString>
#include <string>

// Grep — 搜索请求共享配置对象(非 QObject;std::make_shared 创建,多线程共享)。
//
// 出处:vtable 0x01192430(仅虚 dtor 组;vtable_scan 实名 Grep);
// ctor 0x00899fba(104B)真身;reset 0x00899d2c(653B)真身;
// dtor 0x00899ab4(608B)真身 / deleting 0x00899d14(23B,operator_delete(_,0x68)
// → sizeof(Grep)=0x68);创建点 = SearchPane ctor 0x0074efe6
// (operator_new(0x68) 存 SearchPane+0x110,+0x118 = 共享指针控制块);
// 控制块 vt 0x0089c1b8..0x0089c1d0(_Sp_counted_ptr_inplace,
// _M_get_deleter 对比 "St19_Sp_make_shared_tag")。
//
// 字段语义(消费面实读锚点):
//   m_mode   — run 0x00895fea:2 → 头部转义 "\x1b\b1" 否则 "\x1b\b2";
//              4 → tr("Replace %1 with %3 in \"%2\""),5 → tr("Preview of …");
//              reset 置 1。
//   m_flagsC — bit0x40 = 附带上下文行(s_grep_trailingContextLines 0x005eac66 实读)。
//   m_flags38 — reset 置 (old & 0xfc) | 1;bit1 = s_grep_trailingContextLines
//              判「开 SearchPane」分支。
class Grep {
public:
	Grep();       // 0x00899fba
	void reset(); // 0x00899d2c

	bool m_b8 = false;    // +0x08(ctor 置 0)
	uint m_flagsC = 0;    // +0x0c
	char m_mode = 0;      // +0x10
	QString m_str18;      // +0x18
	QString m_str20;      // +0x20
	QString m_str28;      // +0x28
	QString m_str30;      // +0x30
	quint8 m_flags38 = 0; // +0x38
	std::string m_str50;  // +0x50(std::string;空态 rep = DAT_011c5338)
	void *m_hash40 = nullptr; // +0x40 QHash(QHashData::shared_null;键值类型未定,引用档)
	void *m_hash48 = nullptr; // +0x48 QHash(同上)
	void *m_hash58 = nullptr; // +0x58 QHash(同上)
	void *m_hash60 = nullptr; // +0x60 QHash(同上)
};
