## Declarations <a name="declarations"></a>

This page indexes public aggregate fields and documents the public registration and logging macros. Set input fields before calling the operation that consumes their containing value.

### Argument parsing results <a name="argument-results"></a>

#### `riwo::toolkit::args_parser::parse_result::status` <a name="toolkit-field-parse-result-status"></a>

<!-- signature:riwo.toolkit.field.parse-result-status -->

Reports `success`, `help`, `version`, or `error`. The status determines whether the application should continue, display `message`, or report invalid input.

#### `riwo::toolkit::args_parser::parse_result::options` <a name="toolkit-field-parse-result-options"></a>

<!-- signature:riwo.toolkit.field.parse-result-options -->

Maps each option's registered identification string to its parsed value. Flag options are represented by the string value `"true"`.

#### `riwo::toolkit::args_parser::parse_result::positional` <a name="toolkit-field-parse-result-positional"></a>

<!-- signature:riwo.toolkit.field.parse-result-positional -->

Contains arguments that were not consumed as options or command names, in input order.

#### `riwo::toolkit::args_parser::parse_result::command` <a name="toolkit-field-parse-result-command"></a>

<!-- signature:riwo.toolkit.field.parse-result-command -->

Contains the selected subcommand name, or an empty string when parsing did not select a command.

#### `riwo::toolkit::args_parser::parse_result::message` <a name="toolkit-field-parse-result-message"></a>

<!-- signature:riwo.toolkit.field.parse-result-message -->

Contains help or version text for those statuses, or a diagnostic when the status is `error`.

### Configuration schema and results <a name="configuration-fields"></a>

#### `riwo::toolkit::config_field::key` <a name="toolkit-field-config-field-key"></a>

<!-- signature:riwo.toolkit.field-config-field-key -->

Names the configuration value. The same key identifies its INI group/key path and its entry in the resolved snapshot.

#### `riwo::toolkit::config_field::type` <a name="toolkit-field-config-field-type"></a>

<!-- signature:riwo.toolkit.field-config-field-type -->

Selects the value type to parse. It determines whether inputs become text, boolean, integer, or real values.

#### `riwo::toolkit::config_field::default_value` <a name="toolkit-field-config-field-default-value"></a>

<!-- signature:riwo.toolkit.field.config-field-default-value -->

Provides a text-form default used when no higher-priority input supplies this key. The value is parsed using `type`.

#### `riwo::toolkit::config_field::environment` <a name="toolkit-field-config-field-environment"></a>

<!-- signature:riwo.toolkit.field.config-field-environment -->

Names the environment variable used as an input source. An empty name disables environment lookup for this field.

#### `riwo::toolkit::config_field::option` <a name="toolkit-field-config-field-option"></a>

<!-- signature:riwo.toolkit.field.config-field-option -->

Names the key to read from `config_inputs::options`. Use the option identification registered with `args_parser`.

#### `riwo::toolkit::config_field::required` <a name="toolkit-field-config-field-required"></a>

<!-- signature:riwo.toolkit.field.config-field-required -->

Requires a value after all configured sources and the default have been considered. Missing required values produce a `config_error`.

#### `riwo::toolkit::config_field::minimum` <a name="toolkit-field-config-field-minimum"></a>

<!-- signature:riwo.toolkit.field.config-field-minimum -->

Sets the inclusive lower bound for an integer or real value. The bound alternative must match the selected numeric type.

#### `riwo::toolkit::config_field::maximum` <a name="toolkit-field-config-field-maximum"></a>

<!-- signature:riwo.toolkit.field.config-field-maximum -->

Sets the inclusive upper bound for an integer or real value. The bound alternative must match the selected numeric type.

#### `riwo::toolkit::config_field::number` <a name="toolkit-alias-config-field-number"></a>

<!-- signature:riwo.toolkit.alias.config-field-number -->

The numeric type used by `minimum` and `maximum`. It stores either an `int64_t` or a `double` bound.

#### `riwo::toolkit::config_inputs::file` <a name="toolkit-field-config-inputs-file"></a>

<!-- signature:riwo.toolkit.field.config-inputs-file -->

Points to the INI source used to resolve configuration. A null pointer means no INI file is supplied.

#### `riwo::toolkit::config_inputs::options` <a name="toolkit-field-config-inputs-options"></a>

