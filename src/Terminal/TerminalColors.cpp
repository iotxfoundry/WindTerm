// 出处:0x0075319a / 0x0095021a / 0x0094a5ee / 0x0094fd2c /
//       0x009508c8 / 0x00950b52(六个自由函数真身)。

#include "Terminal/TerminalColors.h"

// ── 被委托的既有件(各有出处,本批只转写调用面)────────────────────────
// 0x0076840e:窗格 → 主题对象
static void *paneTheme(qintptr pane);
// 0x007528e6:按 id 在主题里查方案
static void *themeScheme(quint64 schemeId, void *theme);
// 0x00752c8e:方案不存在时现场新建(s_scheme_theme_752c8e)
static void *themeSchemeCreate(quint64 schemeId, void *theme, qintptr pane);
// 0x009b94f6:取默认样式节点
static void *defaultStyleNode(void *scheme);
// 0x009bXXXX:有序字符串表二分查(strlist_bsearch)
static void *strlistBsearch(void *scheme, const char *key);
// 0x007528xx:当前活动窗格的 activeMainPane
static qintptr activeMainPane();

// 0x0075319a(95B)真身:
//   pane == 0 → 用 qApp 的活动窗格;
//   主题为空 → 0;
//   查不到方案 → 现建一个。
void *TerminalColors::activeScheme(quint64 schemeId, qintptr pane)
{
	if (pane == 0)
		pane = activeMainPane();

	void *const theme = paneTheme(pane);
	if (theme == nullptr)
		return nullptr;

	void *s = themeScheme(schemeId, theme);
	if (s == nullptr)
		s = themeSchemeCreate(schemeId, theme, pane);
	return s;
}

// 0x009ba94c(25B)真身:命中即返回;**未命中返回默认样式节点**(不是 nullptr)。
void *TerminalColors::schemeLookup(void *scheme, const char *key)
{
	void *const node = strlistBsearch(scheme, key);
	if (node != nullptr)
		return node;
	return defaultStyleNode(scheme);
}

// 0x0095021a(12B)真身:转发到 +0xe00 上的方案对象。
void *TerminalColors::lookupStyle(const Face &self, const char *key)
{
	return schemeLookup(self.fE00, key);
}

// 0x0094a5ee(8B)真身:节点首字段所指内层对象的 +0x40 字节。
// 语料: `return *(undefined1 *)(*param_1 + 0x40);` —— 两级间接,原版**不判空**。
quint8 TerminalColors::styleFlagOf(void *node)
{
	char *const inner = *static_cast<char **>(node);
	return static_cast<quint8>(inner[0x40]);
}

// 0x0094fd2c(90B)真身:界内取色,界外给无效色。
QColor TerminalColors::paletteAt(const Face &self, int index)
{
	if (index >= 0 && index < static_cast<int>(self.fE18.size()))
		return self.fE18[static_cast<size_t>(index)];
	// 语料写 0xffff00000000 + 后续清零 = QColor() 默认位形(Invalid)
	return QColor();
}

// 0x009508c8(611B)真身:三个键 → 三个标志字节 → 4 字节向量。
// 语料把 4 字节当**一个字**在栈上拼(CONCAT11/12/13),再整块拷进向量;
// 第 4 字节恒 0。
void TerminalColors::terminalStyleFlagsInit(Face &self)
{
	const quint8 b0 = styleFlagOf(lookupStyle(self, "grep.match"));
	const quint8 b1 = styleFlagOf(lookupStyle(self, "text.removed"));
	const quint8 b2 = styleFlagOf(lookupStyle(self, "text.inserted"));
	const quint8 flags[4] = { b0, b1, b2, 0 };
	self.fDE8.assign(flags, flags + 4);
}

// 0x00950b52(1099B)真身。偏移与默认值逐条对照头注。
void TerminalColors::terminalColorsInit(Face &self)
{
	self.fE00 = activeScheme(0, 0); // +0xe00 方案
	self.fE08 = 0;                  // +0xe08
	self.fE10 = 0;                  // +0xe10
	self.fB00 = 0;                  // +0xb00

	self.fCC0 = 0; // +0xcc0 = 0x100000000 的低半
	self.fCC4 = 1; // +0xcc0 的高半
	self.fCC8 = 0;

	self.fD54 = 4; // +0xd54 = 4
	self.fD5C = 0;
	self.fD58 = 0;
	self.fD90 = 0;
	self.fD98 = 1.5; // 0x3ff8000000000000

	self.fCD8 = 1; // +0xcd8 = 0x100000001
	self.fCDC = 1;
	self.fCE0 = 8.0;               // 0x4020000000000000
	self.fCE8 = &kUnsetSentinel;   // &DAT_bff0000000000000
	self.fCF0 = &kUnsetSentinel;
	self.fCF8 = 8.0;
	self.fD00 = &kUnsetSentinel;

	self.fD08 = 1;
	self.fDA0 = 0;
	self.fD30 = 0;
	self.fD38 = 1;
	self.fD34 = 1;
	self.fD0C = 1;
	self.fD10 = 1; // +0xd10 = 1(qword:1 / 0)
	self.fD14 = 0;
	self.fD3C = 1; // +0xd3c = 1(qword:1 / 0)
	self.fD40 = 0;
	self.fD44 = 0;
	self.fD48 = 0;
	self.fD50 = 0;
	self.fD52 = 0;
	self.fDD8 = 0;

	self.fDE0 = defaultStyleNode(self.fE00); // +0xde0

	// 16 色 ANSI：**经典 VGA 调色板**，但三处偏离教科书值
	// （正常蓝 0x0000ee、正常白 0xe5e5e5、高亮蓝 0x5c5cff）—— 原样保留。
	static const char *const kAnsi[16] = {
		"0x000000", "0xcd0000", "0x00cd00", "0xcdcd00",
		"0x0000ee", "0xcd00cd", "0x00cdcd", "0xe5e5e5",
		"0x7f7f7f", "0xff0000", "0x00ff00", "0xffff00",
		"0x5c5cff", "0xff00ff", "0x00ffff", "0xffffff",
	};
	QColor colors[16];
	for (int i = 0; i < 16; ++i)
		colors[i].setNamedColor(QLatin1String(kAnsi[i]));
	self.fE18.assign(colors, colors + 16);

	terminalStyleFlagsInit(self); // 尾调 0x009508c8
}

// ── 未转写的委托件(cited)────────────────────────────────────────────
static void *paneTheme(qintptr) { return nullptr; }                       // 0x0076840e — cited
static void *themeScheme(quint64, void *) { return nullptr; }             // 0x007528e6 — cited
static void *themeSchemeCreate(quint64, void *, qintptr) { return nullptr; } // 0x00752c8e — cited
static void *defaultStyleNode(void *) { return nullptr; }                 // 0x009b94f6 — cited
static void *strlistBsearch(void *, const char *) { return nullptr; }     // 0x009ba94c 内 bsearch — cited
static qintptr activeMainPane() { return 0; }                             // window_activeMainPane — cited
