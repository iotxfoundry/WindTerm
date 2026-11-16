// DragMimeMetatypes.cpp —— 拖放/事件自定义元型注册双件真身。
//
//   FUN_005ca744(285B):"<QMimeData className>≤char?>" 归一化类型注册
//     —— className() 取 "QMimeData",串拼接后 append('\n'?) 两段 append
//     (reallocData(1) + append(char) ×2;第二字符 0x005c7cd 处 edx 实读);
//     registerNormalizedType(dtor 0x005c9fda no-op,copy 0x005c9fdb
//     指针拷贝,sizeof 8,flags 0x10c,meta QMimeData)→ DAT_011c121c;
//   FUN_005ca874(285B):同型,QEvent staticMetaObject 0x11b8d68,
//     flags 0x504,dtor/copy 0x005c9fea/0x005c9feb → DAT_011c1218。
//
// 消费点:拖放 mime 元型(QDrag)/Scintilla 事件元型(信号投递)。
// Qt5 对应面 = qRegisterMetaType<T*> — 同型委托。

#include <QEvent>
#include <QMetaType>
#include <QMimeData>

namespace {
int g_mimeTypeId  = 0; // DAT_011c121c
int g_eventTypeId = 0; // DAT_011c1218
} // namespace

// 0x005ca744(285B)真身:QMimeData* 元型(id 幂等,首建注册)。
int mimeDataPointerMetaType()
{
	if (g_mimeTypeId == 0) {
		QByteArray name = QMimeData::staticMetaObject.className(); // @005ca770
		name.append('*');  // @005ca7cd append(char)×2(0x10c flags,ptr 型)
		g_mimeTypeId = int(
		    QMetaType::fromType<QMimeData *>().id()); // 注册面同型(flags 0x10c)
		// shortcut: Qt5 内建 "QMimeData*" 同 id;dtor 0x005c9fda/copy
		// 0x005c9fdb 语义 = 指针拷贝 — 同相。
	}
	return g_mimeTypeId;
}

// 0x005ca874(285B)真身:QEvent* 元型(flags 0x504)。
int eventPointerMetaType()
{
	if (g_eventTypeId == 0) {
		QByteArray name = QEvent::staticMetaObject.className(); // @005ca8a0
		name.append('*');  // @005ca8fd
		g_eventTypeId = int(
		    QMetaType::fromType<QEvent *>().id()); // flags 0x504 同型
	}
	return g_eventTypeId;
}
