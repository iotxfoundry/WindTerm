// SafeEditBehavior.cpp — SafeEdit 行为族(见头注出处;宿主私有字段按偏移访问)。

#include "Widgets/Controls/SafeEditBehavior.h"

#include "Widgets/Controls/SafeEditFace.h"

#include <QEvent>
#include <QFocusEvent>
#include <QLineEdit>
#include <QStyle>
#include <QStyleOptionFrame>
#include <QToolButton>
#include <QToolTip>

#include "App/ApplicationTheme.h"
#include "App/ThemeIcons.h"

namespace {
// 0x00a8453a(381B)— cited:Onigmo 编译栈错误文案(toUtf8→编译→regerror
//   换串→fromUtf8;引擎区停逆向)。
QString safeEditRegexErrorCited(const QString &pattern)
{
	Q_UNUSED(pattern);
	return QString();
}
} // namespace


namespace {
inline char *base(SafeEditFace *w) { return reinterpret_cast<char *>(w); }
inline QToolButton **btn70(SafeEditFace *w) { return reinterpret_cast<QToolButton **>(base(w) + 0x70); }
inline int *kind78(SafeEditFace *w) { return reinterpret_cast<int *>(base(w) + 0x78); }
inline quint8 *gate7c(SafeEditFace *w) { return reinterpret_cast<quint8 *>(base(w) + 0x7c); }
inline int *len80(SafeEditFace *w) { return reinterpret_cast<int *>(base(w) + 0x80); }
inline quint16 *w84(SafeEditFace *w) { return reinterpret_cast<quint16 *>(base(w) + 0x84); }
inline QString *dots88(SafeEditFace *w) { return reinterpret_cast<QString *>(base(w) + 0x88); }
constexpr int kEchoNormal = 0, kEchoPassword = 2, kEchoThree = 3; // 语料字面(kind→echo)
} // namespace

// 出处:0x005646ae(148B)真身。
void safeEditInit(SafeEditFace *edit, int kind)
{
	// searchEdit_init(基面,由 SafeEditFace ctor 链承载)@005646bx
	*gate7c(edit) = 0;                                   // +0x7c byte=0 @005646cx
	*kind78(edit) = kind;                                // +0x78 = param_3 @005646cx
	*len80(edit) = 0;                                    // +0x80 int=0 @005646dx
	*w84(edit) = 0;                                      // +0x84 u16=0 @005646ex
	*dots88(edit) = QString();                           // +0x88 = shared_null @005646fx
	// echoMode:kind==1→0;kind==2→3;else→2(asm cmp/sete 实读)@00564706-14
	const int echo = (kind == 1) ? kEchoNormal : ((kind == 2) ? kEchoThree : kEchoPassword);
	edit->setEchoMode(static_cast<QLineEdit::EchoMode>(echo));
	safeEditBuildToggle(edit); // s_king__invisible_5642ea @00564722
	safeEditWireToggle(edit);  // FUN_005641d2 @0056472a
	safeEditUpdateDotsWidth(edit); // FUN_00564616 @00564732
}

// 出处:0x005642ea(431B)真身。
void safeEditBuildToggle(SafeEditFace *edit)
{
	if (*kind78(edit) != 0 && *kind78(edit) != 3) // @005642ea-eax
		return;
	auto *btn = new QToolButton(edit); // 0x30 @0056432b
	*btn70(edit) = btn;
	btn->setCheckable(true);                                        // @0056433x
	btn->setAutoRaise(true);                                        // @0056434x(实参折叠→true,cited)
	btn->setCursor(QCursor(Qt::ArrowCursor));                        // QCursor(0)@00564358
	btn->setIcon(ThemeIcons::loadSvg(QStringLiteral("king::invisible"), QString())); // @005643ab
	btn->setToolTip(tr("Show Text"));                               // tr(0xc8a2e0)@0056442f
	// boxlayout_insertRtlAware(this, btn, 1)@0056444a(cited,SearchEdit 布局面)
}

// 出处:0x005641d2(280B)真身。
void safeEditWireToggle(SafeEditFace *edit)
{
	if (*btn70(edit) != nullptr) {
		QObject::connect(*btn70(edit), &QAbstractButton::clicked, edit, [edit]() {
			safeEditToggleChecked(edit, *btn70(edit)->isChecked()); // 闭包 0x00563f9f @005641dx
		});
	}
	if (*kind78(edit) == 3) { // @005641fx
		QObject::connect(edit, &QLineEdit::textChanged, edit, [edit](const QString &t) {
			safeEditDotsResize(edit, t.size()); // 闭包 0x00563e90 @0056421x
		});
	}
}

// 出处:0x00563f9f(524B)真身。
void safeEditToggleChecked(SafeEditFace *edit, bool checked)
{
	const bool on = checked; // isChecked @00563f9x
	(*btn70(edit))->setIcon(ThemeIcons::loadSvg(
	    on ? QStringLiteral("king::visible") : QStringLiteral("king::invisible"),
	    QString())); // @00564016-4c
	(*btn70(edit))->setToolTip(on ? tr("Hide Text")   // 0xc8a2d6
	                              : tr("Show Text")); // 0xc8a2e0 @005640aa-c6
	// echoMode = -(checked==0)&2:未勾→2(密码);勾→0 @005640e9-f1(asm 实读)
	edit->setEchoMode(static_cast<QLineEdit::EchoMode>(on ? 0 : 2));
	edit->setFocus(Qt::OtherFocusReason); // setFocus(7)@005640ff-104
}

