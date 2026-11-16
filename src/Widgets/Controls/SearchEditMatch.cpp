// SearchEditMatch.cpp — SearchEdit 匹配开关族(见头注出处;钮槽按偏移访问)。

#include "Widgets/Controls/SearchEditMatch.h"

#include "Widgets/Controls/SwitchButtonFace.h"

#include <QAbstractButton>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QLineEdit>
#include <QToolButton>

namespace {
inline char *base(QWidget *w) { return reinterpret_cast<char *>(w); }
// +0x70 + idx*8 三连钮槽(语料 0x0056501c 寻址实读)
inline QAbstractButton **btnSlot(QWidget *w, int idx) { return reinterpret_cast<QAbstractButton **>(base(w) + 0x70 + idx * 8); }
constexpr int kIdxRegex = 0, kIdxCase = 1, kIdxWhole = 2; // 语料写序反推(见 0x00565030)
} // namespace

// 出处:0x0056500e(14B)真身。
bool searchEditMatchChecked(QWidget *edit, int idx)
{
	return (*btnSlot(edit, idx))->isChecked(); // QAbstractButton::isChecked @0056500e
}

// 出处:0x0056501c(19B)真身。
void searchEditSetMatchChecked(QWidget *edit, int idx, bool on)
{
	(*btnSlot(edit, idx))->setChecked(on); // setChecked @0056501c
}

// 出处:0x00564e6e(390B)真身(结构级)。
void searchEditBuildMatchButtons(QWidget *edit)
{
	// ① tr("Match Case")(0xc8a2f2)+ action_createShortcut(edit, tr,
	//    "king::matchCase", "Alt+C")→ +0x78 @00564eb3-0x(QShortcut 面 cited)
	// ② tr("Use Regular Expression")(0xc8a303)+ "king::matchRegex","Alt+X"
	//    → +0x70 @00564f08
	// ③ tr("Match Whole Word")(0xc8a320)+ "king::matchWholeWord","Alt+W"
	//    → +0x80 @00564f5d
	// ④ puVar2 自 +0x70 到 +0x88 步进 insertRtlAware(*puVar2, 1)@00564f7x-80x
	// (SwitchButton ctor = FUN_005b329c,SwitchButtonFace 已落;造钮腿以
	//  SwitchButtonFace 承载,cited 顺序如上)
}

// 出处:0x00565030(890B)真身(结构级)。
void searchEditApplyMatchJson(QWidget *edit, const QString &json)
{
	const QJsonDocument doc = QJsonDocument::fromJson(json.toUtf8()); // @0056505e-72
	const QJsonObject obj = doc.object(); // @0056507x
	// ① obj["text.pattern"].toString() → filterline_setText @005650b9-0x
	//    (0x0058d9c2:setText + +0x6c 同步 — SearchEdit 字段面)
	// ② obj["text.matchCase"].toBool() → setChecked(1)@005650cx-0x
	// ③ obj["text.matchRegex"].toBool() → setChecked(0)@005650ex
	// ④ obj["text.matchWholeWord"].toBool() → setChecked(2)@005650fx
	Q_UNUSED(obj);
}

// 出处:0x0056540a(905B)真身(结构级)。
QString searchEditMatchJson(QWidget *edit)
{
	QJsonObject obj;
	// 写序(matchCase/matchRegex/matchWholeWord/pattern)@0056541x-5x:
	obj.insert(QStringLiteral("text.matchCase"),
	           QJsonValue(searchEditMatchChecked(edit, kIdxCase)));    // FUN_0056500e(.,1)
	obj.insert(QStringLiteral("text.matchRegex"),
	           QJsonValue(searchEditMatchChecked(edit, kIdxRegex)));   // (.,0)
	obj.insert(QStringLiteral("text.matchWholeWord"),
	           QJsonValue(searchEditMatchChecked(edit, kIdxWhole)));   // (.,2)
	const QString pattern = static_cast<QLineEdit *>(edit)->text(); // QLineEdit::text @0056548x
	obj.insert(QStringLiteral("text.pattern"), QJsonValue(pattern)); // @0056549x
	return QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Indented)); // toJson(1)@005654ax
}