<!-- signature:riwo.toolkit.field.config-inputs-options -->

Points to parsed command-line option values. A null pointer means no command-line values are supplied.

#### `riwo::toolkit::config_inputs::environment` <a name="toolkit-field-config-inputs-environment"></a>

<!-- signature:riwo.toolkit.field.config-inputs-environment -->

Provides the environment lookup callback. It returns an expected optional string so lookup failures can be reported separately from an unset variable.

#### `riwo::toolkit::config_entry::value` <a name="toolkit-field-config-entry-value"></a>

<!-- signature:riwo.toolkit.field.config-entry-value -->

Stores the resolved value as a string, boolean, 64-bit integer, or double.

#### `riwo::toolkit::config_entry::source` <a name="toolkit-field-config-entry-source"></a>

<!-- signature:riwo.toolkit.field.config-entry-source -->

Identifies which configured source supplied the resolved value, including the default when no external input overrides it.

#### `riwo::toolkit::config_entry::source_key` <a name="toolkit-field-config-entry-source-key"></a>

<!-- signature:riwo.toolkit.field.config-entry-source-key -->

Records the key used in the selected source, such as an INI path, environment variable name, or command-line option identification.

#### `riwo::toolkit::config_error::key` <a name="toolkit-field-config-error-key"></a>

<!-- signature:riwo.toolkit.field.config-error-key -->

Identifies the configuration field whose value failed validation or lookup.

#### `riwo::toolkit::config_error::code` <a name="toolkit-field-config-error-code"></a>

<!-- signature:riwo.toolkit.field.config-error-code -->

Classifies the failure, such as a missing value, invalid type, out-of-range value, or source error.

#### `riwo::toolkit::config_error::source` <a name="toolkit-field-config-error-source"></a>

<!-- signature:riwo.toolkit.field.config-error-source -->

Identifies the input source involved in the failure when one can be determined. It is empty for errors unrelated to a specific input source.

#### `riwo::toolkit::config_error::source_key` <a name="toolkit-field-config-error-source-key"></a>

<!-- signature:riwo.toolkit.field.config-error-source-key -->

Names the key in the failed source, when available. Use it to report which environment variable, option, or INI entry needs correction.

#### `riwo::toolkit::config_error::error` <a name="toolkit-field-config-error-error"></a>

<!-- signature:riwo.toolkit.field-config-error-error -->

Carries the underlying system error for a failed source lookup. It is relevant when `code` is `source_error`.

### INI key <a name="ini-group-key"></a>

#### `riwo::toolkit::basic_ini::group_key::group` <a name="toolkit-field-group-key-group"></a>

<!-- signature:riwo.toolkit.field-group-key-group -->

Contains the INI section name for one key. The group and key together identify the entry addressed by `basic_ini`.

#### `riwo::toolkit::basic_ini::group_key::key` <a name="toolkit-field-group-key-key"></a>

<!-- signature:riwo.toolkit.field-group-key-key -->

Contains the key name within the INI section stored in `group`.

### Logger configuration <a name="logger-configuration"></a>

#### `riwo::toolkit::logger::config_t::path` <a name="toolkit-field-logger-config-path"></a>

<!-- signature:riwo.toolkit.field-logger-config-path -->

Selects the output directory for file sinks. An empty path leaves file output disabled. Relative paths are resolved from the executable directory.

#### `riwo::toolkit::logger::config_t::time_mode` <a name="toolkit-field-logger-config-time-mode"></a>

<!-- signature:riwo.toolkit.field-logger-config-time-mode -->

Selects how timestamps are formatted, including UTC or local time and the corresponding timezone-aware variants.

#### `riwo::toolkit::logger::config_t::line_break` <a name="toolkit-field-logger-config-line-break"></a>

<!-- signature:riwo.toolkit.field-logger-config-line-break -->

Enables line breaks in formatted log output when true.

#### `riwo::toolkit::logger::config_t::level` <a name="toolkit-field-logger-config-level"></a>

<!-- signature:riwo.toolkit.field-logger-config-level -->

Sets the minimum level independently for the console and daily file sinks through `level.console` and `level.daily`. A level of `off` disables that sink.

