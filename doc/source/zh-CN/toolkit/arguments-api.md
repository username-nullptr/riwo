`args_parser` 将命令行参数解析为命名选项、命令、位置参数和显式结果状态。需要由应用程序自行决定如何处理帮助、版本和错误时，请使用 `parse()`。

## 头文件与 CMake {#header-and-cmake}

包含 `<riwo/toolkit/args_parser.h>` 或 `<riwo/toolkit.h>`，并链接 Toolkit 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

除非另有说明，本页中的声明都位于 `riwo::toolkit` 命名空间。

## 行为 {#behavior}

解析前先注册选项和命令。`parse()` 会在 `parse_result` 中报告帮助、版本和无效输入，不会直接退出进程，因此应用可以自行控制输出和退出状态。参数字符串和返回值都拥有自己的数据。

## 解析器类型 {#declarations}

### `args_parser` {#ref-args-parser}

{{signature:riwo.toolkit.args-parser}}

解析器拥有已注册的选项和子命令，不能复制或移动。先构造解析器并注册选项，再针对每组参数调用 `parse()`。

### `parse_status` {#ref-args-parser-status}

{{signature:riwo.toolkit.args-parser.status}}

先检查解析状态，再决定是使用参数还是显示结果消息。

#### `parse_result` {#ref-args-parser-result}

{{signature:riwo.toolkit.args-parser.result}}

先检查 `status`。解析成功后，可从 `options` 读取选项映射，从 `positional` 读取位置参数，从 `command` 读取所选命令名。帮助、版本或错误信息保存在 `message` 中。

返回的选项和字符串各自持有数据。`arguments_t` 将每个已注册选项的标识符映射到 `riwo::value`。

## 注册选项和命令 {#registration}

### `add_group()` {#ref-args-parser-add-group}

{{signature:riwo.toolkit.args-parser.add-group}}

注册一个需要读取值的选项。使用逗号分隔别名，例如 `"-o,--output"`。所有别名对应同一个逻辑选项，因此一次解析中只能出现一次。可选的 `identification` 是保存在 `parse_result::options` 中的键；留空时使用输入中的别名。

`--output=file.txt` 和 `--output file.txt` 都会提供选项值。如果多个别名应映射到相同的键，请设置稳定的 identification。

### `add_flag()` {#ref-args-parser-add-flag}

{{signature:riwo.toolkit.args-parser.add-flag}}

注册不读取值的选项，例如 `"-v,--verbose"`。在 `parse()` 结果中，标志对应的值为字符串 `"true"`。可以合并短标志；当两个别名均已注册时，`-vq` 等价于 `-v -q`。

### `add_command()` {#ref-args-parser-add-command}

{{signature:riwo.toolkit.args-parser.add-command}}

注册命令并取得其子解析器的引用，然后通过该引用添加命令专属选项。结果中的 `command` 是选中的命令名，`options` 则包含选中解析器处理的选项。命令名不能为空、不能以 `-` 开头，也不能包含空格或 `=`。无效或重复名称会抛出 `riwo::invalid_argument`。

### 帮助和版本 {#help-version}

调用 `set_help_title()` 设置帮助标题。`set_version()` 启用 `--version`，`set_v()` 设置显示的简短版本号并启用 `-v`。`enable_h()` 启用 `-h` 作为 `--help` 的别名，`disable_h()` 则移除该别名。`set_help_extension()` 会在帮助文本末尾附加应用自定义文本。这些链式设置方法都返回解析器引用。

## 解析参数向量 {#parse}

### `parse(argc, argv)` {#ref-args-parser-parse-argv}

{{signature:riwo.toolkit.args-parser.parse-argv}}

解析进程参数数组并返回结构化结果，不会终止进程。数量小于或等于零时使用空参数列表。

### `parse(args)` {#ref-args-parser-parse-args}

{{signature:riwo.toolkit.args-parser.parse-args}}

两个重载都将元素零视为程序名，并返回 `parse_result`。如果参数已保存在 Riwo 的字符串容器中，可以传入 `string_vector`。解析器接受 `--name=value`、`--name value`、已注册的短选项和合并短标志。单独的 `--` 会停止选项解析，其余参数会被视为位置参数。

成功时，`options` 包含已注册值，`positional` 包含剩余参数，未选中命令时 `command` 为空。帮助和版本请求会返回对应状态，不会退出进程。未知选项、缺少值和重复选项都会返回 `error`；使用 `options` 前应检查状态，并读取 `message`。

```cpp
using namespace riwo::toolkit;

args_parser parser("Image converter");
parser.add_group("-o,--output", "Output file", "output")
	.add_flag("-v,--verbose", "Show progress", "verbose")
	.set_version("2.0")
	.enable_h();

auto &convert = parser.add_command("convert", "Convert an image");
convert.add_group("-f,--format", "Output format", "format");

const auto result = parser.parse(argc, argv);
if( result.status == args_parser::parse_status::help or
	result.status == args_parser::parse_status::version )
{
	std::cout << result.message;
	return 0;
}
if( result.status == args_parser::parse_status::error )
{
	std::cerr << result.message << '\n';
	return 2;
}
```

[参数解析示例]({{page:toolkit.example.args-parser}}) 展示完整命令和输出路径。

## 旧式解析函数 {#legacy-parsing}

`parsing()` 重载只返回选项映射。接收 `other` 的重载会将位置参数追加到该容器。这些函数沿用旧解析规则，并通过终止进程报告帮助、版本和解析错误。不接收 `other` 的重载还会在存在位置参数时终止进程。库和需要控制退出行为的应用应优先使用 `parse()`。

重载的 `operator&` 只检查 `arguments_t` 中是否存在某个 identification 键，不会读取或转换键对应的值。

