// 出处:0x005b56b6(455B,session_optGet 真身)。

#include "Editor/Config/SessionOptGet.h"

#include <QByteArray>
#include <QCoreApplication>

namespace {
QByteArray constantScopeName();                                   // 0x005b3e96 — cited(疑似 "kit")
QByteArray rewriteKey(QCoreApplication *app, const QByteArray &scope,
                      const QByteArray &key);                     // 0x00760b2c — cited
QVariant globalSettingGet(QCoreApplication *app, const QByteArray &key,
                          const QVariant &def);                    // global_setting_get — cited
} // namespace

// 出处:0x005b56b6(455B)真身:只处理 `text.` 前缀,其余返回空值。
QVariant sessionOptionGet(void *session, const QByteArray &key, const QVariant &defaultValue)
{
	Q_UNUSED(session);
	QVariant out; // 无效

	if (!key.startsWith("text.")) // 门:前缀字面实读
		return out;

	QCoreApplication *const app = QCoreApplication::instance();
	const QByteArray scope = constantScopeName();                 // 疑似 "kit"
	const QByteArray rewritten = rewriteKey(app, scope, key);      // 键重写
	out = globalSettingGet(app, rewritten, defaultValue);
	return out;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
QByteArray constantScopeName() { return QByteArrayLiteral("kit"); } // 0x005b3e96 — cited
QByteArray rewriteKey(QCoreApplication *, const QByteArray &, const QByteArray &key)
{
	return key; // 0x00760b2c — cited
}
QVariant globalSettingGet(QCoreApplication *, const QByteArray &, const QVariant &def)
{
	return def; // global_setting_get — cited
}
} // namespace
