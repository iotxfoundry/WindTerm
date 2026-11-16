// 出处:0x00880730(855B,decode_escapeBytes 真身)。

#include "Terminal/CharsetProbe.h"

#include <QTextCodec>

// 0x00880730(855B)真身。三条探针与缓存键见头注。
void decodeEscapeBytes(CharsetProbeHost *obj, quint8 charsetId, void *codec)
{
	obj->f00.clear();
	obj->f28.clear();
	obj->f30.clear();
	obj->f38.clear();

	// 缓存门:(charsetId, codec) 二元组
	if (obj->charsetId == charsetId) {
		if (charsetId == 0)
			return;
		if (obj->codec == codec)
			return;
	}

	// 三条探针共用同一个有状态 ConverterState(语料初值 {1,0,0,0})
	QTextCodec::ConverterState state(QTextCodec::ConvertInvalidToNull);
	QTextCodec *const c = static_cast<QTextCodec *>(codec);

	obj->f28 = c->toUnicode("\x1b\b1", 3, &state); // ESC BS '1'
	obj->f30 = c->toUnicode("\x1b\b2", 3, &state); // ESC BS '2'
	obj->f38 = c->toUnicode("\x1b\b3", 3, &state); // ESC BS '3'

	obj->charsetId = charsetId;
	obj->codec = codec;
}
