## 声明 <a name="declarations"></a>

本页单独索引公开聚合字段，并介绍公开的注册与日志宏。调用使用所属值的操作前，先设置输入字段。

### 参数解析结果 <a name="argument-results"></a>

#### `riwo::toolkit::args_parser::parse_result::status` <a name="toolkit-field-parse-result-status"></a>

<!-- signature:riwo.toolkit.field.parse-result-status -->

报告 `success`、`help`、`version` 或 `error`。状态决定应用应继续执行、显示 `message` 还是报告无效输入。

#### `riwo::toolkit::args_parser::parse_result::options` <a name="toolkit-field-parse-result-options"></a>

<!-- signature:riwo.toolkit.field.parse-result-options -->

将每个选项注册时使用的标识映射到解析值。标志选项的值为字符串 `"true"`。

#### `riwo::toolkit::args_parser::parse_result::positional` <a name="toolkit-field-parse-result-positional"></a>

<!-- signature:riwo.toolkit.field.parse-result-positional -->

按输入顺序保存未被选项或命令名消耗的位置参数。

#### `riwo::toolkit::args_parser::parse_result::command` <a name="toolkit-field-parse-result-command"></a>

<!-- signature:riwo.toolkit.field.parse-result-command -->

保存选中的子命令名称。解析未选择命令时为空字符串。

#### `riwo::toolkit::args_parser::parse_result::message` <a name="toolkit-field-parse-result-message"></a>

<!-- signature:riwo.toolkit.field.parse-result-message -->

在 `help` 或 `version` 状态下保存显示文本，在 `error` 状态下保存诊断信息。

### 配置模式与结果 <a name="configuration-fields"></a>

#### `riwo::toolkit::config_field::key` <a name="toolkit-field-config-field-key"></a>

<!-- signature:riwo.toolkit.field-config-field-key -->

命名配置值。该键同时用于标识 INI 组/键路径和已解析快照中的条目。

#### `riwo::toolkit::config_field::type` <a name="toolkit-field-config-field-type"></a>

<!-- signature:riwo.toolkit.field-config-field-type -->

选择要解析的值类型，决定输入转换为文本、布尔值、整数还是实数。

#### `riwo::toolkit::config_field::default_value` <a name="toolkit-field-config-field-default-value"></a>

<!-- signature:riwo.toolkit.field.config-field-default-value -->

提供文本形式的默认值。当没有优先级更高的输入时使用，并按 `type` 解析。

#### `riwo::toolkit::config_field::environment` <a name="toolkit-field-config-field-environment"></a>

<!-- signature:riwo.toolkit.field.config-field-environment -->

指定作为输入源的环境变量名称。为空时禁用此字段的环境变量查询。

#### `riwo::toolkit::config_field::option` <a name="toolkit-field-config-field-option"></a>

<!-- signature:riwo.toolkit.field.config-field-option -->

指定从 `config_inputs::options` 读取的键。应使用 `args_parser` 注册选项时设置的标识。

#### `riwo::toolkit::config_field::required` <a name="toolkit-field-config-field-required"></a>

<!-- signature:riwo.toolkit.field.config-field-required -->

要求在检查完配置源和默认值后仍能取得值。缺少必填值时会生成 `config_error`。

#### `riwo::toolkit::config_field::minimum` <a name="toolkit-field-config-field-minimum"></a>

<!-- signature:riwo.toolkit.field.config-field-minimum -->

设置整数或实数的包含式下界。边界值中的 variant 类型必须与所选数值类型一致。

#### `riwo::toolkit::config_field::maximum` <a name="toolkit-field-config-field-maximum"></a>

<!-- signature:riwo.toolkit.field.config-field-maximum -->

设置整数或实数的包含式上界。边界值中的 variant 类型必须与所选数值类型一致。

#### `riwo::toolkit::config_field::number` <a name="toolkit-alias-config-field-number"></a>

<!-- signature:riwo.toolkit.alias.config-field-number -->

`minimum` 和 `maximum` 使用的数值类型，可保存 `int64_t` 或 `double` 边界。

#### `riwo::toolkit::config_inputs::file` <a name="toolkit-field-config-inputs-file"></a>

<!-- signature:riwo.toolkit.field.config-inputs-file -->

指向用于解析配置的 INI 源。空指针表示未提供 INI 文件。

#### `riwo::toolkit::config_inputs::options` <a name="toolkit-field-config-inputs-options"></a>