#### `riwo::toolkit::logger::config_t::max_file_size` <a name="toolkit-field-logger-config-max-file-size"></a>

<!-- signature:riwo.toolkit.field-logger-config-max-file-size -->

Sets the rotation size limits in bytes for the warning, error, and critical file sinks through `warning`, `error`, and `critical`.

#### `riwo::toolkit::logger::config_t::max_file_count` <a name="toolkit-field-logger-config-max-file-count"></a>

<!-- signature:riwo.toolkit.field-logger-config-max-file-count -->

Sets how many rotated files to retain for the warning, error, and critical sinks through `warning`, `error`, and `critical`.

#### `riwo::toolkit::logger::config_t::output_format` <a name="toolkit-field-logger-config-output-format"></a>

<!-- signature:riwo.toolkit.field-logger-config-output-format -->

Selects text output or newline-delimited JSON records with `output_format_t::text` or `output_format_t::json_lines`.

### Source location <a name="source-location"></a>

#### `riwo::toolkit::logger::source_loc::file` <a name="toolkit-field-source-loc-file"></a>

<!-- signature:riwo.toolkit.field-source-loc-file -->

Points to the source file name associated with a log record. Logging macros populate it from the call site.

#### `riwo::toolkit::logger::source_loc::func` <a name="toolkit-field-source-loc-func"></a>

<!-- signature:riwo.toolkit.field-source-loc-func -->

Points to the function name associated with a log record. Logging macros populate it from the call site.

#### `riwo::toolkit::logger::source_loc::line` <a name="toolkit-field-source-loc-line"></a>

<!-- signature:riwo.toolkit.field-source-loc-line -->

Stores the source line number associated with a log record. Logging macros capture it at the call site.

### Module registration and results <a name="module-results"></a>

#### `riwo::toolkit::modules::dependency::children` <a name="toolkit-field-modules-dependency-children"></a>

<!-- signature:riwo.toolkit.field-modules-dependency-children -->

Lists modules that depend on the module being registered. The registry uses these relationships to order initialization and reverse-order cleanup.

#### `riwo::toolkit::modules::dependency::parents` <a name="toolkit-field-modules-dependency-parents"></a>

<!-- signature:riwo.toolkit.field-modules-dependency-parents -->

Lists modules that must initialize successfully before the module being registered can start.

#### `riwo::toolkit::modules::unexpected::failures` <a name="toolkit-field-modules-unexpected-failures"></a>

<!-- signature:riwo.toolkit.field-modules-unexpected-failures -->

Lists modules whose initialization failed.

#### `riwo::toolkit::modules::unexpected::unregistered` <a name="toolkit-field-modules-unexpected-unregistered"></a>

<!-- signature:riwo.toolkit.field-modules-unexpected-unregistered -->

Lists dependency names that have no registered module initializer.

#### `riwo::toolkit::modules::unexpected::children` <a name="toolkit-field-modules-unexpected-children"></a>

<!-- signature:riwo.toolkit.field-modules-unexpected-children -->

Lists child modules affected by the initialization failure.

#### `riwo::toolkit::modules::unexpected::rollback_failures` <a name="toolkit-field-modules-unexpected-rollback-failures"></a>

<!-- signature:riwo.toolkit.field-modules-unexpected-rollback-failures -->

Lists modules whose cleanup failed while the registry rolled back a partially completed initialization.

#### `riwo::toolkit::modules::unexpected::startup_exceptions` <a name="toolkit-field-modules-unexpected-startup-exceptions"></a>

<!-- signature:riwo.toolkit.field-modules-unexpected-startup-exceptions -->

Maps module names to exceptions thrown by their initializers. Inspect an exception pointer to recover the original exception.

#### `riwo::toolkit::modules::stop_result::failures` <a name="toolkit-field-modules-stop-result-failures"></a>

<!-- signature:riwo.toolkit.field-modules-stop-result-failures -->

Lists modules whose registered cleanup callbacks failed during shutdown.

#### `riwo::toolkit::modules::stop_result::busy` <a name="toolkit-field-modules-stop-result-busy"></a>

<!-- signature:riwo.toolkit.field-modules-stop-result-busy -->

Is true when shutdown could not proceed because module initialization or shutdown was already in progress.

## Macro interfaces <a name="macros"></a>

