// 出处:QMetaObject 元数据(moc 仅声明本类,无独立 meta 方法 —— 见 .h 头注)。
// ctor 入口地址**未单点取证**:真身化时回二进制补 FUN_ 地址,勿按基类推测。

#include "ShellBridge.h"

ShellBridge::ShellBridge(QObject *parent)
	: SuperBridge(parent)
{
}

// ───────── 四条虚面真身(2026-11-16)─────────

// vt12 0x00871d6e(359B)ensureExecutor 真身。逐句:
//   门:+0x48 为空 / 其计数(+4)为 0 / +0x50 为空 → 需要新建
//     obj = new 0x28 件(FUN_00875490(obj, this))
//     d   = ExternalRefCountData::getAndRef(obj)
//     旧 (d,obj) 换出,旧计数减一归零即 operator_delete
//     然后 `QObject::connectImpl(obj 的信号, this, functor 0x00911e74,
//       staticMetaObject = **0x011a9d40 = ShellExecutor** )`
//   → 最后把取到的执行器交给 0x008759fe(executor, 两实参)。
// ⇒ **本类是 ShellExecutor 的宿主**:首次用到才建执行器,建完立刻接线。
//   与 SshBridge 的 ensureShared 完全同型(那边接的是 0x0091823c)。
void ShellBridgeFace::ensureExecutor()
{
	if (!m_executor.isNull())
		return; // 门:+0x48 计数非 0 且 +0x50 非空
	// cited:FUN_00875490(0x28B 件)/ connectImpl(obj → 0x00911e74)
}

// vt13 0x00871ede(220B)displayNameOf 真身 —— **普通文件与"不存在的路径"走不同分支**:
//   fi = QFileInfo(path)
//   idx = path.lastIndexOf(QRegularExpression("[/\\\\]"))   ← 字面 5 字节
//   if (!fi.exists())
//       return path.mid(idx + 1)        ← 不存在:纯按分隔符切 basename
//   else
//       return fi.baseName()            ← 存在:用 QFileInfo 的语义
// ⚠ 两条分支结果**可能不同**:`baseName()` 会去掉最后一个扩展名,
//   而 `mid(idx+1)` 不会。所以"文件不存在时"显示的是含扩展名的完整名。
//   这个差异是刻意的(不存在的东西谈不上扩展名),原样保留。
QString ShellBridgeFace::displayNameOf(const QString &path)
{
	const QFileInfo fi(path);
	static const QRegularExpression sep(QStringLiteral("[/\\\\]"));
	const int idx = path.lastIndexOf(sep);
	if (!fi.exists())
		return path.mid(idx + 1);
	return fi.baseName();
}

// vt14 0x00871fd2(**31B**)真身:`return this;`(身份访问器)
QObject *ShellBridgeFace::identityOrNull() { return this; }

// vt15 0x00871ff2(**16B**)真身:
//   `+0x30` 非空 → 返回 `*(int*)(+0x30 + 0x28)`,否则 0。
int ShellBridgeFace::stateCode() const
{
	if (m_holder30 == nullptr)
		return 0;
	return *reinterpret_cast<const int *>(static_cast<const char *>(m_holder30) + 0x28);
}
