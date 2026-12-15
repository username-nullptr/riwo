## Declarations {#declarations}

This page indexes public aggregate fields and documents the public registration and logging macros. Set input fields before calling the operation that consumes their containing value.

### Argument parsing results {#argument-results}

#### `riwo::toolkit::args_parser::parse_result::status` {#toolkit-field-parse-result-status}

{{signature:riwo.toolkit.field.parse-result-status}}

Reports `success`, `help`, `version`, or `error`. The status determines whether the application should continue, display `message`, or report invalid input.

#### `riwo::toolkit::args_parser::parse_result::options` {#toolkit-field-parse-result-options}

{{signature:riwo.toolkit.field.parse-result-options}}

Maps each option's registered identification string to its parsed value. Flag options are represented by the string value `"true"`.

#### `riwo::toolkit::args_parser::parse_result::positional` {#toolkit-field-parse-result-positional}

{{signature:riwo.toolkit.field.parse-result-positional}}

Contains arguments that were not consumed as options or command names, in input order.

#### `riwo::toolkit::args_parser::parse_result::command` {#toolkit-field-parse-result-command}

{{signature:riwo.toolkit.field.parse-result-command}}

Contains the selected subcommand name, or an empty string when parsing did not select a command.

#### `riwo::toolkit::args_parser::parse_result::message` {#toolkit-field-parse-result-message}

{{signature:riwo.toolkit.field.parse-result-message}}

Contains help or version text for those statuses, or a diagnostic when the status is `error`.

### Configuration schema and results {#configuration-fields}

#### `riwo::toolkit::config_field::key` {#toolkit-field-config-field-key}

{{signature:riwo.toolkit.field-config-field-key}}

Names the configuration value. The same key identifies its INI group/key path and its entry in the resolved snapshot.

#### `riwo::toolkit::config_field::type` {#toolkit-field-config-field-type}

{{signature:riwo.toolkit.field-config-field-type}}

Selects the value type to parse. It determines whether inputs become text, boolean, integer, or real values.

#### `riwo::toolkit::config_field::default_value` {#toolkit-field-config-field-default-value}

{{signature:riwo.toolkit.field.config-field-default-value}}

Provides a text-form default used when no higher-priority input supplies this key. The value is parsed using `type`.

#### `riwo::toolkit::config_field::environment` {#toolkit-field-config-field-environment}

{{signature:riwo.toolkit.field.config-field-environment}}

Names the environment variable used as an input source. An empty name disables environment lookup for this field.

#### `riwo::toolkit::config_field::option` {#toolkit-field-config-field-option}

{{signature:riwo.toolkit.field.config-field-option}}

Names the key to read from `config_inputs::options`. Use the option identification registered with `args_parser`.

#### `riwo::toolkit::config_field::required` {#toolkit-field-config-field-required}

{{signature:riwo.toolkit.field.config-field-required}}

Requires a value after all configured sources and the default have been considered. Missing required values produce a `config_error`.

#### `riwo::toolkit::config_field::minimum` {#toolkit-field-config-field-minimum}

{{signature:riwo.toolkit.field.config-field-minimum}}

Sets the inclusive lower bound for an integer or real value. The bound alternative must match the selected numeric type.

#### `riwo::toolkit::config_field::maximum` {#toolkit-field-config-field-maximum}

{{signature:riwo.toolkit.field.config-field-maximum}}

Sets the inclusive upper bound for an integer or real value. The bound alternative must match the selected numeric type.

#### `riwo::toolkit::config_field::number` {#toolkit-alias-config-field-number}

{{signature:riwo.toolkit.alias.config-field-number}}

The numeric type used by `minimum` and `maximum`. It stores either an `int64_t` or a `double` bound.

#### `riwo::toolkit::config_inputs::file` {#toolkit-field-config-inputs-file}

{{signature:riwo.toolkit.field.config-inputs-file}}

Points to the INI source used to resolve configuration. A null pointer means no INI file is supplied.

#### `riwo::toolkit::config_inputs::options` {#toolkit-field-config-inputs-options}

{{signature:riwo.toolkit.field.config-inputs-options}}

Points to parsed command-line option values. A null pointer means no command-line values are supplied.

#### `riwo::toolkit::config_inputs::environment` {#toolkit-field-config-inputs-environment}

