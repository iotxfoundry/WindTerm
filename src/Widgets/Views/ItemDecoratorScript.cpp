// 出处:0x0053f14e(901B,script_callItemDecorator 真身)。

#include "Widgets/Views/ItemDecoratorScript.h"

#include <QJSValue>
#include <QStringList>

namespace {
void *decoratorOf(void *view);                                  // 0x0053ed3c — cited
QJSValue compileDecorator(void *view, const QVariant &source);   // 0x00767a70 — cited
QJSValue invokeDecorator(void *fnState, void *record, const QJSValueList &args); // 0x0076745c — cited
void *currentModel(void *view);                                  // 0x00582f68 — cited
} // namespace

// 0x0053f14e(901B)真身。三件套与四条结论见头注。
QJSValue callItemDecorator(void *view, void *node, const QString &key)
{
	QJSValue result(QJSValue::UndefinedValue); // ① 出参初值 = undefined

	if (node == nullptr)
		return result;

	auto *const base = static_cast<char *>(node);
	// ② 键白名单:空表 = 全启用
	const auto *const keys = reinterpret_cast<const QStringList *>(base + 0x18);
	if (keys != nullptr && !keys->isEmpty() && !keys->contains(key))
		return result;

	// ③ 取/编装饰器函数,并缓存进 +0x28
	QJSValue fn = QJSValue(); // = decoratorOf(view)(cited)
	if (fn.isUndefined()) {
		fn = compileDecorator(view, QVariant()); // 来源 = node+0x20
		*reinterpret_cast<QJSValue *>(base + 0x28) = fn;
	}
	if (!fn.isCallable())
		return result;

	// ④ 三个角色 → 三个属性 → 三实参调用
	QJSValue info;
	info.setProperty(QStringLiteral("title"), QJSValue());    // Role 0
	info.setProperty(QStringLiteral("subtitle"), QJSValue()); // Role 0x101
	info.setProperty(QStringLiteral("data"), QJSValue());     // Role 0x107

	const QJSValueList args { QJSValue(key), QJSValue(), info }; // (key, model, info)
	return invokeDecorator(currentModel(view), base + 0x28, args);
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void *decoratorOf(void *) { return nullptr; }                            // 0x0053ed3c — cited
QJSValue compileDecorator(void *, const QVariant &) { return QJSValue(); } // 0x00767a70 — cited
QJSValue invokeDecorator(void *, void *, const QJSValueList &) { return QJSValue(); } // 0x0076745c — cited
void *currentModel(void *) { return nullptr; }                           // 0x00582f68 — cited
} // namespace