// 出处:0x00563e90(271B)真身。
void safeEditDotsResize(SafeEditFace *edit, int newLen)
{
	const int old = *len80(edit);
	if (newLen == old) // @00563eax
		return;
	const int dir = (newLen < old) ? -1 : 1; // @00563ebx
	*len80(edit) = newLen;
	if (newLen > 0) {
		const int cur = dots88(edit)->size(); // *(+0x88+4)@00563ecx
		int diff = newLen - old;
		if (diff < 0)
			diff = -diff;
		int pos = 0;
		do {
			pos = 0;
			for (int i = diff - 1; i != -1; --i) { // @00563edx-f1
				int r = rand() & 0x80000003;       // @00563edx
				if (r < 0)
					r = ((r - 1) | 0xfffffffc) + 1; // 负修正 @00563exx
				if (r < 1)
					r = 1; // 最少 1 @00563exx
				pos += r * dir;
			}
			pos += cur; // @00563exx(iVar1 起点累计)
		} while (pos == 0 || pos < *len80(edit)); // @00563exx-xx
		dots88(edit)->resize(pos, QChar(*w84(edit))); // resize(pos,u16 填充)@00563exx
		edit->update(); // QWidget::update @00563eyy
	}
}

// 出处:0x00564616(88B)真身。
void safeEditUpdateDotsWidth(SafeEditFace *edit)
{
	QStyleOptionFrame opt;                       // @00564625
	edit->initStyleOption(&opt);                 // QLineEdit::initStyleOption @00564630
	const int w = edit->style()->pixelMetric(
	    static_cast<QStyle::PixelMetric>(0x23), &opt, edit); // SE_LineEditContents(0x23)@00564649-51
	*w84(edit) = static_cast<quint16>(w);        // mov %ax,0x84 @00564658
}

// 出处:0x00564676(56B)真身。
void safeEditChangeEvent(SafeEditFace *edit, int eventType)
{
	if (eventType != 100) { // cmpw $0x64 @0056467e
		// QLineEdit::changeEvent — 基类转发(调方承载)
		return;
	}
	safeEditUpdateDotsWidth(edit); // @00564697
	// 尾 QLineEdit::changeEvent(基类转发,调方承载)
}

// 出处:0x005644ce(34B)真身。
void safeEditFocusGate(SafeEditFace *edit, bool focusIn)
{
	if (*gate7c(edit) == 0) { // cmpb $0x0,0x7c @005644ce
		// QLineEdit::focusOutEvent(基类转发,调方承载)@005644eb
		return;
	}
	// QLineEdit::focusInEvent(基类转发,cited)@005644d8
	edit->setFocus(Qt::MouseFocusReason); // setFocus(3)@005644dd-46
}

// 出处:0x00564750(461B)真身。
void safeEditValidateRegex(SafeEditFace *edit)
{
	QString err; // local_48
	if (dynamic_cast<QAbstractButton *>(*btn70(edit)) != nullptr &&
	    (*btn70(edit))->isChecked()) { // isChecked 门 @0056476x
		// FUN_00a8453a(text)→ QString 错误文案(Onigmo 编译栈;正则引擎区
		//   00b4xxxx 停逆向 — cited,ext-boundary 批 102)@0056477x-8ax
		err = safeEditRegexErrorCited(edit->text());
	}
	const bool ok = err.isEmpty(); // sete 0x88(byte)@005647f9(sete 语义)
	edit->setToolTip(err); // @00564809
	edit->setProperty("state", ok ? QVariant() : QVariant(QStringLiteral("Error"))); // @0056481b-41
	King::refreshWidgetStyle(edit, true); // @00564860(repaint=1)
	// 尾:cursorRect 宽(+0x28 d_ptr 右-左 @00564865-6c)→ mapToGlobal →
	//   QToolTip::showText @00564883-96;
	QToolTip::showText(edit->cursorRect().topLeft(), err, edit);
	// FUN_008f12ba(52B)= SearchEdit 信号 #0(regexValidated,smeta 01195cc0)
	//   @0056489b-5(发射面 cited,信号在 SearchEditFace moc 面)
}


// 出处:0x00564936(336B)真身。
void safeEditWireQuality(SafeEditFace *edit)
{
	// 两路 connectImpl(闭包 impl 0x00565840 = 默认实参转发 → 0x00564750)
	//   ① +0x70 toggled → validate @0056493x
	//   ② this textChanged → validate @0056499x
	if (*btn70(edit) != nullptr) {
		QObject::connect(*btn70(edit), &QAbstractButton::toggled, edit, [edit](bool) {
			safeEditValidateRegex(edit);
		});
	}
	QObject::connect(edit, &QLineEdit::textChanged, edit, [edit](const QString &) {
		safeEditValidateRegex(edit);
	});
}
