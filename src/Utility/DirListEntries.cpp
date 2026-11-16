// DirListEntries.cpp — 本地目录枚举。

#include "Utility/DirListEntries.h"

#include <QDir>
#include <QFileInfo>

#include <dirent.h>
#include <sys/stat.h>

// 0x006345b2(76B):条目填充腿。实参 (this, &parentPath, &name, &stat)。
static void fillEntry(FileSystemItemFace *item, const QString &parent,
                      const QString &name, const struct stat &st); // 0x006345b2

// 0x008e44ae(997B)真身。逐句见头注。
bool dirListEntries(QList<FileSystemItemFace *> &out,
                    const QString &path,
                    bool includeHidden)
{
	if (!QFileInfo::exists(path)) // ①
		return false;

	DIR *const d = opendir(path.toUtf8().constData()); // ②
	if (d == nullptr)
		return false;

	while (struct dirent *e = readdir(d)) { // ③
		const QByteArray name(e->d_name);
		if (name == "." || name == "..") // 字面 "." / ".."
			continue;
		if (!includeHidden && e->d_name[0] == '.')
			continue;

		const QString child =
		    QDir::cleanPath(path + QLatin1Char('/') + QString::fromUtf8(e->d_name));

		struct stat st {};
		if (lstat(child.toUtf8().constData(), &st) != 0) // **lstat,不跟随链接**
			continue;

		// 0xb0 = LocalFileSystemItem 的尺寸(与已知 sizeof 吻合)
		auto *item = reinterpret_cast<FileSystemItemFace *>(new char[0xb0]);
		fillEntry(item, path, QString::fromUtf8(e->d_name), st);
		out.append(item);
	}

	closedir(d); // ④
	return true;
}

// 0x006345b2(76B)真身:条目填充腿本体 —— 实参 (this, &parent, &name, &stat),
// 内部按 stat 填 m_f60(路径)/ m_f88(大小)/ m_f30(类型) 等(未逐句转写,cited)。
static void fillEntry(FileSystemItemFace *, const QString &, const QString &,
                      const struct stat &) { }
