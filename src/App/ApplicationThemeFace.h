#pragma once

#include <QObject>
#include <QString>

// ApplicationThemeFace — 应用主题对象(QObject 派生)。
//
// 出处:RTTI "ApplicationTheme";QMetaObject 0x011a6740
// (**methods=0 / signals=0 / props=0**);
// sizeof = **0x58**(deleting 0x00753ab0 的 operator_delete(_,0x58));
// dtor 0x00753978(312B);metacast 0x0090bd6e / metacall 0x0090bdb0(5B,纯转发)。
//
// 字段(dtor 实读,偏移密集覆盖 +0x10..+0x50):
//   +0x20 主件(dtor 里取它的内部指针再操作)
//   +0x28 / +0x50 两个**可空子件**(各自 `vtable+0x20` 释放后置 0)
//   +0x10 / +0x18 / +0x30 / +0x38 / +0x40 / +0x48 一批引用计数/数组件
//   ⇒ 0x58 的尺寸与 +0x50 的最大偏移 +8 自洽。
//
// ⚠ 本类与 `ThemeIcons` / `ThemeChangeEvent`(都未建)属同一主题子系统。
//   落本类时**没有**去推测每个槽的语义 —— 只登记 dtor 里可数的偏移,
//   语义留到主题子系统整体开批(那里能靠 setColor/getColor 调用点反推)。
class ApplicationThemeFace : public QObject {
	Q_OBJECT
public:
	explicit ApplicationThemeFace(QObject *parent = nullptr);
	~ApplicationThemeFace() override; // 0x00753978

private:
	void *m_f10 = nullptr; // +0x10
	void *m_f18 = nullptr; // +0x18
	void *m_f20 = nullptr; // +0x20 主件
	void *m_f28 = nullptr; // +0x28 可空子件
	void *m_f30 = nullptr; // +0x30
	void *m_f38 = nullptr; // +0x38
	void *m_f40 = nullptr; // +0x40
	void *m_f48 = nullptr; // +0x48
	void *m_f50 = nullptr; // +0x50 可空子件
};
