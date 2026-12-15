使用 `riwo::toolkit::resolve_config()` 可以把命令行选项、环境变量、INI 文件和默认值合并为一份带类型的配置快照。每个配置项都会记录实际取值的来源。

## 头文件和 CMake <a name="header-and-cmake"></a>

本页声明位于 `<riwo/toolkit/config.h>`，命名空间为 `riwo::toolkit`。使用已安装的 Riwo 时，通过 CMake 链接 `toolkit` 组件。

```cmake
find_package(Riwo REQUIRED COMPONENTS toolkit)
target_link_libraries(my_app PRIVATE Riwo::toolkit)
```

## 声明 <a name="declarations"></a>

### `config_field` <a name="config-field"></a>

```cpp
struct config_field
{
	std::string key {}; // INI group/key and snapshot key
	config_type type = config_type::text;

	optional<std::string> default_value {};
	std::string environment {};
	std::string option {}; // args_parser identification

	bool required = false;

	// Bounds must match the numeric field type (int64_t or double).
	using number = std::variant<int64_t, double>;

	optional<number> minimum {};
	optional<number> maximum {};
};
```

每个配置项对应一个字段。`key` 必须唯一，格式为 `group/key`，只包含一个斜杠，组名和键名均需非空。`option` 填写在 `args_parser` 中注册的选项标识，`environment` 填写要查询的环境变量名。`required == false` 且所有来源都未提供值时，快照会略过该字段。

### `config_type` <a name="config-type"></a>

<!-- signature:riwo.toolkit.config-type -->

枚举值决定 `config_value_t` 中的实际类型。`text` 对应 `std::string`，`boolean` 对应 `bool`，`integer` 对应 `int64_t`，`real` 对应 `double`。布尔字段接受 `true`、`1`、`false`、`0`。数值字段要求整个输入都可解析，实数还必须是有限值。

### `config_inputs` <a name="config-inputs"></a>

```cpp
struct config_inputs
{
	const ini *file = nullptr;
	const args_parser::arguments_t *options = nullptr;

	std::function <
		sys_expected<optional<std::string>>(std::string_view)
	> environment {};
};
```

要使用 INI 或命令行来源，将 `file` 指向已加载的 INI 对象，将 `options` 指向解析得到的选项集合。这些对象需在调用期间保持有效。可选的 `environment` 回调接收环境变量名。变量未设置时，回调返回空的 optional；查询失败时，返回携带错误的 expected。

### `resolve_config()` <a name="resolve-config"></a>

<!-- signature:riwo.toolkit.resolve-config -->

函数在调用期间处理传入的字段。成功时，返回的映射拥有各字段的值和来源信息。失败时，通过 `.error()` 取得所有字段在解析过程中产生的诊断。

### `config_value_t` <a name="config-value"></a>

<!-- signature:riwo.toolkit.config-value -->

解析出的值持有这四种类型中的一种。字段声明的类型决定当前存储的类型。

### `config_entry` <a name="config-entry"></a>

```cpp
struct config_entry
{
	config_value_t value {};
	config_source source {};
	std::string source_key {};
};
```

在快照中按字段的 `key` 查找配置项。已知类型时，用 `std::get<T>` 读取 `value`；遍历混合类型时，可用 `std::visit`。`source_key` 记录实际采用的选项标识、环境变量名或 `group/key`。

### `config_source` <a name="config-source"></a>

<!-- signature:riwo.toolkit.config-source -->

配置项的 `source` 表示最终值的来源。如果在解析某个来源时发生错误，诊断也会带上该来源。

`command_line` 表示值来自命令行选项，`environment` 表示来自环境变量查询回调，`ini_file` 表示来自已加载的 INI 配置项，`default_value` 表示使用字段定义中的默认值。解析时也按此顺序查找。

### `config_snapshot_t` <a name="config-snapshot"></a>

<!-- signature:riwo.toolkit.config-snapshot -->

映射的键是已解析字段的配置键。读取可能缺失的可选字段时可用 `find()` 查询。

### `config_error` <a name="config-error"></a>

```cpp
struct config_error
{
	std::string key {};
	config_error_code code {};

	optional<config_source> source {};
	std::string source_key {};
	error_code error {};
};
```

`key` 标识字段。若诊断包含 `source` 和 `source_key`，可以根据它们定位需要检查的输入。环境变量查询失败时，`error` 保存底层错误码。诊断中不包含原始输入值。

### `config_error_code` <a name="config-error-code"></a>

<!-- signature:riwo.toolkit.config-error-code -->

`invalid_field` 表示键名格式不正确、重复或范围设置无效。`missing` 表示必填字段缺失，`invalid_type` 表示输入无法转换，`out_of_range` 表示数值超出允许范围，`source_error` 表示查询环境变量失败。

## 解析并读取配置项 <a name="behavior"></a>

使用默认的 `config_inputs` 时，只有字段的默认值可用。下例解析整型端口并读取其值。对于示例中的字段定义，函数返回 `8080`。

```cpp
int64_t default_port()
{
	using namespace riwo::toolkit;
	const config_field fields[] = {
		{.key = "server/port", .type = config_type::integer,
		 .default_value = "8080", .minimum = int64_t{1}, .maximum = int64_t{65535}}
	};
	auto result = resolve_config(fields);
	return std::get<int64_t>(result.value().at("server/port").value);
}
```

同时提供多个来源时，按命令行选项、环境变量、INI 设置、默认值的顺序选择第一个存在的值。高优先级来源中存在无效值时会产生诊断；该来源未提供值时才会继续查询下一项。

## 处理校验错误 <a name="errors"></a>

解析失败时，先读取错误列表。例如，设有 `minimum = 1` 的端口收到 `0`，会得到 `out_of_range`。如果另一个必填字段也缺失，函数会按字段顺序返回两项诊断。整数上下限应使用 `int64_t`，实数上下限应使用有限的 `double`。范围包含两个端点，且下限应小于或等于上限。

## 参见 <a name="related"></a>

[配置示例](config-example.md)演示如何按字段打印包括来源在内的错误信息。[解析命令行参数](parse-arguments.md)演示如何取得 `inputs.options`，[INI 示例](ini-example.md)演示如何为 `inputs.file` 加载文件。
