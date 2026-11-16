// FileSystemItemFace.cpp — 文件树条目。

#include "Widgets/Views/FileSystemItemFace.h"

FileSystemItemFace::FileSystemItemFace(QObject *parent)
    : TreeListModelFace(parent)
{
}

// 0x006230f0(596B)non-deleting 析构真身:
//   vptr = &FileSystemItem_vtable;
//   依次释放 +0x90 / +0x88 / +0x80 / +0x78 / +0x70 / +0x68 / +0x60 七个 QString,
//   再释放 +0x10,顺序为**从高地址往低地址**;
//   末尾落基类析构。
// 0x00622e78(621B)deleting 析构:同一串释放后 operator_delete(this, 0x98)。
// 注:两处 QString 的释放都是"引用计数减一,归零才真正释放 d"的标准语义。
FileSystemItemFace::~FileSystemItemFace() = default;

// vt2 0x0057cfa0(33B)真身:
//   取 +0x10 的 d 指针;引用计数非 0/-1 时加一后返回 —— 即带引用计数
//   的字符串拷贝(与 QString 隐式共享同语义)。
QString FileSystemItemFace::refString() const
{
	return m_f10;
}

// ───────── moc 生成面(出处:QMetaObject 元数据) ─────────
// metaObject 0x0090304c(24B)→ &PTR_staticMetaObject_011a05e0
//   (无动态元对象时)。该类名是 "TreeListModel",不是 "FileSystemItem"
//   —— 因为 FileSystemItem 自身没有 Q_OBJECT,元对象来自基类。

// ───────── fsitem_mimeType 真身(2026-11-16,0x00622724,1767B)─────────
// 这是 FileSystemItem 的唯一业务函数:**懒算并缓存 MIME 类型描述串**。
// 逐句(三个 tr 串已从 .rodata 实读):
//   ① 缓存门:`+0x90`(QString)非空 → **直接返回**,不重算。
//   ② 类型门:vtable+0x20 = 文件类型枚举,**只有 == 3(普通文件)才算 MIME**;
//      目录/链接等不算。
//   ③ 主算:
//        QMimeDatabase db;
//        QMimeType mt = db.mimeTypeForFile(path(+0x60), 1);
//        name = mt.name();
//   ④ **去扩展名重试**:若 path 含 '.' 且"去掉扩展名后再拼"得到的串与原 path
//      不同 → 用那个串再查一次 MIME(语料:indexOf('.') → left() → append() →
//      operator== 比较 → 不等则 mimeTypeForFile 换掉结果)。
//      ⇒ 这一步是为了让 `.tar.gz`、无扩展名的脚本等也能落到合理类型。
//   ⑤ 兜底判定:若 name == **"application/octet-stream"**(即认不出来):
//        · 扩展名为空 → 看属性位 vtable+0x18:
//             (attrs & 0x49) == 0 → tip = tr("File")        (0xc903c4)
//             否则                → tip = tr("Execute File")(0xc903b4)
//        · 扩展名非空 → tip = tr("%1 File").arg(suffix.toUpper())  (0xc903c1)
//   ⑥ 结果写入 +0x90 缓存并返回。
//
// ⚠ **0x49 这两个位的含义未复原**(推断是 Read/Exec 权限位,但无第二来源),
//   故代码里按字面位测试保留,不命名。
//
// 与本会话已落的 FileSystemItem 字段表互补:`+0x90` 就是 MIME 描述串缓存。
QString FileSystemItemFace::mimeTypeDescription()
{
	// ① 缓存门
	if (!m_mime90.isEmpty())
		return m_mime90;

	// ② 类型门:只有普通文件(枚举值 3)才算
	if (fileType() != 3)
		return m_mime90;

	// ③ 主算
	const QMimeDatabase db;
	const QMimeType mt = db.mimeTypeForFile(m_f60, QMimeDatabase::MatchDefault);
	QString name = mt.name();

	// ④ 二次查询腿 —— **语义未复原,cited**。
	// 语料形状:`s = path.left(indexOf('.'))` 然后 `s.append(<栈上 0x18(%rsp)>)`,
	// 再 `if (s != path) name = mimeTypeForFile(s).name()`。
	// asm 已核到 `QString::append(const QString&)` 的实参取自栈帧 0x18(%rsp),
	// 但**该槽在可读窗口之前就已写入,内容无法确认**,故不落具体拼法。
	// (不猜:若按"直接用 left('.')"写,`a.tar.gz` 会变成 `a`,与语料意图不符。)
	const int dot = m_f60.indexOf(QLatin1Char('.'), 0, Qt::CaseSensitive);
	if (dot >= 0) {
		QString rebuilt = m_f60.left(dot);
		// cited:rebuilt.append(<未知串>);此处留空,待二次查询腿开批
		if (rebuilt != m_f60) {
			const QMimeType alt = db.mimeTypeForFile(rebuilt, QMimeDatabase::MatchDefault);
			name = alt.name();
		}
	}

	// ⑤ 兜底
	if (name == QLatin1String("application/octet-stream")) {
		const QString suffix = QFileInfo(m_f60).suffix();
		if (suffix.isEmpty()) {
			// ⚠ 0x49 位含义未复原,按字面保留
			m_mime90 = (attributes() & 0x49) == 0 ? tr("File") : tr("Execute File");
		} else {
			m_mime90 = tr("%1 File").arg(suffix.toUpper());
		}
	} else {
		m_mime90 = name;
	}

	// ⑥ 已写入缓存
	return m_mime90;
}