<!-- signature:riwo.toolkit.field.config-inputs-options -->

指向已解析的命令行选项。空指针表示未提供命令行值。

#### `riwo::toolkit::config_inputs::environment` <a name="toolkit-field-config-inputs-environment"></a>

<!-- signature:riwo.toolkit.field.config-inputs-environment -->

提供环境变量查询回调。回调返回 expected optional 字符串，因此查询失败与变量未设置可以分别报告。

#### `riwo::toolkit::config_entry::value` <a name="toolkit-field-config-entry-value"></a>

<!-- signature:riwo.toolkit.field.config-entry-value -->

将已解析值保存为字符串、布尔值、64 位整数或 double。

#### `riwo::toolkit::config_entry::source` <a name="toolkit-field-config-entry-source"></a>

<!-- signature:riwo.toolkit.field.config-entry-source -->

标识提供已解析值的配置源。如果没有外部输入覆盖默认值，则记录默认源。

#### `riwo::toolkit::config_entry::source_key` <a name="toolkit-field-config-entry-source-key"></a>

<!-- signature:riwo.toolkit.field.config-entry-source-key -->

记录所选配置源中使用的键，例如 INI 路径、环境变量名称或命令行选项标识。

#### `riwo::toolkit::config_error::key` <a name="toolkit-field-config-error-key"></a>

<!-- signature:riwo.toolkit.field.config-error-key -->

标识验证或查询失败的配置字段。

#### `riwo::toolkit::config_error::code` <a name="toolkit-field-config-error-code"></a>

<!-- signature:riwo.toolkit.field.config-error-code -->

对错误分类，例如缺少值、类型无效、超出范围或配置源错误。

#### `riwo::toolkit::config_error::source` <a name="toolkit-field-config-error-source"></a>

<!-- signature:riwo.toolkit.field.config-error-source -->

在能够确定时，标识出错的输入源。无法关联到特定输入源时为空。

#### `riwo::toolkit::config_error::source_key` <a name="toolkit-field-config-error-source-key"></a>

<!-- signature:riwo.toolkit.field.config-error-source-key -->

在可用时，记录出错源中的键。可据此指出需要修正的环境变量、选项或 INI 条目。

#### `riwo::toolkit::config_error::error` <a name="toolkit-field-config-error-error"></a>

<!-- signature:riwo.toolkit.field-config-error-error -->

保存配置源查询失败时的底层系统错误。此字段适用于 `code` 为 `source_error` 的情况。

### INI 组键 <a name="ini-group-key"></a>

#### `riwo::toolkit::basic_ini::group_key::group` <a name="toolkit-field-group-key-group"></a>

<!-- signature:riwo.toolkit.field-group-key-group -->

保存 INI 节名称。`group` 与 `key` 一起确定 `basic_ini` 访问的条目。

#### `riwo::toolkit::basic_ini::group_key::key` <a name="toolkit-field-group-key-key"></a>

<!-- signature:riwo.toolkit.field-group-key-key -->

保存 `group` 所指定 INI 节中的键名称。

### Logger 配置 <a name="logger-configuration"></a>

#### `riwo::toolkit::logger::config_t::path` <a name="toolkit-field-logger-config-path"></a>

<!-- signature:riwo.toolkit.field-logger-config-path -->

选择文件 sink 的输出目录。路径为空时禁用文件输出。相对路径以可执行文件目录为基准。

#### `riwo::toolkit::logger::config_t::time_mode` <a name="toolkit-field-logger-config-time-mode"></a>

<!-- signature:riwo.toolkit.field-logger-config-time-mode -->

选择时间戳格式，包括 UTC、本地时间以及对应的时区版本。

#### `riwo::toolkit::logger::config_t::line_break` <a name="toolkit-field-logger-config-line-break"></a>

<!-- signature:riwo.toolkit.field-logger-config-line-break -->

为 true 时，在格式化后的日志输出中启用换行。

#### `riwo::toolkit::logger::config_t::level` <a name="toolkit-field-logger-config-level"></a>

<!-- signature:riwo.toolkit.field-logger-config-level -->

通过 `level.console` 和 `level.daily` 分别设置控制台与 daily 文件 sink 的最低级别。级别设为 `off` 时禁用相应 sink。

#### `riwo::toolkit::logger::config_t::max_file_size` <a name="toolkit-field-logger-config-max-file-size"></a>