{{signature:riwo.toolkit.field.config-inputs-environment}}

Provides the environment lookup callback. It returns an expected optional string so lookup failures can be reported separately from an unset variable.

#### `riwo::toolkit::config_entry::value` {#toolkit-field-config-entry-value}

{{signature:riwo.toolkit.field.config-entry-value}}

Stores the resolved value as a string, boolean, 64-bit integer, or double.

#### `riwo::toolkit::config_entry::source` {#toolkit-field-config-entry-source}

{{signature:riwo.toolkit.field.config-entry-source}}

Identifies which configured source supplied the resolved value, including the default when no external input overrides it.

#### `riwo::toolkit::config_entry::source_key` {#toolkit-field-config-entry-source-key}

{{signature:riwo.toolkit.field.config-entry-source-key}}

Records the key used in the selected source, such as an INI path, environment variable name, or command-line option identification.

#### `riwo::toolkit::config_error::key` {#toolkit-field-config-error-key}

{{signature:riwo.toolkit.field.config-error-key}}

Identifies the configuration field whose value failed validation or lookup.

#### `riwo::toolkit::config_error::code` {#toolkit-field-config-error-code}

{{signature:riwo.toolkit.field.config-error-code}}

Classifies the failure, such as a missing value, invalid type, out-of-range value, or source error.

#### `riwo::toolkit::config_error::source` {#toolkit-field-config-error-source}

{{signature:riwo.toolkit.field.config-error-source}}

Identifies the input source involved in the failure when one can be determined. It is empty for errors unrelated to a specific input source.

#### `riwo::toolkit::config_error::source_key` {#toolkit-field-config-error-source-key}

{{signature:riwo.toolkit.field.config-error-source-key}}

Names the key in the failed source, when available. Use it to report which environment variable, option, or INI entry needs correction.

#### `riwo::toolkit::config_error::error` {#toolkit-field-config-error-error}

{{signature:riwo.toolkit.field-config-error-error}}

Carries the underlying system error for a failed source lookup. It is relevant when `code` is `source_error`.

### INI key {#ini-group-key}

#### `riwo::toolkit::basic_ini::group_key::group` {#toolkit-field-group-key-group}

{{signature:riwo.toolkit.field-group-key-group}}

Contains the INI section name for one key. The group and key together identify the entry addressed by `basic_ini`.

#### `riwo::toolkit::basic_ini::group_key::key` {#toolkit-field-group-key-key}

{{signature:riwo.toolkit.field-group-key-key}}

Contains the key name within the INI section stored in `group`.

### Logger configuration {#logger-configuration}

#### `riwo::toolkit::logger::config_t::path` {#toolkit-field-logger-config-path}

{{signature:riwo.toolkit.field-logger-config-path}}

Selects the output directory for file sinks. An empty path leaves file output disabled. Relative paths are resolved from the executable directory.

#### `riwo::toolkit::logger::config_t::time_mode` {#toolkit-field-logger-config-time-mode}

{{signature:riwo.toolkit.field-logger-config-time-mode}}

Selects how timestamps are formatted, including UTC or local time and the corresponding timezone-aware variants.

#### `riwo::toolkit::logger::config_t::line_break` {#toolkit-field-logger-config-line-break}

{{signature:riwo.toolkit.field-logger-config-line-break}}

Enables line breaks in formatted log output when true.

#### `riwo::toolkit::logger::config_t::level` {#toolkit-field-logger-config-level}

{{signature:riwo.toolkit.field-logger-config-level}}

Sets the minimum level independently for the console and daily file sinks through `level.console` and `level.daily`. A level of `off` disables that sink.

#### `riwo::toolkit::logger::config_t::max_file_size` {#toolkit-field-logger-config-max-file-size}

{{signature:riwo.toolkit.field-logger-config-max-file-size}}

Sets the rotation size limits in bytes for the warning, error, and critical file sinks through `warning`, `error`, and `critical`.

#### `riwo::toolkit::logger::config_t::max_file_count` {#toolkit-field-logger-config-max-file-count}

{{signature:riwo.toolkit.field-logger-config-max-file-count}}

Sets how many rotated files to retain for the warning, error, and critical sinks through `warning`, `error`, and `critical`.

