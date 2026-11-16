// PasswordQuality.cpp — 密码质量评分族(见头注出处)。

#include "Widgets/Views/PasswordQuality.h"

#include <QProgressBar>

#include "App/ApplicationTheme.h"

// 出处:0x00561af0(430B)真身。
int passwordQualityScore(const QString &text)
{
	const int len = text.size();
	int upper = 0, lower = 0, digit = 0, other = 0, runLength = 0;
	ushort prev = 0;

	if (len > 0) {
		const QChar *d = text.constData();
		for (int i = 0; i < len; ++i) {
			const ushort u = d[i].unicode();
			// 分类(0xe/0xf = QChar::Letter_UpperCase/LowerCategory 语料字面)
			if (u - 0x41 < 0x1a || QChar::category(u) == 0xe)
				++upper;
			else if (u < 0x80 && u - 0x61 < 0x1a)
				++lower;
			else if ((u >= 0x80 && QChar::category(u) == 0xf)
			         || (u < 0x80 && u - 0x61 < 0x1a))
				++lower;
			else if (u - 0x30 < 10 || (u >= 0x80 && QChar::isNumber(u)))
				++digit;
			else
				++other;

			if (i != 0) {
				if (QChar::category(prev) == QChar::category(u)) {
					if (i < 0xb) // 语料:i<0xb 才计 run
						++runLength;
				} else {
					--runLength;
				}
			}
			prev = u;
		}
	} else {
		runLength = 0;
	}

	int score;
	if (len > 0 && len - 1 >= 0) { // 语料以"长度-1==i"出口落到基分段
		if (len < 5)
			score = 0;
		else if (len < 8)
			score = 5;
		else
			score = 0x14;

		auto addClass = [&score](int n) {
			if (n != 0)
				score += (n == 1) ? 10 : 0x14;
		};
		addClass(upper);
		addClass(lower);
		addClass(digit);
		addClass(other);
	} else {
		score = 0; // len<=0:语料 local_4c=0、iVar6=0
		runLength = 0;
	}

	score -= runLength;
	if (score < 1)
		score = 1;
	if (score > 100)
		score = 100;
	return score;
}

// 出处:0x00561c9e(129B)真身。
void passwordQualityApply(QProgressBar *meter, const QString &text)
{
	const int score = passwordQualityScore(text); // @00561ca7 直调
	meter->setValue(score);                       // @00561cb3
	meter->setProperty("state",
	                   score < 0x3c ? QVariant(QStringLiteral("Error"))
	                                : QVariant()); // @00561cb8-cc("state"/"Error" 指针实读)
	King::refreshWidgetStyle(meter, false);       // @00561ced(repaint=0)
}
