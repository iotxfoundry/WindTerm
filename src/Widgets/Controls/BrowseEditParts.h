#pragma once

class PathEditFace;
class QString;

// BrowseEditParts — PathEdit 浏览族(自由函数;宿主 PathEditFace/SafeEditFace)。
//
// 出处(真身):
//   0x005628c0(93B)PathEdit ctor   — searchEdit_init → 字段清零 → 条件两腿;
//   0x0056283c(115B)completer 腿  — QCompleter + QFileSystemModel;
//   0x00562596(507B)浏览钮腿      — SideButton("...") + tooltip/样式;
//   0x005627b6(134B)接线腿        — textChanged→0x00561e30 闭包;
//   0x00561e30(424B)textChanged 闭包 — 去 "[^:/\\]+$" 后 setRootPath;
//   0x0056200c(840B)浏览文件      — tr("Browse File") + getOpen/SaveFileName;
//   0x0056237e(501B)浏览目录      — tr("Browse Directory") + getExistingDirectory。

// 0x005628c0(93B)真身:searchEdit_init(基面)→ +0x70 byte=0、+0x78 ptr=0;
//   flag 非 0 → 0x0056283c(completer)+ 0x00562596(浏览钮);尾 0x005627b6。
void pathEditInit(PathEditFace *edit, bool withCompleter);

// 0x0056283c(115B)真身:new QCompleter(this)+QFileSystemModel(completer 父)
//   → setRootPath("") → completer->setModel → QLineEdit::setCompleter。
void pathEditBuildCompleter(PathEditFace *edit);

// 0x00562596(507B)真身:new SideButton(edit);setText("...");setToolTip
//   (tr("Browse"@0xc8a26f));setStyleSheet("SideButton { padding-left: 2px;
//   padding-right: 2px; }");FUN_0058d7dc(分隔钮腿,cited);insertRtlAware;
//   connect clicked→browseButtonClicked(信号 0x008fa97a 转发闭包 0x00562930)。
void pathEditBuildBrowseButton(PathEditFace *edit);

// 0x005627b6(134B)真身:connect(this,textChanged→闭包{0x00561e30,this})。
void pathEditWireTextChanged(PathEditFace *edit);

// 0x0056200c(840B)真身:mode 0 → getOpenFileName、1 → getSaveFileName;
//   dir = text().trimmed();非空 → 目录键作 startWith(相对化腿 0x0075d984,
//   cited);选得非空 → [+0x70 byte 门 → 相对化 cited] → toNativeSeparators →
//   filterline_setText(0x0058d9c2:setText + +0x6c 长度同步)。
void pathEditBrowseFile(PathEditFace *edit, int mode, const QString &caption);

// 0x0056237e(501B)真身:getExistingDirectory(dir=3);非空 → toNativeSeparators
//   → filterline_setText。
void pathEditBrowseDirectory(PathEditFace *edit, const QString &caption);