#### `riwo::toolkit::logger::config_t::output_format` {#toolkit-field-logger-config-output-format}

{{signature:riwo.toolkit.field-logger-config-output-format}}

Selects text output or newline-delimited JSON records with `output_format_t::text` or `output_format_t::json_lines`.

### Source location {#source-location}

#### `riwo::toolkit::logger::source_loc::file` {#toolkit-field-source-loc-file}

{{signature:riwo.toolkit.field-source-loc-file}}

Points to the source file name associated with a log record. Logging macros populate it from the call site.

#### `riwo::toolkit::logger::source_loc::func` {#toolkit-field-source-loc-func}

{{signature:riwo.toolkit.field-source-loc-func}}

Points to the function name associated with a log record. Logging macros populate it from the call site.

#### `riwo::toolkit::logger::source_loc::line` {#toolkit-field-source-loc-line}

{{signature:riwo.toolkit.field-source-loc-line}}

Stores the source line number associated with a log record. Logging macros capture it at the call site.

### Module registration and results {#module-results}

#### `riwo::toolkit::modules::dependency::children` {#toolkit-field-modules-dependency-children}

{{signature:riwo.toolkit.field-modules-dependency-children}}

Lists modules that depend on the module being registered. The registry uses these relationships to order initialization and reverse-order cleanup.

#### `riwo::toolkit::modules::dependency::parents` {#toolkit-field-modules-dependency-parents}

{{signature:riwo.toolkit.field-modules-dependency-parents}}

Lists modules that must initialize successfully before the module being registered can start.

#### `riwo::toolkit::modules::unexpected::failures` {#toolkit-field-modules-unexpected-failures}

{{signature:riwo.toolkit.field-modules-unexpected-failures}}

Lists modules whose initialization failed.

#### `riwo::toolkit::modules::unexpected::unregistered` {#toolkit-field-modules-unexpected-unregistered}

{{signature:riwo.toolkit.field-modules-unexpected-unregistered}}

Lists dependency names that have no registered module initializer.

#### `riwo::toolkit::modules::unexpected::children` {#toolkit-field-modules-unexpected-children}

{{signature:riwo.toolkit.field-modules-unexpected-children}}

Lists child modules affected by the initialization failure.

#### `riwo::toolkit::modules::unexpected::rollback_failures` {#toolkit-field-modules-unexpected-rollback-failures}

{{signature:riwo.toolkit.field-modules-unexpected-rollback-failures}}

Lists modules whose cleanup failed while the registry rolled back a partially completed initialization.

#### `riwo::toolkit::modules::unexpected::startup_exceptions` {#toolkit-field-modules-unexpected-startup-exceptions}

{{signature:riwo.toolkit.field-modules-unexpected-startup-exceptions}}

Maps module names to exceptions thrown by their initializers. Inspect an exception pointer to recover the original exception.

#### `riwo::toolkit::modules::stop_result::failures` {#toolkit-field-modules-stop-result-failures}

{{signature:riwo.toolkit.field-modules-stop-result-failures}}

Lists modules whose registered cleanup callbacks failed during shutdown.

#### `riwo::toolkit::modules::stop_result::busy` {#toolkit-field-modules-stop-result-busy}

{{signature:riwo.toolkit.field-modules-stop-result-busy}}

Is true when shutdown could not proceed because module initialization or shutdown was already in progress.

## Macro interfaces {#macros}

Each macro below has a source-backed declaration. Logging macros capture the call-site source location. Module registration macros belong at translation-unit scope.

### Default logger {#default-logger-macros}

#### `riwo_toolkit_log` {#toolkit-macro-riwo-toolkit-log}

{{signature:riwo.toolkit.macro.riwo-toolkit-log}}

Writes a message through the default logger and uses Level as the compile-time logger severity. Forward the message and any formatting arguments after Level.

#### `riwo_toolkit_log_trace` {#toolkit-macro-riwo-toolkit-log-trace}

{{signature:riwo.toolkit.macro.riwo-toolkit-log-trace}}

