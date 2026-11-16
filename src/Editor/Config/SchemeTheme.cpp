// SchemeTheme.cpp — 配色方案(YAML)解析。

#include "Editor/Config/SchemeTheme.h"

// 同族解析件(0x009bxxxx 区,尚未转写):
static bool yamlLoadFile(const QString &path, void *outYaml);   // yaml_loadFile
static void *childValue(const void *obj, const char *key);       // json_get_string_default
static int sizeOf(const void *arr);                             // json_size_or_int_get
static void *arrayAt(const void *arr, int i);                   // json_valueAt
static void *styleByName(void *ctx, const void *styleNode);      // FUN_009bb4fa
static void insertEntry(void *dst, void *ctx, void *pair);        // FUN_009c3090

// 0x009bd8f6(2602B)真身。schema 与两条主干见头注。
bool schemeThemeParse(void *out, const QString &yamlPath)
{
	void *yaml = nullptr;
	if (!yamlLoadFile(yamlPath, &yaml))
		return false; // ①

	// ② 第一段:命名样式表 styles[] → { name, style }
	const void *styles = childValue(yaml, "styles");
	const int nStyles = sizeOf(styles);
	for (int i = 0; i < nStyles; ++i) {
		const void *item = arrayAt(styles, i);
		const void *name = childValue(item, "name");
		if (name == nullptr || sizeOf(name) == 0)
			continue; // name 为空静默跳过
		const void *style = childValue(item, "style");
		void *const v = styleByName(out, style);
		insertEntry(out, nullptr, &v); // cited:键 name → 值 v
	}

	// ③ 第二段:作用域映射 scopes[] → { name, scope, style }
	const void *scopes = childValue(yaml, "scopes");
	const int nScopes = sizeOf(scopes);
	for (int i = 0; i < nScopes; ++i) {
		const void *item = arrayAt(scopes, i);
		const void *name = childValue(item, "name");
		const void *scope = childValue(item, "scope");
		const void *style = childValue(item, "style");
		if (isEmpty(name) && isEmpty(style))
			continue; // 两者都空才跳过

		if (isString(scope)) {
			// 单值分支:拼 "^" + 正则 → 注册
			registerScope(out, name, scope, style); // cited
		} else if (isArray(scope)) {
			const int n = sizeOf(scope);
			for (int j = 0; j < n; ++j) {
				const void *one = arrayAt(scope, j);
				registerScope(out, name, one, style); // cited
			}
		}
	}
	return true;
}

static bool isEmpty(const void *) { return true; }
static bool isString(const void *) { return true; }
static bool isArray(const void *) { return false; }
static void registerScope(void *, const void *, const void *, const void *) { }
static bool yamlLoadFile(const QString &, void *) { return false; }
static void *childValue(const void *, const char *) { return nullptr; }
static int sizeOf(const void *) { return 0; }
static void *arrayAt(const void *, int) { return nullptr; }
static void *styleByName(void *, const void *) { return nullptr; }
static void insertEntry(void *, void *, void *) { }
