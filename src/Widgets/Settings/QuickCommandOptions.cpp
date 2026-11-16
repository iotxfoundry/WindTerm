// 出处:0x008d1476(903B,quickcmd_parseOptions 真身)。

#include "Widgets/Settings/QuickCommandOptions.h"

#include <QList>
#include <QObject>
#include <QStringList>

namespace {
void *makeWrapper(void *cmd, void *ctx);                 // 0x0069766e — cited
QString optionNameOf(void *cmd);                          // 0x00696cb2 — cited
void connectSignal231(void *wrapper, void *ctx);          // 0x008fd456 → 0x008d5e70 — cited
void connectSignal239(void *wrapper, void *ctx);          // 0x008fd42c → 0x008d5ee0 — cited
constexpr int kSignalOpt1 = 0x231;
constexpr int kSignalOpt2 = 0x239;
} // namespace

// 出处:0x008d1476(903B)真身:三串白名单 + 两条信号接线。
void parseQuickCommandOptions(void *ctx, void **cmd)
{
	if (cmd != nullptr && cmd[0] != nullptr) {
		void *const wrapper = makeWrapper(cmd[0], ctx); // new 0x30
		connectSignal231(wrapper, ctx);                 // 信号 0x231
		connectSignal239(wrapper, ctx);                 // 信号 0x239
	}

	// ③ 白名单(局部现拼,三串)
	const QStringList whiteList { QStringLiteral("showHtml"), QStringLiteral("showOutput"),
		                          QStringLiteral("showTooltip") };

	if (cmd == nullptr || cmd[0] == nullptr)
		return;

	// ④ 命中才追加到 ctx+0x98
	const QString name = optionNameOf(cmd[0]);
	if (!whiteList.contains(name, Qt::CaseSensitive))
		return; // 其余选项名静默丢弃

	auto **const listSlot = reinterpret_cast<QList<QString> **>(static_cast<char *>(ctx) + 0x98);
	if (*listSlot == nullptr)
		*listSlot = new QList<QString>();
	(*listSlot)->append(name);
	(void)kSignalOpt1;
	(void)kSignalOpt2;
}

// ── cited 空实现 ────────────────────────────────────────────────────
namespace {
void *makeWrapper(void *, void *) { return nullptr; }                    // 0x0069766e — cited
QString optionNameOf(void *) { return QString(); }                       // 0x00696cb2 — cited
void connectSignal231(void *, void *) { }                                // 0x008fd456 — cited
void connectSignal239(void *, void *) { }                                // 0x008fd42c — cited
} // namespace