## 线程安全、所有权与错误 {#errors}

`parse()` 在调用期间读取参数向量，并返回拥有自身字符串和值的结果。它不启动线程，也不会保留输入向量。注册无效命令会抛出 `riwo::invalid_argument`；错误输入会通过 `parse_status::error` 表示。旧式 `parsing()` 函数可能按上文说明调用 `std::exit()`。

## 完整公共声明 {#full-declarations}

以下代码块列出完整的公共声明，包括所有重载。上文说明了这些 API 的行为和使用方式。

### 参数解析器 {#reference-arguments}

#### `riwo::toolkit::args_parser::arguments_t` {#ref-args-parser-arguments}

{{signature:riwo.toolkit.args-parser.arguments}}

将每个已识别的选项标识符映射到解析所得的值。位置参数单独保存。

#### `riwo::toolkit::args_parser::parse_status::success` {#ref-args-parser-parse-status-success}

{{signature:riwo.toolkit.args-parser.parse-status.success}}

解析成功。可从结果中读取选项、位置参数及所选命令。

#### `riwo::toolkit::args_parser::parse_status::help` {#ref-args-parser-parse-status-help}

{{signature:riwo.toolkit.args-parser.parse-status.help}}

用户请求帮助。显示生成的帮助消息后即可跳过常规命令处理。

#### `riwo::toolkit::args_parser::parse_status::version` {#ref-args-parser-parse-status-version}

{{signature:riwo.toolkit.args-parser.parse-status.version}}

用户请求查看版本。结果消息包含配置的版本文本。

#### `riwo::toolkit::args_parser::parse_status::error` {#ref-args-parser-parse-status-error}

{{signature:riwo.toolkit.args-parser.parse-status.error}}

有参数未通过解析。继续前应先检查结果消息中的诊断信息。

#### `riwo::toolkit::args_parser::args_parser` {#ref-args-parser-constructor}

{{signature:riwo.toolkit.args-parser.constructor}}

创建解析器，可为帮助输出指定标题。短帮助选项默认关闭。

#### `riwo::toolkit::args_parser::~args_parser` {#ref-args-parser-destructor}

{{signature:riwo.toolkit.args-parser.destructor}}

释放已注册的选项和子解析器。父解析器销毁后，`add_command()` 返回的引用随之失效。

#### `riwo::toolkit::args_parser::set_help_title` {#ref-args-parser-set-help-title}

{{signature:riwo.toolkit.args-parser.set-help-title}}

替换选项列表上方的帮助标题，并返回解析器以便链式调用。

#### `riwo::toolkit::args_parser::set_version` {#ref-args-parser-set-version}

{{signature:riwo.toolkit.args-parser.set-version}}

设置 `--version` 返回的文本。若该文本为空，长选项会尝试使用 `set_v()` 设置的文本。

#### `riwo::toolkit::args_parser::set_v` {#ref-args-parser-set-v}

{{signature:riwo.toolkit.args-parser.set-v}}

设置 `-v` 的版本文本。传入非空文本即可启用这个短选项。

#### `riwo::toolkit::args_parser::enable_h` {#ref-args-parser-enable-h}

{{signature:riwo.toolkit.args-parser.enable-h}}

启用短选项 `-h`，用于请求帮助。

#### `riwo::toolkit::args_parser::disable_h` {#ref-args-parser-disable-h}

{{signature:riwo.toolkit.args-parser.disable-h}}

停用短选项 `-h`。`parse()` 仍可识别长选项 `--help`。

#### `riwo::toolkit::args_parser::set_help_extension` {#ref-args-parser-set-help-extension}

{{signature:riwo.toolkit.args-parser.set-help-extension}}

设置帮助文本末尾的补充内容，例如调用示例。

#### `riwo::toolkit::args_parser::parsing` {#ref-args-parser-parsing-argc-other}

{{signature:riwo.toolkit.args-parser.parsing.argc-other}}

按旧接口规则解析命令行，将位置参数追加到 `other`。请求帮助、查询版本或解析出错时，解析器可能直接退出进程。

#### `riwo::toolkit::args_parser::parsing` {#ref-args-parser-parsing-arguments-other}

{{signature:riwo.toolkit.args-parser.parsing.arguments-other}}

把位置参数追加到 `other` 并返回选项映射。旧接口会拒绝重复的位置参数。

#### `riwo::toolkit::args_parser::parsing` {#ref-args-parser-parsing-argc}

{{signature:riwo.toolkit.args-parser.parsing.argc}}

解析命令行，但不接收位置参数。若存在位置参数，此重载会输出错误并退出进程。

#### `riwo::toolkit::args_parser::parsing` {#ref-args-parser-parsing-arguments}

{{signature:riwo.toolkit.args-parser.parsing.arguments}}

从参数向量提取选项。该重载遇到位置参数会退出进程，若允许位置参数，请使用带 `other` 的重载。

#### `riwo::toolkit::operator&` {#ref-args-parser-arguments-contains-key}

{{signature:riwo.toolkit.args-parser.arguments-contains-key}}

检查 `args_hash` 中是否存在 `key`，不会插入条目。

#### `riwo::toolkit::operator&` {#ref-args-parser-key-contains-arguments}

{{signature:riwo.toolkit.args-parser.key-contains-arguments}}

将键写在左侧，通过 `key & args_hash` 检查该键是否存在。

## 相关 API {#related}

- {{page:toolkit.parse-arguments}} 演示选项注册和参数解析。
- {{page:toolkit.example.args-parser}} 构建并运行示例。
- {{page:api.toolkit.configuration}} 展示解析选项如何传入 `resolve_config()`。
- {{page:api.index.toolkit}} 列出 Toolkit 的公开顶层符号。
