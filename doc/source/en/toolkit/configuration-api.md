Call `riwo::toolkit::resolve_config()` to combine command-line options, environment variables, an INI file and defaults into a typed snapshot. Each resolved entry records which source supplied its value.

## Header and CMake {#header-and-cmake}

Include `<riwo/toolkit/config.h>` for the declarations below. They belong to `riwo::toolkit`. Link the `toolkit` component from an installed Riwo package.

```cmake
find_package(Riwo REQUIRED COMPONENTS toolkit)
target_link_libraries(my_app PRIVATE Riwo::toolkit)
```

## Declarations {#declarations}

### `config_field` {#config-field}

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

Describe one setting per field. Use a unique `group/key` with a single slash and a nonempty group and key. `option` names the identification used with `args_parser`. `environment` names the variable to look up. A field with `required == false` and no available value is omitted from the snapshot.

### `config_type` {#config-type}

{{signature:riwo.toolkit.config-type}}

Each enumerator selects a variant alternative in `config_value_t`. Text produces `std::string`, boolean produces `bool`, integer produces `int64_t`, and real produces `double`. Boolean fields accept `true`, `1`, `false` and `0`. Numeric input must parse in full and real values must be finite.

### `config_inputs` {#config-inputs}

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

Point `file` at a loaded INI object and `options` at parsed arguments when you want to consult those sources. Keep the pointed-to objects alive during the call. The optional environment callback is called with the variable name. Return an empty optional for an unset variable or a failed expected for a lookup error.

### `resolve_config()` {#resolve-config}

{{signature:riwo.toolkit.resolve-config}}

The function processes the supplied fields during the call. On success, the returned map owns the resolved values and their source information. On failure, `.error()` returns the diagnostics collected across the fields.

### `config_value_t` {#config-value}

{{signature:riwo.toolkit.config-value}}

A resolved value holds exactly one of these four types. The field’s declared type selects the active alternative.

### `config_entry` {#config-entry}

```cpp
struct config_entry
{
	config_value_t value {};
	config_source source {};
	std::string source_key {};
};
```

Look up an entry by its schema key. Read `value` with `std::get<T>` when you know its type or with `std::visit` for mixed fields. `source_key` is the option identification, environment variable name, or `group/key` used by the selected source.

### `config_source` {#config-source}

{{signature:riwo.toolkit.config-source}}

`source` identifies the origin of a resolved value. An error can also carry the origin when resolution reached a particular source.

`command_line` means the option supplied the value. `environment` means the environment callback supplied it. `ini_file` means the loaded INI entry supplied it. `default_value` means the field's schema default was used. This is also the order in which the resolver checks sources.

### `config_snapshot_t` {#config-snapshot}

{{signature:riwo.toolkit.config-snapshot}}

The map keys are the schema keys of all resolved fields. Use `find()` for an optional field that may be absent.

### `config_error` {#config-error}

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

`key` identifies the field. When present, `source` and `source_key` identify the input to inspect. `error` contains the underlying error code for a failed environment lookup. Diagnostics omit the input value.

### `config_error_code` {#config-error-code}

{{signature:riwo.toolkit.config-error-code}}

`invalid_field` identifies an invalid or duplicate key or invalid bounds. `missing` identifies a required field with no value. `invalid_type` identifies a conversion failure and `out_of_range` a value outside its inclusive bounds. `source_error` reports a failed environment lookup.

## Resolve a field and read its value {#behavior}

With default inputs, only the field defaults are available. This function resolves an integer port and reads its typed value. With the schema shown it returns `8080`.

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

When multiple sources are supplied, the first available value wins in this order: command-line option, environment variable, INI setting, then default. A present but invalid higher-priority value produces a diagnostic. An absent higher-priority value allows the next source to be consulted.

## Handling validation errors {#errors}

Read the error vector before accessing a snapshot. For example, a port of `0` with `minimum = 1` yields `out_of_range`. If another required field has no value, both diagnostics are returned in field order. For integer bounds use `int64_t`, and for real bounds use finite `double` values. Bounds are inclusive and the minimum must be less than or equal to the maximum.

## See also {#related}

The [configuration example]({{page:toolkit.example.config}}) prints diagnostics with the source key for each field. [Parse command-line arguments]({{page:toolkit.parse-arguments}}) shows how to populate `inputs.options`, and the [INI example]({{page:toolkit.example.ini}}) loads a file for `inputs.file`.