<!-- signature:riwo.toolkit.field-logger-config-max-file-size -->

通过 `warning`、`error` 和 `critical` 设置对应文件 sink 的轮转大小上限，单位为字节。

#### `riwo::toolkit::logger::config_t::max_file_count` <a name="toolkit-field-logger-config-max-file-count"></a>

<!-- signature:riwo.toolkit.field-logger-config-max-file-count -->

通过 `warning`、`error` 和 `critical` 设置对应 sink 保留的轮转文件数量。

#### `riwo::toolkit::logger::config_t::output_format` <a name="toolkit-field-logger-config-output-format"></a>

<!-- signature:riwo.toolkit.field-logger-config-output-format -->

通过 `output_format_t::text` 或 `output_format_t::json_lines` 选择文本输出或按行分隔的 JSON 记录。

### 源代码位置 <a name="source-location"></a>

#### `riwo::toolkit::logger::source_loc::file` <a name="toolkit-field-source-loc-file"></a>

<!-- signature:riwo.toolkit.field-source-loc-file -->

指向日志记录对应的源文件名。日志宏会从调用位置填入该值。

#### `riwo::toolkit::logger::source_loc::func` <a name="toolkit-field-source-loc-func"></a>

<!-- signature:riwo.toolkit.field-source-loc-func -->

指向日志记录对应的函数名。日志宏会从调用位置填入该值。

#### `riwo::toolkit::logger::source_loc::line` <a name="toolkit-field-source-loc-line"></a>

<!-- signature:riwo.toolkit.field-source-loc-line -->

保存日志记录对应的源代码行号。日志宏会在调用位置捕获该值。

### 模块注册与结果 <a name="module-results"></a>

#### `riwo::toolkit::modules::dependency::children` <a name="toolkit-field-modules-dependency-children"></a>

<!-- signature:riwo.toolkit.field-modules-dependency-children -->

列出依赖当前模块的模块。注册表根据这些关系安排初始化顺序和逆序清理。

#### `riwo::toolkit::modules::dependency::parents` <a name="toolkit-field-modules-dependency-parents"></a>

<!-- signature:riwo.toolkit.field-modules-dependency-parents -->

列出当前模块启动前必须成功初始化的模块。

#### `riwo::toolkit::modules::unexpected::failures` <a name="toolkit-field-modules-unexpected-failures"></a>

<!-- signature:riwo.toolkit.field-modules-unexpected-failures -->

列出初始化失败的模块。

#### `riwo::toolkit::modules::unexpected::unregistered` <a name="toolkit-field-modules-unexpected-unregistered"></a>

<!-- signature:riwo.toolkit.field-modules-unexpected-unregistered -->

列出没有注册模块初始化函数的依赖名称。

#### `riwo::toolkit::modules::unexpected::children` <a name="toolkit-field-modules-unexpected-children"></a>

<!-- signature:riwo.toolkit.field-modules-unexpected-children -->

列出初始化失败影响到的子模块。

#### `riwo::toolkit::modules::unexpected::rollback_failures` <a name="toolkit-field-modules-unexpected-rollback-failures"></a>

<!-- signature:riwo.toolkit.field-modules-unexpected-rollback-failures -->

列出注册表回滚部分已完成的初始化时，清理失败的模块。

#### `riwo::toolkit::modules::unexpected::startup_exceptions` <a name="toolkit-field-modules-unexpected-startup-exceptions"></a>

<!-- signature:riwo.toolkit.field-modules-unexpected-startup-exceptions -->

将模块名称映射到初始化函数抛出的异常。检查异常指针可恢复原始异常。

#### `riwo::toolkit::modules::stop_result::failures` <a name="toolkit-field-modules-stop-result-failures"></a>

<!-- signature:riwo.toolkit.field-modules-stop-result-failures -->

列出关闭过程中清理回调执行失败的模块。

#### `riwo::toolkit::modules::stop_result::busy` <a name="toolkit-field-modules-stop-result-busy"></a>

<!-- signature:riwo.toolkit.field-modules-stop-result-busy -->

模块初始化或关闭操作正在进行、导致本次关闭无法继续时为 true。

## 宏接口 <a name="macros"></a>

以下宏均有公开头文件中的声明。日志宏会记录调用位置。模块注册宏应放在源文件作用域。

### 默认 logger <a name="default-logger-macros"></a>

#### `riwo_toolkit_log` <a name="toolkit-macro-riwo-toolkit-log"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log -->

