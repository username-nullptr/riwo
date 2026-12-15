`args_parser` turns an argument vector into named options, a command, positional arguments, and an explicit result status. Use `parse()` when the application should decide how to handle help, version, and errors.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/toolkit/args_parser.h>` or the umbrella `<riwo/toolkit.h>`. Link the Toolkit component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

All declarations on this page are in `riwo::toolkit` unless a nested type is named.

## Behavior <a name="behavior"></a>

Register options and commands before parsing. `parse()` reports help, version, and invalid input in `parse_result` instead of exiting the process, so the application controls output and exit status. Argument strings and returned values own their data.

## Parser types <a name="declarations"></a>

### `args_parser` <a name="ref-args-parser"></a>

<!-- signature:riwo.toolkit.args-parser -->

The parser owns its registered options and child commands. It cannot be copied or moved. Construct a parser, register its options, then call `parse()` for each argument vector.

### `parse_status` <a name="ref-args-parser-status"></a>

<!-- signature:riwo.toolkit.args-parser.status -->

Check this status before reading the parsed arguments or displaying the result message.

#### `parse_result` <a name="ref-args-parser-result"></a>

<!-- signature:riwo.toolkit.args-parser.result -->

Read `status` first. A successful result contains the option map in `options`, positional values in `positional` and the selected command name in `command`. For help, version information or a diagnostic, read `message`.

The returned options and strings own their contents. `arguments_t` maps the identification string of each registered option to a `riwo::value`.

## Register options and commands <a name="registration"></a>

### `add_group()` <a name="ref-args-parser-add-group"></a>

<!-- signature:riwo.toolkit.args-parser.add-group -->

Register an option that consumes a value. Put comma-separated aliases in `rule`, for example `"-o,--output"`. Each alias refers to one logical option, so it can be supplied only once. The optional `identification` is the key stored in `parse_result::options`; when it is empty, the alias used in the input is the key.

Both `--output=file.txt` and `--output file.txt` supply a value. Use a stable identification when several aliases should map to the same key.

### `add_flag()` <a name="ref-args-parser-add-flag"></a>

<!-- signature:riwo.toolkit.args-parser.add-flag -->

Register a valueless option such as `"-v,--verbose"`. In `parse()` results, a flag maps to the string value `"true"`. Short flags can be grouped, so `-vq` is equivalent to `-v -q` when both aliases are registered.

### `add_command()` <a name="ref-args-parser-add-command"></a>

<!-- signature:riwo.toolkit.args-parser.add-command -->

Register a named command and receive the child parser by reference. Add command-specific options through that reference. The result's `command` is the selected command name, while `options` contains the options parsed by the selected parser. Command names must be nonempty, must not begin with `-`, and must not contain spaces or `=`. A duplicate or invalid name throws `riwo::invalid_argument`.

### Help and version <a name="help-version"></a>

Call `set_help_title()` to set the heading. `set_version()` enables `--version`; `set_v()` sets the displayed short version and enables `-v`. `enable_h()` enables `-h` as an alias for `--help`, while `disable_h()` removes that alias. `set_help_extension()` appends application-specific text to help output. The fluent setters return the parser by reference.

## Parse an argument vector <a name="parse"></a>

### `parse(argc, argv)` <a name="ref-args-parser-parse-argv"></a>

<!-- signature:riwo.toolkit.args-parser.parse-argv -->

Parses the process argument array and returns a structured result without terminating the process. A nonpositive count supplies an empty argument list.

### `parse(args)` <a name="ref-args-parser-parse-args"></a>

<!-- signature:riwo.toolkit.args-parser.parse-args -->

Both overloads treat element zero as the program name and return a `parse_result`. Pass a `string_vector` when the arguments are already stored in Riwo's string container. The parser accepts `--name=value`, `--name value`, registered short options, and combined short flags. A standalone `--` ends option processing and makes all remaining elements positional.

On success, `options` contains registered values, `positional` contains unconsumed arguments, and `command` is empty when no command was selected. Help and version requests return their respective status rather than exiting the process. Unknown options, missing values, and duplicate options return `error`; inspect `message` before using `options`.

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

The runnable [argument parser example](args-parser.md) shows a complete command and output path.

## Legacy parsing functions <a name="legacy-parsing"></a>

The `parsing()` overloads return only the option map. Overloads that accept `other` append positional arguments there. These functions use legacy parsing rules and terminate the process to report help, version, or parse errors. The overload without `other` also terminates when positional arguments remain. Prefer `parse()` for libraries and applications that must control exit behavior.

The overloaded `operator&` checks whether an identification key exists in an `arguments_t` map. It does not inspect or convert the stored value.

## Threading, ownership, and errors <a name="errors"></a>

`parse()` reads the argument vector during the call and returns owning result strings and values. It does not start threads or retain the input vector. Invalid command registration throws `riwo::invalid_argument`; malformed input is represented by `parse_status::error`. The legacy `parsing()` functions may call `std::exit()` as described above.

## Complete public declarations <a name="full-declarations"></a>

The blocks below list the complete public signatures, including overloads. The sections above explain how the APIs behave and how to use them.

### Argument parser <a name="reference-arguments"></a>

#### `riwo::toolkit::args_parser::arguments_t` <a name="ref-args-parser-arguments"></a>

<!-- signature:riwo.toolkit.args-parser.arguments -->

Maps each registered option identifier to its parsed value. Positional arguments are kept separately.

#### `riwo::toolkit::args_parser::parse_status::success` <a name="ref-args-parser-parse-status-success"></a>

<!-- signature:riwo.toolkit.args-parser.parse-status.success -->

Parsing succeeded. Read the options, positional arguments and selected command from the result.

#### `riwo::toolkit::args_parser::parse_status::help` <a name="ref-args-parser-parse-status-help"></a>

<!-- signature:riwo.toolkit.args-parser.parse-status.help -->

The user requested help. Display the generated message and skip normal command execution.

#### `riwo::toolkit::args_parser::parse_status::version` <a name="ref-args-parser-parse-status-version"></a>

<!-- signature:riwo.toolkit.args-parser.parse-status.version -->

The user requested the configured version text. It is available in the result message.

#### `riwo::toolkit::args_parser::parse_status::error` <a name="ref-args-parser-parse-status-error"></a>

<!-- signature:riwo.toolkit.args-parser.parse-status.error -->

An argument was rejected. Inspect the result message for the diagnostic before continuing.

#### `riwo::toolkit::args_parser::args_parser` <a name="ref-args-parser-constructor"></a>

<!-- signature:riwo.toolkit.args-parser.constructor -->

Creates a parser with an optional title for the help output. The short help switch is initially disabled.

#### `riwo::toolkit::args_parser::~args_parser` <a name="ref-args-parser-destructor"></a>

<!-- signature:riwo.toolkit.args-parser.destructor -->

Releases registered options and child parsers. References returned by `add_command()` expire with their parent.

#### `riwo::toolkit::args_parser::set_help_title` <a name="ref-args-parser-set-help-title"></a>

<!-- signature:riwo.toolkit.args-parser.set-help-title -->

Replaces the title printed above the option list and returns the parser for chaining.

#### `riwo::toolkit::args_parser::set_version` <a name="ref-args-parser-set-version"></a>

<!-- signature:riwo.toolkit.args-parser.set-version -->

Sets the text returned for `--version`. If empty, the long switch falls back to the text set by `set_v()`.

#### `riwo::toolkit::args_parser::set_v` <a name="ref-args-parser-set-v"></a>

<!-- signature:riwo.toolkit.args-parser.set-v -->

Sets the text for `-v`. A nonempty value enables the short version switch.

#### `riwo::toolkit::args_parser::enable_h` <a name="ref-args-parser-enable-h"></a>

<!-- signature:riwo.toolkit.args-parser.enable-h -->

Enables `-h` as a short spelling of the help option.

#### `riwo::toolkit::args_parser::disable_h` <a name="ref-args-parser-disable-h"></a>

<!-- signature:riwo.toolkit.args-parser.disable-h -->

Disables the short `-h` switch. The long `--help` switch remains available to `parse()`.

#### `riwo::toolkit::args_parser::set_help_extension` <a name="ref-args-parser-set-help-extension"></a>

<!-- signature:riwo.toolkit.args-parser.set-help-extension -->

Sets extra text at the end of the generated help, such as a usage example.

#### `riwo::toolkit::args_parser::parsing` <a name="ref-args-parser-parsing-argc-other"></a>

<!-- signature:riwo.toolkit.args-parser.parsing.argc-other -->

Uses the legacy command-line parser and appends positional arguments to `other`. Help, version and parse errors can terminate the process.

#### `riwo::toolkit::args_parser::parsing` <a name="ref-args-parser-parsing-arguments-other"></a>

<!-- signature:riwo.toolkit.args-parser.parsing.arguments-other -->

Appends positional values to `other` and returns parsed options. The legacy parser rejects repeated positional values.

#### `riwo::toolkit::args_parser::parsing` <a name="ref-args-parser-parsing-argc"></a>

<!-- signature:riwo.toolkit.args-parser.parsing.argc -->

Parses the command line with no destination for positional values. Any positional value makes this overload print an error and exit.

#### `riwo::toolkit::args_parser::parsing` <a name="ref-args-parser-parsing-arguments"></a>

<!-- signature:riwo.toolkit.args-parser.parsing.arguments -->

Returns options from the argument vector. Use the overload taking `other` if positional values are allowed, as this overload exits on such input.

#### `riwo::toolkit::operator&` <a name="ref-args-parser-arguments-contains-key"></a>

<!-- signature:riwo.toolkit.args-parser.arguments-contains-key -->

Tests whether `args_hash` contains `key` without inserting an entry.

#### `riwo::toolkit::operator&` <a name="ref-args-parser-key-contains-arguments"></a>

<!-- signature:riwo.toolkit.args-parser.key-contains-arguments -->

Performs the same membership test with the key on the left, as in `key & args_hash`.

## Related APIs <a name="related"></a>

- [Parse command-line arguments with Toolkit](parse-arguments.md) walks through argument registration and parsing.
- [Toolkit argument parser example](args-parser.md) builds and runs the example.
- [Resolving typed configuration](configuration-api.md) shows how parsed options feed `resolve_config()`.
- [Toolkit API index](../reference/api-index-toolkit.md) lists the public top-level symbols in Toolkit.
