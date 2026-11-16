// MessageBarLookup.cpp —— 按名找 MessageBar 子件 + 大块文本追加预检。
//
// 消费点:0x008339c0 s_SyncChannelMessage(384B,查后转发)/
//         0x005c8030(35B,查后虚调用 +0x20)。

#include "Widgets/Bars/MessageBarFace.h"

#include <QWidget>

// 0x005c7e84(411B)真身:qt_qFindChildren_helper(widget, "", MessageBar
// staticMetaObject 0x0119a2e0, 1) → 顺序扫,命中 objectName == name 的
// MessageBar 返回,无命中返回 0。
// 语料:表 >1 时先 0x005caa30 QListData::detach(119B)— 引用计数 detach
// 对 Qt5 容器无观察差异(findChildren 每次重新收集)— 同相。
MessageBarFace *findMessageBarByName(QWidget *widget, const QString &name)
{
	const QList<MessageBarFace *> bars =
	    widget->findChildren<MessageBarFace *>(); // @005c7ecc helper 调用
	for (MessageBarFace *bar : bars) {           // @005c7f9e-e0 顺序扫
		if (bar->objectName() == name)           // @005c7f85 operator==
			return bar;
	}
	return nullptr;
}
