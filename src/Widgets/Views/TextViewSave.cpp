// TextViewSave.cpp —— TextView 保存腿真身
// (s_text_unifyEolOnSave_5c8054,1661B;方法表槽 207 unifyEol)。
//
// 语料逐句(ret=path 出参, view, path inout, keepSelection, keepCaret):
//   ① 动态_cast 沿父链(+8/+0x10)找 MainWindow(typeinfo 0x011a69d0,
//      "10MainWindow" 实读)——对话框父窗备;
//   ② path = path.trimmed();FUN_005c0782(cancelAutoComplete 0x835 +
//      FUN_005c0770 timer stop);FUN_005c8030(=0x005c7e84 查
//      MessageBar → 虚调 +0x20)——"FileErrorMessage" 名查找前置;
//   ③ path 空:保存对话框
//      filters = "Text Files (*.txt)" / "Text Files (*.txt); Any Files (*)"
//      dir = QStandardPaths::writableLocation(1)(Documents)
//      → save_file_dialog_exec(1,0,...)— cited(Qt 对话框面);
//      命中项回写 path;仍空 → 返回;
//   ④ globalSettingGet(qApp,"text.unifyEolOnSave",false)→ toBool 真 →
//      eol = FUN_005b6eaa(0x7578 toInt)→ FUN_005c11f0(0x757a setEol +
//      eolChanged 发射);
//   ⑤ FUN_005b5d68(0x7539)(30009;无参读);
//   ⑥ list = [path, false, 0,
//        keepCaret ? FUN_005ba54e(view,-1)(0xa19=2585)→toLongLong : 0,
//        keepCaret ? FUN_005ba388(view,-1)(0xa1b=2587)→toLongLong
//                  : FUN_005b83b8(view)(0x7d6=2006)→toLongLong]
//      → sendEditor(0x7559)(30041)→ toString 回写 path;
//      ⓶ sendEditor(0x7537)(30007 inline)——收尾状态读;
//   ⑦ ⑤(0x7537)结果非空(错误消息):format "%1:\n%2" arg(err,path)
//      → tr("Save file failed!" 0xc8b3b8)→ format_message_html
//      (0x005c728e,键 "FileErrorMessage")→ path 清空;
//      空且 keepCaret → FUN_005be404(0x7de=2014)。
//
// ⚠ save_file_dialog_exec / format_message_html / 0x7559 引擎写文件体
//   均为对侧组件(Dialogs/Engine),不在此落 — cited。

#include "Widgets/Views/TextView.h"

#include <QStandardPaths>
#include <QVariant>
#include <QVariantList>

#include "Editor/Config/CTerminalConfig.h" // global_setting_get 值卫面(0x0075c458)

namespace {
constexpr uint kCmdCancelAutoComplete = 0x835;  // SCI_AUTOCCANCEL
constexpr uint kCmdGetSelPosA         = 0xa19;  // 2585
constexpr uint kCmdGetSelPosB         = 0xa1b;  // 2587
constexpr uint kCmdGetDocLen          = 0x7d6;  // 2006(inline)
constexpr uint kCmdWriteFile          = 0x7559; // WT 30041
constexpr uint kCmdReadErr            = 0x7537; // WT 30007
constexpr uint kCmdReadState          = 0x7539; // WT 30009
constexpr uint kCmdSetEol             = 0x757a; // WT 30074
constexpr uint kCmdReadEol            = 0x7578; // WT 30072
constexpr uint kCmdRestoreState       = 0x7de;  // 2014
} // namespace

namespace {
QVariant send(TextView &view, uint cmd, const QVariant &a = QVariant(),
              const QVariant &b = QVariant())
{
	QVariant result;
	view.sendEditor(result, int(cmd), a, b);
	return result;
}
} // namespace

// 0x005c8054(1661B)真身。返回值 = 出参 path(空 = 用户取消/失败)。
QString textViewUnifyEolOnSave(TextView &view, QString path,
                               bool keepSelection, bool keepCaret)
{
	Q_UNUSED(keepSelection);
	// ② 收尾 autocomplete + MessageBar 检视(0x005c0782/0x005c8030)
	send(view, kCmdCancelAutoComplete);          // FUN_005c0782
	// FUN_005c8030("FileErrorMessage" 查找+虚调)— cited

	// ③ path 空 → 保存对话框(cited;Qt 面)
	if (path.trimmed().isEmpty()) {
		// filters:"Text Files (*.txt)" / "…; Any Files (*)",
		// dir = QStandardPaths::writableLocation(1)— 0x005c840a-53
		const QString dir = QStandardPaths::writableLocation(
		    QStandardPaths::DocumentsLocation);
		Q_UNUSED(dir); // save_file_dialog_exec — cited(Dialogs 侧)
		return QString();                          // LAB_005c84ba(仍空返回)
	}

	// ④ unifyEolOnSave 全局门
	if (CTerminalConfig::instance()
	        ->value(QStringLiteral("text.unifyEolOnSave"))
	        .toBool()) {                            // global_setting_get 0x0075c458
		const int eol = send(view, kCmdReadEol).toInt();     // FUN_005b6eaa
		send(view, kCmdSetEol, QVariant(eol));               // FUN_005c11f0
	}

	// ⑤ 无参读(0x7539)— 结果弃置(语料 local_58 析构不消费)
	send(view, kCmdReadState);

	// ⑥ 写文件(0x7559):[path,false,0,posA,posB] → toString
	const qint64 posA = keepCaret
	                        ? send(view, kCmdGetSelPosA,
	                               QVariant((long long)-1)).toLongLong() // 0x005ba54e
	                        : 0;
	const qint64 posB = keepCaret
	                        ? send(view, kCmdGetSelPosB,
	                               QVariant((long long)-1)).toLongLong() // 0x005ba388
	                        : send(view, kCmdGetDocLen).toLongLong();    // 0x005b83b8
	const QVariant written = send(view, kCmdWriteFile,
	                              QVariant(QVariantList{
	                                  path, QVariant(false), QVariant(0),
	                                  QVariant(posA), QVariant(posB) }));
	path = written.toString();

	// ⓶ 0x7537 错误读(FUN_005be404 前置)
	const QString err = send(view, kCmdReadErr).toString();
	if (err.isEmpty()) {
		if (keepCaret)
			send(view, kCmdRestoreState);           // FUN_005be404(0x7de)
	} else {
		// ⑦ "%1:\n%2" arg(err,path)→ tr("Save file failed!")
		//   → format_message_html(0x005c728e,"FileErrorMessage")— cited
		path.clear();                               // LAB_005c84ba 前清空
	}
	return path;
}
