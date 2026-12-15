`logger` 提供具名日志器、可配置的控制台和轮转文件输出、格式化消息，以及结构化 JSON Lines 记录。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/toolkit/logger.h>` 或 `<riwo/toolkit.h>`，并链接 Toolkit 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

## 获取日志器并配置输出 <a name="declarations"></a>

### `logger` <a name="ref-logger"></a>

<!-- signature:riwo.toolkit.logger -->

`instance(name)` 返回进程内对应名称的日志器，默认会在不存在时创建。无参数的 `instance()` 返回 `"default"` 日志器。传入 `create = false` 可只查找、不创建。`names()` 列出已注册的日志器名称。日志器是进程级单例，不能复制或移动。

### 级别、时间戳和输出格式 <a name="ref-logger-level"></a>

<!-- signature:riwo.toolkit.logger.level -->

选择记录的严重级别或输出端的阈值。`off` 用于禁用输出端，不能用作写入记录的级别。

#### 时间模式 <a name="ref-logger-time-mode"></a>

<!-- signature:riwo.toolkit.logger.time-mode -->

选择 UTC 或本地时间戳，以及是否附带数字时区偏移。

#### 输出格式 <a name="ref-logger-output-format"></a>

<!-- signature:riwo.toolkit.logger.output-format -->

`level_t` 从 `off` 到 `trace` 依次表示日志阈值。`time_mode_t` 选择 UTC 或本地时间，带 `_tz` 的值会包含时区偏移。`output_format_t::text` 输出便于阅读的文本，`json_lines` 则每行输出一条结构化 JSON 记录。

### `config_t` <a name="ref-logger-config"></a>

<!-- signature:riwo.toolkit.logger.config -->

配置控制台与文件阈值、轮转上限、文件路径、时间戳和记录格式。路径为空时不启用文件输出。

#### `set_config()` <a name="ref-logger-set-config"></a>

<!-- signature:riwo.toolkit.logger.set-config -->

设置 `path` 可在指定目录启用按日生成的日志文件。控制台和每日文件的阈值可分别配置。轮转大小和文件数量限制针对 warning、error 和 critical 文件。默认使用本地时间、`info` 阈值、文本格式，以及预设的大小和数量限制。`set_config()` 返回 `sys_expected<>`。如果文件配置失败，先前配置仍然有效。

## 写入格式化消息和结构化记录 <a name="behavior"></a>

`trace()`、`debug()`、`info()`、`warning()`、`error()` 和 `critical()` 方法接受带参数的格式字符串或消息值。通用的 `write<Level>()` 在编译期指定级别，`write(level, ...)` 则在运行时指定级别。每次调用都提供包含源文件、函数和行号的 `source_loc`。

`riwo_toolkit_log_*` 宏将消息写入默认日志器。`riwo_toolkit_clog_*` 宏接收日志器名称。这些宏会捕获调用位置。正常关闭前需要写完待处理文件输出时，请调用 `flush()`。`config()` 返回当前配置的副本，`name()` 返回日志器名称。

需要携带类型化上下文字段时，使用 `fields_t` 调用 `write_fields()`。字段支持字符串、布尔值、有符号和无符号 64 位整数，以及 double。选择 `json_lines` 后，消息、源位置和上下文会作为结构化字段序列化。

<!-- snippet:toolkit.logger.configure -->
[`examples/toolkit/logger.cpp`](../../../../examples/toolkit/logger.cpp)
<!-- /snippet -->

[结构化日志示例](structured-logger-example.md) 添加请求上下文并输出 JSON Lines。

## 共享工作线程池 <a name="thread-pool"></a>

### `thread_pool()` <a name="ref-thread-pool"></a>

<!-- signature:riwo.toolkit.thread-pool -->

`thread_pool()` 返回 Toolkit 全局共享的 `asio::thread_pool`。此线程池只初始化一次，供多个调用方共用。它与日志器内部的文件写入线程池相互独立。可以在此共享池上执行应用任务，并在关闭时协调所有提交任务的代码。

## 线程安全、所有权与错误 <a name="errors"></a>

日志器查询和配置在内部同步，可从多个线程调用。消息参数和字段值在调用期间读取。日志器会持有当前配置和输出 sink。`set_config()` 会返回文件配置错误，并保留先前有效配置。`flush()` 等待待处理的日志输出写入完成。

## 完整公共声明 <a name="full-declarations"></a>

以下代码块列出完整的公共声明，包括所有重载。上文说明了这些 API 的行为和使用方式。

### 日志器与工作线程池 <a name="reference-logging"></a>

#### `riwo::toolkit::logger::names` <a name="ref-logger-names"></a>

<!-- signature:riwo.toolkit.logger.names -->

返回已注册日志器名称的副本。名称按有序注册表中的名称顺序排列。

#### `riwo::toolkit::logger::instance` <a name="ref-logger-instance-named"></a>

<!-- signature:riwo.toolkit.logger.instance.named -->

按名称查找日志器。不存在且 `create` 为 true 时会创建；`create=false` 时会抛出 `riwo::runtime_error`。返回的引用在进程生命周期内有效。

#### `riwo::toolkit::logger::instance` <a name="ref-logger-instance-default"></a>

<!-- signature:riwo.toolkit.logger.instance.default -->

返回名为 `default` 的进程级日志器，首次使用时创建。

#### `riwo::toolkit::logger::level_t::off` <a name="ref-logger-level-t-off"></a>

<!-- signature:riwo.toolkit.logger.level-t.off -->

禁用已配置的输出端，不可将此值作为记录级别。

#### `riwo::toolkit::logger::level_t::critical` <a name="ref-logger-level-t-critical"></a>

<!-- signature:riwo.toolkit.logger.level-t.critical -->

最严重的记录级别，适用于需要立即处理的故障。

#### `riwo::toolkit::logger::level_t::error` <a name="ref-logger-level-t-error"></a>

<!-- signature:riwo.toolkit.logger.level-t.error -->

以低于 critical 的 error 级别记录操作失败。

#### `riwo::toolkit::logger::level_t::warning` <a name="ref-logger-level-t-warning"></a>

<!-- signature:riwo.toolkit.logger.level-t.warning -->

以 warning 级别记录值得关注的异常情况。

#### `riwo::toolkit::logger::level_t::info` <a name="ref-logger-level-t-info"></a>

<!-- signature:riwo.toolkit.logger.level-t.info -->

记录常规运行事件，也是控制台和每日文件的默认阈值。

#### `riwo::toolkit::logger::level_t::debug` <a name="ref-logger-level-t-debug"></a>

<!-- signature:riwo.toolkit.logger.level-t.debug -->

记录详细程度高于 info 的调试信息。

#### `riwo::toolkit::logger::level_t::trace` <a name="ref-logger-level-t-trace"></a>

<!-- signature:riwo.toolkit.logger.level-t.trace -->

最详细的记录级别，用于记录执行轨迹。

#### `riwo::toolkit::logger::time_mode_t::utc` <a name="ref-logger-time-mode-t-utc"></a>

<!-- signature:riwo.toolkit.logger.time-mode-t.utc -->

以 UTC 呈现时间戳，不附带数字时区偏移。

#### `riwo::toolkit::logger::time_mode_t::local` <a name="ref-logger-time-mode-t-local"></a>

<!-- signature:riwo.toolkit.logger.time-mode-t.local -->

以本地时间呈现时间戳，不附带数字时区偏移。这是默认模式。

#### `riwo::toolkit::logger::time_mode_t::utc_tz` <a name="ref-logger-time-mode-t-utc-tz"></a>

<!-- signature:riwo.toolkit.logger.time-mode-t.utc-tz -->

呈现 UTC 时间戳并附带明确的 UTC 偏移。

#### `riwo::toolkit::logger::time_mode_t::local_tz` <a name="ref-logger-time-mode-t-local-tz"></a>

<!-- signature:riwo.toolkit.logger.time-mode-t.local-tz -->

呈现本地时间戳并附带相对 UTC 的本地偏移。

#### `riwo::toolkit::logger::output_format_t::text` <a name="ref-logger-output-format-t-text"></a>

<!-- signature:riwo.toolkit.logger.output-format-t.text -->

写出可直接阅读的记录。结构化上下文会附在消息文本后。

#### `riwo::toolkit::logger::output_format_t::json_lines` <a name="ref-logger-output-format-t-json-lines"></a>

<!-- signature:riwo.toolkit.logger.output-format-t.json-lines -->

每行写出一个 JSON 对象，并将上下文字段序列化为带类型的 JSON 值。

#### `riwo::toolkit::logger::config` <a name="ref-logger-config-getter"></a>

<!-- signature:riwo.toolkit.logger.config-getter -->

返回当前配置的副本。修改后，只有成功调用 `set_config()` 才会生效。

#### `riwo::toolkit::logger::flush` <a name="ref-logger-flush"></a>

<!-- signature:riwo.toolkit.logger.flush -->

同步等待尚未完成的日志写入，返回当前日志器以支持链式调用。

#### `riwo::toolkit::logger::name` <a name="ref-logger-name"></a>

<!-- signature:riwo.toolkit.logger.name -->

返回当前日志器所持注册名称的视图。

#### `riwo::toolkit::logger::source_loc` <a name="ref-logger-source-location"></a>

<!-- signature:riwo.toolkit.logger.source-location -->

携带与记录关联的源文件、函数和行号。文件名与函数名指针借用所指存储。

#### `riwo::toolkit::logger::source_loc::source_loc` <a name="ref-logger-source-loc-constructor"></a>

<!-- signature:riwo.toolkit.logger.source-loc.constructor -->

保存所给文件名和函数名指针及行号。日志调用完成前须保持指针所指文本有效。

#### `riwo::toolkit::logger::fmt_str_t` <a name="ref-logger-fmt-str-t"></a>

<!-- signature:riwo.toolkit.logger.fmt-str-t -->

标准的编译期格式字符串类型，须与格式化调用的实参类型匹配。

#### `riwo::toolkit::logger::field_value_t` <a name="ref-logger-field-value-t"></a>

<!-- signature:riwo.toolkit.logger.field-value-t -->

结构化字段值，可存文本、布尔值、有符号或无符号整数，或双精度浮点数。

#### `riwo::toolkit::logger::fields_t` <a name="ref-logger-fields-t"></a>

<!-- signature:riwo.toolkit.logger.fields-t -->

从自有字段名到带类型字段值的有序映射。

#### `riwo::toolkit::logger::write_fields` <a name="ref-logger-write-fields"></a>

<!-- signature:riwo.toolkit.logger.write-fields -->

按运行时指定的级别写入消息和命名上下文。JSON Lines 保留字段类型，文本输出则附加易读的字段表示。

#### `riwo::toolkit::logger::write` <a name="ref-logger-write-compile-time-formatted"></a>

<!-- signature:riwo.toolkit.logger.write.compile-time.formatted -->

以模板实参指定级别，使用经编译期检查的格式字符串。该级别未启用时跳过格式化。

#### `riwo::toolkit::logger::write` <a name="ref-logger-write-compile-time-message"></a>

<!-- signature:riwo.toolkit.logger.write.compile-time.message -->

以模板实参指定级别，并接收单个消息。字符串直接作为文本写入，其他可格式化值使用默认格式。

#### `riwo::toolkit::logger::write` <a name="ref-logger-write-runtime-formatted"></a>

<!-- signature:riwo.toolkit.logger.write.runtime.formatted -->

在运行时接收日志级别，并接收已检查的格式字符串和实参。被阈值过滤的记录不执行格式化。

#### `riwo::toolkit::logger::write` <a name="ref-logger-write-runtime-message"></a>

<!-- signature:riwo.toolkit.logger.write.runtime.message -->

在运行时接收日志级别，直接写出字符串，或对单个非字符串消息使用默认格式。

#### `riwo::toolkit::logger::trace` <a name="ref-logger-trace-formatted"></a>

<!-- signature:riwo.toolkit.logger.trace.formatted -->

用经检查的格式字符串和实参格式化细粒度执行事件，再按 `trace` 级别写入。

#### `riwo::toolkit::logger::trace` <a name="ref-logger-trace-message"></a>

<!-- signature:riwo.toolkit.logger.trace.message -->

按 `trace` 级别写入关于细粒度执行事件的单条消息。字符串直接写出，其他可格式化值使用默认格式。

#### `riwo::toolkit::logger::debug` <a name="ref-logger-debug-formatted"></a>

<!-- signature:riwo.toolkit.logger.debug.formatted -->

用经检查的格式字符串和实参格式化调试细节，再按 `debug` 级别写入。

#### `riwo::toolkit::logger::debug` <a name="ref-logger-debug-message"></a>

<!-- signature:riwo.toolkit.logger.debug.message -->

按 `debug` 级别写入关于调试细节的单条消息。字符串直接写出，其他可格式化值使用默认格式。

#### `riwo::toolkit::logger::info` <a name="ref-logger-info-formatted"></a>

<!-- signature:riwo.toolkit.logger.info.formatted -->

用经检查的格式字符串和实参格式化常规运行事件，再按 `info` 级别写入。

#### `riwo::toolkit::logger::info` <a name="ref-logger-info-message"></a>

<!-- signature:riwo.toolkit.logger.info.message -->

按 `info` 级别写入关于常规运行事件的单条消息。字符串直接写出，其他可格式化值使用默认格式。

#### `riwo::toolkit::logger::warning` <a name="ref-logger-warning-formatted"></a>

<!-- signature:riwo.toolkit.logger.warning.formatted -->

用经检查的格式字符串和实参格式化非致命异常情况，再按 `warning` 级别写入。

#### `riwo::toolkit::logger::warning` <a name="ref-logger-warning-message"></a>

<!-- signature:riwo.toolkit.logger.warning.message -->

按 `warning` 级别写入关于非致命异常情况的单条消息。字符串直接写出，其他可格式化值使用默认格式。

#### `riwo::toolkit::logger::error` <a name="ref-logger-error-formatted"></a>

<!-- signature:riwo.toolkit.logger.error.formatted -->

用经检查的格式字符串和实参格式化失败的操作，再按 `error` 级别写入。

#### `riwo::toolkit::logger::error` <a name="ref-logger-error-message"></a>

<!-- signature:riwo.toolkit.logger.error.message -->

按 `error` 级别写入关于失败的操作的单条消息。字符串直接写出，其他可格式化值使用默认格式。

#### `riwo::toolkit::logger::critical` <a name="ref-logger-critical-formatted"></a>

<!-- signature:riwo.toolkit.logger.critical.formatted -->

用经检查的格式字符串和实参格式化需要立即处理的严重故障，再按 `critical` 级别写入。

#### `riwo::toolkit::logger::critical` <a name="ref-logger-critical-message"></a>

<!-- signature:riwo.toolkit.logger.critical.message -->

按 `critical` 级别写入关于需要立即处理的严重故障的单条消息。字符串直接写出，其他可格式化值使用默认格式。

## 相关页面 <a name="related"></a>

- [Toolkit 日志示例](logger-example.md) 配置具名文本日志器。
- [Toolkit 结构化日志示例](structured-logger-example.md) 写入类型化上下文字段。
- [Toolkit 模块](../modules/toolkit-index.md) 列出其他 Toolkit 功能。