通过默认 logger 写入消息，并将 Level 作为编译期日志级别。Level 后面的消息和格式化参数会继续传给 logger。

#### `riwo_toolkit_log_trace` <a name="toolkit-macro-riwo-toolkit-log-trace"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-trace -->

通过默认 logger 以跟踪级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

#### `riwo_toolkit_log_debug` <a name="toolkit-macro-riwo-toolkit-log-debug"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-debug -->

通过默认 logger 以调试级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

#### `riwo_toolkit_log_info` <a name="toolkit-macro-riwo-toolkit-log-info"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-info -->

通过默认 logger 以信息级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

#### `riwo_toolkit_log_warning` <a name="toolkit-macro-riwo-toolkit-log-warning"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-warning -->

通过默认 logger 以警告级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

#### `riwo_toolkit_log_error` <a name="toolkit-macro-riwo-toolkit-log-error"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-error -->

通过默认 logger 以错误级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

#### `riwo_toolkit_log_critical` <a name="toolkit-macro-riwo-toolkit-log-critical"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-critical -->

通过默认 logger 以严重级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

### 命名 logger <a name="named-logger-macros"></a>

#### `riwo_toolkit_clog` <a name="toolkit-macro-riwo-toolkit-clog"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog -->

通过 name 指定的 logger 写入消息，并将 Level 作为编译期日志级别。name 后面的消息和格式化参数会继续传给 logger。

#### `riwo_toolkit_clog_trace` <a name="toolkit-macro-riwo-toolkit-clog-trace"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-trace -->

通过 name 指定的 logger 以跟踪级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

#### `riwo_toolkit_clog_debug` <a name="toolkit-macro-riwo-toolkit-clog-debug"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-debug -->

通过 name 指定的 logger 以调试级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

#### `riwo_toolkit_clog_info` <a name="toolkit-macro-riwo-toolkit-clog-info"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-info -->

通过 name 指定的 logger 以信息级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

#### `riwo_toolkit_clog_warning` <a name="toolkit-macro-riwo-toolkit-clog-warning"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-warning -->

通过 name 指定的 logger 以警告级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

#### `riwo_toolkit_clog_error` <a name="toolkit-macro-riwo-toolkit-clog-error"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-error -->

通过 name 指定的 logger 以错误级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

#### `riwo_toolkit_clog_critical` <a name="toolkit-macro-riwo-toolkit-clog-critical"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-critical -->

通过 name 指定的 logger 以严重级别写入消息。宏会记录调用位置，并继续传递消息和格式化参数。

### 模块注册 <a name="module-registration-macros"></a>

#### `RIWO_TOOLKIT_MODULE_INIT` <a name="toolkit-macro-riwo-toolkit-module-init"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-module-init -->

在源文件作用域注册模块初始化函数。传入模块名称和初始化函数，也可在初始化函数前传入依赖描述。初始化函数可不带参数或接收 string_vector，返回 void 或 bool。启动失败会由 modules::do_init() 报告。

#### `RIWO_TOOLKIT_MODULE_DEINIT` <a name="toolkit-macro-riwo-toolkit-module-deinit"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-module-deinit -->

在源文件作用域为模块名称注册 void 清理回调。回调在模块启动后由 modules::do_stop() 执行，并按依赖关系逆序运行。

## 行为与用法 <a name="behavior"></a>

配置解析只有在所有字段通过验证后才创建快照。结果聚合对象拥有其字符串和值，`config_inputs` 保存非拥有指针和可调用对象。Logger 配置会按值传给 `set_config()`。模块初始化和清理结果会报告失败，不会直接终止进程。

## 错误与限制 <a name="errors"></a>

无效配置会产生 `config_error` 条目，不会发布部分快照。Logger 文件配置失败时，`set_config()` 返回错误并保留先前配置。模块启动失败通过 `unexpected` 报告失败、缺失或回滚的模块。

## 相关文档 <a name="related"></a>

- [参数解析器](arguments-api.md) 介绍解析状态和结果处理。
- [解析带类型的配置](configuration-api.md) 介绍配置源优先级和验证。
- [INI 数据](ini-api.md) 介绍 INI 组和键访问。
- [riwo::toolkit::logger](logging-api.md) 介绍 sink、级别和结构化日志。
- [riwo::toolkit::modules](modules-api.md) 介绍初始化依赖与回滚。
