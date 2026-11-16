// BarPaneTitleRegistry.cpp — King::registerBarsAndPanes 真身(带 0x008a0000 段)。
//
// 出处:FUN_008a1106(12455B)King::registerBarsAndPanes — 真身。
// 语料 12455B 中 ~90% 为 QMap 树操作/QString 引用计的内联展开(0027.c:57345
// 全读);业务语义 = 静态表「条名 → tr 标题」一次建表 + 按名查值。
//
// 表(15 对;raw = QString::fromAscii,strlen 实读;标题 = QMetaObject::tr
// (QObject::staticMetaObject, 串) @008a1147 起;串址全部 .rodata 实读):
//   AppletBar→"Applet Bar"(0x00cb9a98)   KitBar→"Kit Bar"(0x00cb9aa3)
//   MenuBar→"Menu Bar"(0x00cb9aab)       QuickBar→"Quick Bar"(0x00c9f04f)
//   StatusBar→"Status Bar"(0x00cb9ab4)   ToolBar→"Tool Bar"(0x00cb9abf)
//   TransferBar→"Transfer Bar"(0x00cb9ac8)
//   ExplorerPane→"Explorer"(0x00cb9ad5)  FilerPane→"Filer"(0x00c89afa)
//   OutlinePane→"Outline"(0x00cb9ade)    OutputPane→"Output"(0x00ca044d)
//   SenderPane→"Sender"(0x00cb9ae6)      SessionPane→"Session"(0x00cba2c0)
//   TransferPane→"Transfer"(0x00cb9aed)  SearchPane→"Search"(0x00c9f05f)
//   ShellPane→"Shell"(0x00cb9af6)
//
// 语料序(0027.c 实读):
//   首调空树(QMapDataBase::shared_null @008a115x)→ 15 对逐项:
//     树降查找(operator< @008a184c/008a1871)→ 命中覆盖写
//     (QString::operator= @节点+0x20 @008a1be7)→ 未命中 createNode(0x28)
//     (@008a1893;键 @节点+0x18 / 值 @节点+0x20,双 ref++)→ 重配腿
//     FUN_0053d420(@008a1b87)→ 尾 QMapDataBase::recalcMostLeftNode
//     (@008a1bbb)。
//   建表毕 30 个栈 QString 引用清偿(008a1944 区倒序)+ freeTree
//     (@008a32fa/cg 段)。
//   查找腿(函数尾 @008a1c9x 区):树降 operator< 双向门(@008a1d16/
//     008a1d24)→ 命中 *param_1 = 值引用(@008a1e0x piVar18 = 节点+0x20)
//     → 未命中 *param_1 = shared_null(@008a1aea 门)→ freeTree 收尾。
// 消费点:KitBar ctor @008b327c(call 实读)→ QWidget::setWindowTitle
//   @008b3287;KitWindowFactory.cpp:59 / KingMenuBar.cpp 同面 cited。

#include <QMap>
#include <QObject>
#include <QString>

// 出处:FUN_008a1106(12455B)— 真身。建表序 = 语料 local_138 对数组声明序
// (AppletBar→ShellPane;0027.c:57366-57320 逐对 fromAscii+tr 实读),
// 表项键值即注册名(KitBar ctor 传 "KitBar" @008b3269)。
QString kingBarPaneTitle(const QString &rawName)
{
	static const struct { const char *raw; const char *title; } kPairs[] = {
	    {"AppletBar", "Applet Bar"},     // 0x00cb9a98
	    {"KitBar", "Kit Bar"},           // 0x00cb9aa3
	    {"MenuBar", "Menu Bar"},         // 0x00cb9aab
	    {"QuickBar", "Quick Bar"},       // 0x00c9f04f
	    {"StatusBar", "Status Bar"},     // 0x00cb9ab4
	    {"ToolBar", "Tool Bar"},         // 0x00cb9abf
	    {"TransferBar", "Transfer Bar"}, // 0x00cb9ac8
	    {"ExplorerPane", "Explorer"},    // 0x00cb9ad5
	    {"FilerPane", "Filer"},          // 0x00c89afa
	    {"OutlinePane", "Outline"},      // 0x00cb9ade
	    {"OutputPane", "Output"},        // 0x00ca044d
	    {"SenderPane", "Sender"},        // 0x00cb9ae6
	    {"SessionPane", "Session"},      // 0x00cba2c0
	    {"TransferPane", "Transfer"},    // 0x00cb9aed
	    {"SearchPane", "Search"},        // 0x00c9f05f
	    {"ShellPane", "Shell"},          // 0x00cb9af6
	};
	static QMap<QString, QString> s_map; // 008a1b73 QMapDataBase::createData 首调
	if (s_map.isEmpty()) {
		for (const auto &p : kPairs) {
			// 树降查 + 命中覆盖写 @008a1be7;未命中 createNode(0x28) @008a1893
			// (键 +0x18 / 值 +0x20)。QMap insert 同相(含重配腿 FUN_0053d420
			// @008a1b87 与 recalcMostLeftNode @008a1bbb,容器内建)。
			s_map.insert(QString::fromLatin1(p.raw),
			             QObject::tr(p.title)); // QMetaObject::tr(QObject smeta)
		}
	}
	// 查找腿:operator< 双向门 @008a1d16/008a1d24;命中取值引用 @008a1e0x
	// (*param_1 = piVar18 = 节点+0x20);未命中 = shared_null @008a1aea 门。
	const auto it = s_map.constFind(rawName);
	if (it == s_map.constEnd())
		return QString(); // shared_null 引用腿
	return *it;           // 值(语料返回 = 值 QString 换写)
}
