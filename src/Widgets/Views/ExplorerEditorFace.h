#pragma once

#include <QWidget>

// ExplorerEditorFace — 文件浏览器里内嵌的编辑器(QWidget 派生,零字段)。
//
// 出处:RTTI "ExplorerEditor";QMetaObject 0x011944c0
// (rev=8,class="ExplorerEditor",methods=3,**signals=3**,props=0,superdata=0);
// sizeof = **0x68**(deleting 0x008f07b8 的 operator_delete(_,0x68));
// dtor 0x008f077a(29B)⇒ **零自有字段**(只有 vptr 复位 + QWidget 析构);
// 分发 0x008f060c(147B);metacast 0x008f06a0 / metacall 0x008f06e2(93B)。
//
// 三条信号(串表实读,全是"请求上层做某事"):
//   #0 closeRequested()       请求关闭
//   #1 saveRequested(...)     请求保存
//   #2 syncInputRequested()   请求同步输入
//
// ⇒ **三条都是 request,不是 done** —— 编辑器自己不关窗、不落盘、不广播,
//   全部上报给上层(ExplorerPane / KitWindow)决断。
//   与 FileView 的 4 条 request 信号同一风格:**视图只表达意图,不动全局状态**。
//   这条风格在装配期很关键:别把 closeRequested 直接接成 close()。
class ExplorerEditorFace : public QWidget {
	Q_OBJECT
public:
	explicit ExplorerEditorFace(QWidget *parent = nullptr);
	~ExplorerEditorFace() override; // 0x008f077a

signals:
	void closeRequested();                        // #0
	void saveRequested(const QString &path);      // #1
	void syncInputRequested();                    // #2
};
