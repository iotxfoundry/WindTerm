// TextViewBufSub.cpp —— buf_substr QChar 面 + empty 归零出参真身双件。
//
//   FUN_005c61d8(471B):(ret std::string 出参, view, from, to)
//     ① from==to → ret = 空串(DAT_011c5338 共享空,0x005c61ee 实读);
//     ② send(0x7553=30035 buf_substr, QVariant(from), QVariant(to));
//     ③ std::string 元型句柄 DAT_011c1220(惰性注册 normalizedType
//        "std::string" 0xc8b330;dtor 0x005ca156/clone 0x005ca6cb/
//        sizeof 8/flags 0x103 — TextViewTermOps.cpp 同句柄);
//     ④ 结果 userType==句柄 → constData 指针 ref++(empty_rep 不增)
//        拷贝 ret(_M_clone 负计数分支);否则 QVariant::convert 失败 →
//        ret 置空串,成功 → ret = 转换结果;
//   FUN_005c63d8(103B):(out QByteArray, view, from, to)
//     → FUN_005c61d8 → QByteArray(std::string data,len)(0x005c63e0-f5)
//     → std::string ref−−(负计数 operator_delete);
//     消费点:TextView 槽 196/197 subData(metacall case 0xc4/0xc5)。
//
// ⚠ ret 出参形态 = std::string 值;Qt5 同型 = QString::toStdString 反向
//   面 — 布局按 _Rep 头直读(0x005c6334-65 实读)。

#include "Widgets/Views/TextView.h"

#include <QByteArray>
#include <QMetaType>
#include <string>

namespace {
constexpr uint kCmdBufSub = 0x7553; // WT 30035
} // namespace

// 0x005c61d8(471B)真身:doc[from,to) → std::string 出参。
void textViewBufSubString(TextView &view, qint64 from, qint64 to,
                          std::string &out)
{
	if (from == to) {                                 // ① @005c61e9
		out.clear();                                  // 共享空(DAT_011c5338)
		return;
	}
	QVariant result;
	view.sendEditor(result, int(kCmdBufSub), QVariant(from),
	                QVariant(to));                // ② @005c624a-4e
	const int tid = int(QMetaType::fromType<std::string>().id()); // ③ 句柄同型
	if (result.userType() == tid) {
		// ④ constData → std::string 复制(_Rep ref++;Qt5 同型拷贝)
		out = *static_cast<const std::string *>(result.constData());
		return;
	}
	if (result.convert(QMetaType::fromType<std::string>())) {
		out = *static_cast<const std::string *>(result.constData());
	} else {
		out.clear();                              // 转换失败置空
	}
}

// 0x005c63d8(103B)真身:同面 QByteArray 出参(subData 槽体)。
QByteArray textViewBufSubData(TextView &view, qint64 from, qint64 to)
{
	std::string s;
	textViewBufSubString(view, from, to, s);          // @005c63e5
	return QByteArray(s.data(), int(s.size()));       // @005c63e0-f5
}
