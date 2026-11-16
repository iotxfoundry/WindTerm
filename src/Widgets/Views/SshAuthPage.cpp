// 出处:0x00592e5a(2082B,ssh_auth_form 真身)。

#include "Widgets/Views/SshAuthPage.h"

#include <QByteArray>
#include <QFileInfo>
#include <QFormLayout>
#include <QIcon>
#include <QLabel>
#include <QTimer>
#include <QWidget>

namespace {
void *makePasswordField(void *parent, int kind);      // 0x005646ae(0x90) — cited
void *makeFileField(bool flag, const QString &text, void *parent); // 0x005628c0(0x80) — cited
void setPlaceholder(void *field, const QString &text); // 0x0058dac2 — cited
void appendPage(void *container, QWidget *page, const QString &title, const QIcon &icon,
                const QString &id);                   // 0x005abf12 — cited
QString appPath(const QString &rel);                  // 0x0075cb08 — cited
} // namespace

// 0x00592e5a(2082B)真身。四个方法与四条结论见头注。
void sshBuildAuthPage(void **host, const char *methodName)
{
	if (methodName == nullptr)
		return;
	// host[1]+0xa0 门控
	if (*reinterpret_cast<void **>(static_cast<char *>(host[1]) + 0xa0) == nullptr)
		return;

	auto *const page = new QWidget(nullptr, Qt::Widget);
	auto *const form = new QFormLayout(nullptr);

	// ② 对象名 = 方法名
	page->setObjectName(QString::fromLatin1(methodName));
	// ③ WrapLongRows(2)
	form->setRowWrapPolicy(QFormLayout::WrapLongRows);

	const QString method = QString::fromLatin1(methodName);

	if (method == QLatin1String("None")) {
		auto *const label = new QLabel(
		    QStringLiteral("<font color=\"darkorange\">%1</font>")
		        .arg(QStringLiteral("No supported authentication methods available.")),
		    static_cast<QWidget *>(host[2]));
		label->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter); // 0x84
		// 行号折叠未核 ⇒ 追加
		form->insertRow(form->rowCount(), label);
	} else if (method == QLatin1String("Password")) {
		void *const field = makePasswordField(host[3], 3);
		form->insertRow(form->rowCount(), QStringLiteral("&Password:"),
		                static_cast<QWidget *>(field));
	} else if (method == QLatin1String("Keyboard Interactive")) {
		// 清空 host[4] 的 +0x48 列表后异步补建
		auto *const node = static_cast<char *>(host[4]);
		auto **const listSlot = reinterpret_cast<void **>(node + 0x48);
		*listSlot = nullptr;
		QTimer::singleShot(0, static_cast<QObject *>(host[4]), [] { });
	} else if (method == QLatin1String("Public Key")) {
		auto *const fileField = makeFileField(true, QString(), host[5]);
		void *const passField = makePasswordField(host[5], 3);

		// 身份文件为空 → 用 "~/.ssh/id_rsa" 展开后判存在;
		// 已有值 → 直接填进文件框并全选
		auto *const identPath =
		    *reinterpret_cast<QByteArray **>(static_cast<char *>(host[5]) + 0x08);
		if (identPath->size() == 0) {
			const QString candidate = appPath(QStringLiteral("~/.ssh/id_rsa"));
			if (QFileInfo(candidate).exists())
				*identPath = candidate.toUtf8(); // 存在才写回
			else
				setPlaceholder(fileField, candidate); // 不存在 → 只给提示
		} else {
			setPlaceholder(fileField, QString::fromUtf8(*identPath));
			// 语料:QLineEdit::selectAll()
		}
		*reinterpret_cast<quint8 *>(static_cast<char *>(fileField) + 0x70) = 1; // 标记"是文件"
		setPlaceholder(passField, QStringLiteral("Empty for no passphrase"));

		form->insertRow(form->rowCount(), QStringLiteral("&Identity file:"),
		                static_cast<QWidget *>(fileField));
		form->insertRow(form->rowCount(), QStringLiteral("&Passphrase:"),
		                static_cast<QWidget *>(passField));
		// 文件框信号 → host[0] 的槽(0x0058f316)
	}

	page->setLayout(form);
	// ⑥ 分页标题 = tr(方法名)
	appendPage(host[0], page, method, QIcon(), QString());
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void *makePasswordField(void *, int) { return nullptr; }                       // 0x005646ae — cited
void *makeFileField(bool, const QString &, void *) { return nullptr; }          // 0x005628c0 — cited
void setPlaceholder(void *, const QString &) { }                                // 0x0058dac2 — cited
void appendPage(void *, QWidget *, const QString &, const QIcon &, const QString &) { } // 0x005abf12 — cited
QString appPath(const QString &rel) { return rel; }                             // 0x0075cb08 — cited
} // namespace