Writes through the default logger at the trace level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_log_debug` {#toolkit-macro-riwo-toolkit-log-debug}

{{signature:riwo.toolkit.macro.riwo-toolkit-log-debug}}

Writes through the default logger at the debug level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_log_info` {#toolkit-macro-riwo-toolkit-log-info}

{{signature:riwo.toolkit.macro.riwo-toolkit-log-info}}

Writes through the default logger at the information level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_log_warning` {#toolkit-macro-riwo-toolkit-log-warning}

{{signature:riwo.toolkit.macro.riwo-toolkit-log-warning}}

Writes through the default logger at the warning level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_log_error` {#toolkit-macro-riwo-toolkit-log-error}

{{signature:riwo.toolkit.macro.riwo-toolkit-log-error}}

Writes through the default logger at the error level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_log_critical` {#toolkit-macro-riwo-toolkit-log-critical}

{{signature:riwo.toolkit.macro.riwo-toolkit-log-critical}}

Writes through the default logger at the critical level. The macro records the call-site source location and forwards the message and formatting arguments.

### Named logger {#named-logger-macros}

#### `riwo_toolkit_clog` {#toolkit-macro-riwo-toolkit-clog}

{{signature:riwo.toolkit.macro.riwo-toolkit-clog}}

Writes through the logger selected by name and uses Level as the compile-time logger severity. Forward the message and formatting arguments after name.

#### `riwo_toolkit_clog_trace` {#toolkit-macro-riwo-toolkit-clog-trace}

{{signature:riwo.toolkit.macro.riwo-toolkit-clog-trace}}

Writes through the logger selected by name at the trace level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_clog_debug` {#toolkit-macro-riwo-toolkit-clog-debug}

{{signature:riwo.toolkit.macro.riwo-toolkit-clog-debug}}

Writes through the logger selected by name at the debug level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_clog_info` {#toolkit-macro-riwo-toolkit-clog-info}

{{signature:riwo.toolkit.macro.riwo-toolkit-clog-info}}

Writes through the logger selected by name at the information level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_clog_warning` {#toolkit-macro-riwo-toolkit-clog-warning}

{{signature:riwo.toolkit.macro.riwo-toolkit-clog-warning}}

Writes through the logger selected by name at the warning level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_clog_error` {#toolkit-macro-riwo-toolkit-clog-error}

{{signature:riwo.toolkit.macro.riwo-toolkit-clog-error}}

Writes through the logger selected by name at the error level. The macro records the call-site source location and forwards the message and formatting arguments.

#### `riwo_toolkit_clog_critical` {#toolkit-macro-riwo-toolkit-clog-critical}

{{signature:riwo.toolkit.macro.riwo-toolkit-clog-critical}}

Writes through the logger selected by name at the critical level. The macro records the call-site source location and forwards the message and formatting arguments.

### Module registration {#module-registration-macros}

#### `RIWO_TOOLKIT_MODULE_INIT` {#toolkit-macro-riwo-toolkit-module-init}

{{signature:riwo.toolkit.macro.riwo-toolkit-module-init}}

Registers a module initializer at translation-unit scope. Pass a module name and an initializer, optionally preceded by a dependency description. The initializer accepts no argument or a string_vector and returns void or bool. Startup reports failure through modules::do_init().

#### `RIWO_TOOLKIT_MODULE_DEINIT` {#toolkit-macro-riwo-toolkit-module-deinit}

{{signature:riwo.toolkit.macro.riwo-toolkit-module-deinit}}

Registers a void cleanup callback for a module name at translation-unit scope. The callback runs during modules::do_stop() after module startup and follows reverse dependency order.

## Behavior and use {#behavior}

Configuration resolution creates a snapshot only after every field validates. Result aggregates own their strings and values, while `config_inputs` stores non-owning pointers and a callable. Logger configuration is passed by value to `set_config()`. Module initialization and cleanup results describe failures without terminating the process.

## Errors and limits {#errors}

Invalid configuration produces `config_error` entries and does not publish a partial snapshot. Logging file setup failures are returned by `set_config()` and leave the previous configuration active. Module startup failures report failed, missing, or rolled-back modules through `unexpected`.

## Related documentation {#related}

- {{page:api.toolkit.arguments}} explains parsing status and result handling.
- {{page:api.toolkit.configuration}} explains source precedence and validation.
- {{page:api.toolkit.ini}} explains section/key access.
- {{page:api.toolkit.logging}} explains sinks, levels, and structured logging.
- {{page:api.toolkit.modules}} explains initialization dependencies and rollback.
