#pragma once

class QWidget;

// SshAuthPage — 按"认证方法名"生成一页认证设置(并追加为分页)。
//
// 出处:0x00592e5a(2082B,自由函数,语料名 `ssh_auth_form`)。
//
// 宿主字段(实读):
//   host[0] → 分页容器(`FUN_005abf12(host[0], 页, 标题, 图标, "")` 追加)
//   host[1] → 门控对象,`host[1]+0xa0` 为空则**直接返回**
//   host[2] / host[3] / host[4] / host[5] → 各方法各自的控件父/状态槽
//
// 逐句:
//   ① `页 = new QWidget(0,0)`;`form = new QFormLayout(nullptr)`;
//   ② **`页->setObjectName(方法名)`** —— 对象名就是方法名(可据此反查控件);
//   ③ `form->setRowWrapPolicy(2)` = **`WrapLongRows`**;
//   ④ 按方法名分支(字符串比较全字面):
//      **"None"** → 一行 QLabel,文案 =
//          `"<font color=\"darkorange\">%1</font>".arg(
//               tr("No supported authentication methods available."))`
//          `setAlignment(0x84)` = **AlignHCenter|AlignVCenter**;
//      **"Password"** → 一个 0x90 字节的密码输入件(初始化实参 3),
//          行标签 `tr("&Password:")`;
//      **"Keyboard Interactive"** → 清空 `host[4]` 的 `+0x48` 列表,
//          再 `QTimer::singleShot(0, host[4], …)` 异步补建;
//      **"Public Key"** → 两个件:0x80 的文件选择 + 0x90 的密码短语;
//          · 身份文件为空时先用 **`"~/.ssh/id_rsa"`** 经 app 路径展开,
//            存在 → 填进编辑框;**不存在** → 打提示;
//          · 非空则直接填 + `selectAll()`;
//          · 文件框 `+0x70 = 1`(标记"是文件");
//          · 密码短语占位串 = **`"Empty for no passphrase"`**;
//          · 行标签 `tr("&Identity file:")` 与 `tr("&Passphrase:")`;
//          · 文件框的信号接到 `host[0]` 的槽(0x0058f316)。
//   ⑤ `页->setLayout(form)`;
//   ⑥ **分页标题 = `tr(方法名)`** —— 方法名本身就是翻译键;
//      追加调用 `FUN_005abf12(host[0], 页, 标题, QIcon(), "")`。
//
// ⇒ 四条可复用结论:
//   1. **方法名一物三用**:对象名(`setObjectName`)、分页标题(`tr(方法名)`)、
//      分支判据。所以认证方法名的英文串既是标识也是本地化键。
//   2. **只有四个方法有专属 UI**:None / Password / Keyboard Interactive /
//      Public Key;其余方法名走到末尾**只建一个空页**(仍会 setLayout + 追加)。
//   3. `Public Key` 的默认身份文件是 **`~/.ssh/id_rsa`**,
//      且**必须存在才填入**,否则只打提示 —— 不写死路径。
//   4. 密码短语的占位提示是"留空即无口令":
//      **`"Empty for no passphrase"`** —— 空密码短语是**合法**的,
//      不是漏填。
//
// ⚠ 三处折叠实参**未回 asm**(标注在实现里):
//   · `QFormLayout::insertRow(行, 标签, 字段)` 的**行号**;
//   · 两个 0x90/0x80 控件的构造函数(0x005646ae / 0x005628c0);
//   · `FUN_0058dac2`(占位串设置)与 `FUN_005abf12`(追加分页)。
void sshBuildAuthPage(void **host, const char *methodName);