Each macro below has a source-backed declaration. Logging macros capture the call-site source location. Module registration macros belong at translation-unit scope.

### Default logger <a name="default-logger-macros"></a>

#### `riwo_toolkit_log` <a name="toolkit-macro-riwo-toolkit-log"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log -->

Writes a message through the default logger and uses Level as the compile-time logger severity. Forward the message and any formatting arguments after Level.

#### `riwo_toolkit_log_trace` <a name="toolkit-macro-riwo-toolkit-log-trace"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-trace -->

Writes through the default logger at the trace level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_log_debug` <a name="toolkit-macro-riwo-toolkit-log-debug"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-debug -->

Writes through the default logger at the debug level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_log_info` <a name="toolkit-macro-riwo-toolkit-log-info"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-info -->

Writes through the default logger at the information level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_log_warning` <a name="toolkit-macro-riwo-toolkit-log-warning"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-warning -->

Writes through the default logger at the warning level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_log_error` <a name="toolkit-macro-riwo-toolkit-log-error"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-error -->

Writes through the default logger at the error level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_log_critical` <a name="toolkit-macro-riwo-toolkit-log-critical"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-log-critical -->

Writes through the default logger at the critical level. The macro records the call-site source location and forwards the message and formatting arguments.

### Named logger <a name="named-logger-macros"></a>

#### `riwo_toolkit_clog` <a name="toolkit-macro-riwo-toolkit-clog"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog -->

Writes through the logger selected by name and uses Level as the compile-time logger severity. Forward the message and formatting arguments after name.

#### `riwo_toolkit_clog_trace` <a name="toolkit-macro-riwo-toolkit-clog-trace"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-trace -->

Writes through the logger selected by name at the trace level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_clog_debug` <a name="toolkit-macro-riwo-toolkit-clog-debug"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-debug -->

Writes through the logger selected by name at the debug level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_clog_info` <a name="toolkit-macro-riwo-toolkit-clog-info"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-info -->

Writes through the logger selected by name at the information level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_clog_warning` <a name="toolkit-macro-riwo-toolkit-clog-warning"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-warning -->

Writes through the logger selected by name at the warning level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_clog_error` <a name="toolkit-macro-riwo-toolkit-clog-error"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-error -->

Writes through the logger selected by name at the error level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_clog_critical` <a name="toolkit-macro-riwo-toolkit-clog-critical"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-clog-critical -->

Writes through the logger selected by name at the critical level. The macro records the call-site source location and forwards the message and formatting arguments.

### Module registration <a name="module-registration-macros"></a>

#### `RIWO_TOOLKIT_MODULE_INIT` <a name="toolkit-macro-riwo-toolkit-module-init"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-module-init -->

Registers a module initializer at translation-unit scope. Pass a module name and an initializer, optionally preceded by a dependency description. The initializer accepts no argument or a string_vector and returns void or bool. Startup reports failure through modules::do_init().

#### `RIWO_TOOLKIT_MODULE_DEINIT` <a name="toolkit-macro-riwo-toolkit-module-deinit"></a>

<!-- signature:riwo.toolkit.macro.riwo-toolkit-module-deinit -->

Registers a void cleanup callback for a module name at translation-unit scope. The callback runs during modules::do_stop() after module startup and follows reverse dependency order.

## Behavior and use <a name="behavior"></a>

Configuration resolution creates a snapshot only after every field validates. Result aggregates own their strings and values, while `config_inputs` stores non-owning pointers and a callable. Logger configuration is passed by value to `set_config()`. Module initialization and cleanup results describe failures without terminating the process.

## Errors and limits <a name="errors"></a>

Invalid configuration produces `config_error` entries and does not publish a partial snapshot. Logging file setup failures are returned by `set_config()` and leave the previous configuration active. Module startup failures report failed, missing, or rolled-back modules through `unexpected`.

## Related documentation <a name="related"></a>

- [Argument parser](arguments-api.md) explains parsing status and result handling.
- [Resolving typed configuration](configuration-api.md) explains source precedence and validation.
- [INI data](ini-api.md) explains section/key access.
- [riwo::toolkit::logger](logging-api.md) explains sinks, levels, and structured logging.
- [riwo::toolkit::modules](modules-api.md) explains initialization dependencies and rollback.
