`logger` provides named loggers, configurable console and rotating file output, formatted messages, and structured JSON Lines records.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/toolkit/logger.h>` or `<riwo/toolkit.h>`, then link the Toolkit component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

## Get a logger and configure its output <a name="declarations"></a>

### `logger` <a name="ref-logger"></a>

<!-- signature:riwo.toolkit.logger -->

`instance(name)` returns the process-wide logger with that name and creates it by default. `instance()` returns the `"default"` logger. Pass `create = false` to look up a name without creating it. `names()` lists registered logger names. Logger objects are process singletons and cannot be copied or moved.

### Levels, timestamps, and output formats <a name="ref-logger-level"></a>

<!-- signature:riwo.toolkit.logger.level -->

Selects the severity of a record or the threshold of a sink. `off` disables a sink and is not a valid level for writing a record.

#### Timestamp modes <a name="ref-logger-time-mode"></a>

<!-- signature:riwo.toolkit.logger.time-mode -->

Selects UTC or local timestamps, with optional numeric time-zone offset.

#### Output formats <a name="ref-logger-output-format"></a>

<!-- signature:riwo.toolkit.logger.output-format -->

`level_t` orders the thresholds from `off` through `trace`. `time_mode_t` selects UTC or local timestamps, with the `_tz` variants including the timezone offset. `output_format_t::text` writes readable text. `json_lines` writes one structured JSON record per line.

### `config_t` <a name="ref-logger-config"></a>

<!-- signature:riwo.toolkit.logger.config -->

Sets console and file thresholds, rotation limits, the file path, timestamp rendering and record format. An empty path leaves file output disabled.

#### `set_config()` <a name="ref-logger-set-config"></a>

<!-- signature:riwo.toolkit.logger.set-config -->

Set `path` to enable daily files in that directory. Console and daily file thresholds are configured independently. Rotation limits apply to warning, error, and critical files. Defaults use local time, `info` thresholds, text output, and configured size and count limits. `set_config()` returns `sys_expected<>`; if file setup fails, the previous configuration remains active.

## Write formatted and structured messages <a name="behavior"></a>

The `trace()`, `debug()`, `info()`, `warning()`, `error()`, and `critical()` methods accept either a format string with arguments or a message value. The general `write<Level>()` overload selects a level at compile time. `write(level, ...)` accepts a runtime level. Each call supplies a `source_loc` containing the source file, function, and line.

The `riwo_toolkit_log_*` macros write to the default logger. The `riwo_toolkit_clog_*` forms take a logger name. They capture the call site's source location. Call `flush()` before an orderly shutdown when pending file output must be drained. `config()` retrieves a copy of the active configuration and `name()` returns the logger's name.

Use `write_fields()` with `fields_t` when records need typed context fields. Supported field values are strings, booleans, signed and unsigned 64-bit integers, and doubles. Select `json_lines` to serialize message, source location, and context as structured fields.

<!-- snippet:toolkit.logger.configure -->
[`examples/toolkit/logger.cpp`](../../../../examples/toolkit/logger.cpp)
<!-- /snippet -->

The [structured logging example](structured-logger-example.md) adds request context and writes JSON Lines output.

## Shared worker pool <a name="thread-pool"></a>

### `thread_pool()` <a name="ref-thread-pool"></a>

<!-- signature:riwo.toolkit.thread-pool -->

`thread_pool()` returns the Toolkit-wide `asio::thread_pool`. The pool is initialized once and shared by callers. It is separate from the logger's internal file sink workers. Use it for application work that belongs on this shared worker pool, and coordinate shutdown with all code that submits jobs.

## Threading, ownership, and errors <a name="errors"></a>

Logger lookup and configuration are synchronized internally. Calls can be made from multiple threads. Message arguments and field values are consumed during the call. The logger retains its configuration and output sinks. File setup failures are returned by `set_config()` and do not activate the rejected configuration. `flush()` waits for pending logging work to be written.

## Complete public declarations <a name="full-declarations"></a>

The blocks below list the complete public signatures, including overloads. The sections above explain how the APIs behave and how to use them.

### Logger and worker pool <a name="reference-logging"></a>

#### `riwo::toolkit::logger::names` <a name="ref-logger-names"></a>

<!-- signature:riwo.toolkit.logger.names -->

Returns a copy of the registered logger names. The registry's ordered map supplies them in name order.

#### `riwo::toolkit::logger::instance` <a name="ref-logger-instance-named"></a>

<!-- signature:riwo.toolkit.logger.instance.named -->

Looks up a logger by name and creates it if absent and `create` is true. With `create=false`, an absent name raises `riwo::runtime_error`. The returned reference is process-lived.

#### `riwo::toolkit::logger::instance` <a name="ref-logger-instance-default"></a>

<!-- signature:riwo.toolkit.logger.instance.default -->

Returns the process-wide logger named `default`, creating it on first use.

#### `riwo::toolkit::logger::level_t::off` <a name="ref-logger-level-t-off"></a>

<!-- signature:riwo.toolkit.logger.level-t.off -->

Disables the configured sink. Do not pass it as a record level.

#### `riwo::toolkit::logger::level_t::critical` <a name="ref-logger-level-t-critical"></a>

<!-- signature:riwo.toolkit.logger.level-t.critical -->

Most severe record level, suitable for failures requiring immediate attention.

#### `riwo::toolkit::logger::level_t::error` <a name="ref-logger-level-t-error"></a>

<!-- signature:riwo.toolkit.logger.level-t.error -->

Records failed operations at the error level, below critical.

#### `riwo::toolkit::logger::level_t::warning` <a name="ref-logger-level-t-warning"></a>

<!-- signature:riwo.toolkit.logger.level-t.warning -->

Records abnormal conditions that merit attention at the warning level.

#### `riwo::toolkit::logger::level_t::info` <a name="ref-logger-level-t-info"></a>

<!-- signature:riwo.toolkit.logger.level-t.info -->

Records routine operational events. This is the default console and daily-file threshold.

#### `riwo::toolkit::logger::level_t::debug` <a name="ref-logger-level-t-debug"></a>

<!-- signature:riwo.toolkit.logger.level-t.debug -->

Records debugging detail below the info level.

#### `riwo::toolkit::logger::level_t::trace` <a name="ref-logger-level-t-trace"></a>

<!-- signature:riwo.toolkit.logger.level-t.trace -->

Most verbose record level, intended for detailed execution traces.

#### `riwo::toolkit::logger::time_mode_t::utc` <a name="ref-logger-time-mode-t-utc"></a>

<!-- signature:riwo.toolkit.logger.time-mode-t.utc -->

Renders timestamps in UTC without a numeric offset.

#### `riwo::toolkit::logger::time_mode_t::local` <a name="ref-logger-time-mode-t-local"></a>

<!-- signature:riwo.toolkit.logger.time-mode-t.local -->

Renders timestamps in local time without a numeric offset. This is the default.

#### `riwo::toolkit::logger::time_mode_t::utc_tz` <a name="ref-logger-time-mode-t-utc-tz"></a>

<!-- signature:riwo.toolkit.logger.time-mode-t.utc-tz -->

Renders UTC timestamps with an explicit UTC offset.

#### `riwo::toolkit::logger::time_mode_t::local_tz` <a name="ref-logger-time-mode-t-local-tz"></a>

<!-- signature:riwo.toolkit.logger.time-mode-t.local-tz -->

Renders local timestamps with the local UTC offset.

#### `riwo::toolkit::logger::output_format_t::text` <a name="ref-logger-output-format-t-text"></a>

<!-- signature:riwo.toolkit.logger.output-format-t.text -->

Writes human-readable records. Structured context is appended to the message text.

#### `riwo::toolkit::logger::output_format_t::json_lines` <a name="ref-logger-output-format-t-json-lines"></a>

<!-- signature:riwo.toolkit.logger.output-format-t.json-lines -->

Writes one JSON object per line and serializes contextual fields as typed JSON values.

#### `riwo::toolkit::logger::config` <a name="ref-logger-config-getter"></a>

<!-- signature:riwo.toolkit.logger.config-getter -->

Returns a copy of the active configuration. Editing the copy takes effect only after a successful `set_config()`.

#### `riwo::toolkit::logger::flush` <a name="ref-logger-flush"></a>

<!-- signature:riwo.toolkit.logger.flush -->

Waits synchronously for pending logging work to be written and returns this logger for chaining.

#### `riwo::toolkit::logger::name` <a name="ref-logger-name"></a>

<!-- signature:riwo.toolkit.logger.name -->

Returns a view of the registry name held by this logger.

#### `riwo::toolkit::logger::source_loc` <a name="ref-logger-source-location"></a>

<!-- signature:riwo.toolkit.logger.source-location -->

Carries the source file, function and line attached to a record. The file and function pointers borrow their storage.

#### `riwo::toolkit::logger::source_loc::source_loc` <a name="ref-logger-source-loc-constructor"></a>

<!-- signature:riwo.toolkit.logger.source-loc.constructor -->

Stores the supplied file/function pointers and line number. Keep the pointed-to text valid through the logging call.

#### `riwo::toolkit::logger::fmt_str_t` <a name="ref-logger-fmt-str-t"></a>

<!-- signature:riwo.toolkit.logger.fmt-str-t -->

Standard compile-time format-string type matched to the argument types of a formatted call.

#### `riwo::toolkit::logger::field_value_t` <a name="ref-logger-field-value-t"></a>

<!-- signature:riwo.toolkit.logger.field-value-t -->

Structured field value holding text, a Boolean, a signed or unsigned integer, or a double.

#### `riwo::toolkit::logger::fields_t` <a name="ref-logger-fields-t"></a>

<!-- signature:riwo.toolkit.logger.fields-t -->

Ordered map from owned field names to typed field values.

#### `riwo::toolkit::logger::write_fields` <a name="ref-logger-write-fields"></a>

<!-- signature:riwo.toolkit.logger.write-fields -->

Writes the supplied message and named context at a runtime level. JSON Lines preserves the field types, while text output appends a readable representation of the fields.

#### `riwo::toolkit::logger::write` <a name="ref-logger-write-compile-time-formatted"></a>

<!-- signature:riwo.toolkit.logger.write.compile-time.formatted -->

Selects the level as a template argument and uses a compile-time checked format string. Formatting is skipped when that level is disabled.

#### `riwo::toolkit::logger::write` <a name="ref-logger-write-compile-time-message"></a>

<!-- signature:riwo.toolkit.logger.write.compile-time.message -->

Selects the level as a template argument and takes one message. Strings are written as text, and other formattable values use the default formatter.

#### `riwo::toolkit::logger::write` <a name="ref-logger-write-runtime-formatted"></a>

<!-- signature:riwo.toolkit.logger.write.runtime.formatted -->

Takes the level at runtime and a checked format string with arguments. A filtered-out message is not formatted.

#### `riwo::toolkit::logger::write` <a name="ref-logger-write-runtime-message"></a>

<!-- signature:riwo.toolkit.logger.write.runtime.message -->

Takes the level at runtime and writes a string directly or formats a single non-string message with the default formatter.

#### `riwo::toolkit::logger::trace` <a name="ref-logger-trace-formatted"></a>

<!-- signature:riwo.toolkit.logger.trace.formatted -->

Formats a message about fine-grained execution events at `trace` level using a checked format string and its arguments.

#### `riwo::toolkit::logger::trace` <a name="ref-logger-trace-message"></a>

<!-- signature:riwo.toolkit.logger.trace.message -->

Writes a single message about fine-grained execution events at `trace` level. A string is used directly; another formattable value uses the default formatter.

#### `riwo::toolkit::logger::debug` <a name="ref-logger-debug-formatted"></a>

<!-- signature:riwo.toolkit.logger.debug.formatted -->

Formats a message about debugging details at `debug` level using a checked format string and its arguments.

#### `riwo::toolkit::logger::debug` <a name="ref-logger-debug-message"></a>

<!-- signature:riwo.toolkit.logger.debug.message -->

Writes a single message about debugging details at `debug` level. A string is used directly; another formattable value uses the default formatter.

#### `riwo::toolkit::logger::info` <a name="ref-logger-info-formatted"></a>

<!-- signature:riwo.toolkit.logger.info.formatted -->

Formats a message about routine operational events at `info` level using a checked format string and its arguments.

#### `riwo::toolkit::logger::info` <a name="ref-logger-info-message"></a>

<!-- signature:riwo.toolkit.logger.info.message -->

Writes a single message about routine operational events at `info` level. A string is used directly; another formattable value uses the default formatter.

#### `riwo::toolkit::logger::warning` <a name="ref-logger-warning-formatted"></a>

<!-- signature:riwo.toolkit.logger.warning.formatted -->

Formats a message about nonfatal abnormal conditions at `warning` level using a checked format string and its arguments.

#### `riwo::toolkit::logger::warning` <a name="ref-logger-warning-message"></a>

<!-- signature:riwo.toolkit.logger.warning.message -->

Writes a single message about nonfatal abnormal conditions at `warning` level. A string is used directly; another formattable value uses the default formatter.

#### `riwo::toolkit::logger::error` <a name="ref-logger-error-formatted"></a>

<!-- signature:riwo.toolkit.logger.error.formatted -->

Formats a message about failed operations at `error` level using a checked format string and its arguments.

#### `riwo::toolkit::logger::error` <a name="ref-logger-error-message"></a>

<!-- signature:riwo.toolkit.logger.error.message -->

Writes a single message about failed operations at `error` level. A string is used directly; another formattable value uses the default formatter.

#### `riwo::toolkit::logger::critical` <a name="ref-logger-critical-formatted"></a>

<!-- signature:riwo.toolkit.logger.critical.formatted -->

Formats a message about high-severity failures requiring immediate attention at `critical` level using a checked format string and its arguments.

#### `riwo::toolkit::logger::critical` <a name="ref-logger-critical-message"></a>

<!-- signature:riwo.toolkit.logger.critical.message -->

Writes a single message about high-severity failures requiring immediate attention at `critical` level. A string is used directly; another formattable value uses the default formatter.

## Related pages <a name="related"></a>

- [Toolkit logger example](logger-example.md) configures named text loggers.
- [Toolkit structured logger example](structured-logger-example.md) writes typed context fields.
- [Toolkit Module](../modules/toolkit-index.md) lists other Toolkit facilities.
