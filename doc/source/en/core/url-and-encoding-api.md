`url` parses and owns URL components, while inheriting the mutable parameter interface for the query. The percent-encoding helpers operate on text independently, and `mime_type` offers file-path based content-type detection.

- Header: `<riwo/core/url.h>`
- Header: `<riwo/core/percent_encoding.h>`
- Header: `<riwo/core/mime_type.h>`
- Header: `<riwo/core/wildcard.h>`
- Include the relevant public header and link the Core component.

## Declarations {#declarations}

### `url` {#url-class}

{{signature:riwo.core.url-class}}

Parses and owns URL components and exposes query parameters.

### `url` {#url-string-constructor}

{{signature:riwo.core.url-string-constructor}}

Parses URL text without taking ownership of the input view.

### `url::format_string` {#url-format-string}

{{signature:riwo.core.url-format-string}}

Checks format strings for the URL formatting constructor and `emplace()` against the argument types.

### `url(fmt, args…)` {#url-format-constructor}

{{signature:riwo.core.url-format-constructor}}

Formats the arguments with `std::format` and parses the resulting text. Check `is_valid()` for URL syntax errors.

### `url(const std::string&)` {#url-std-string-constructor}

{{signature:riwo.core.url-std-string-constructor}}

Parses the supplied string. The new object owns the parsed components, so the input need only survive the call.

### `url(const char*)` {#url-c-string-constructor}

{{signature:riwo.core.url-c-string-constructor}}

Parses a null-terminated character string. Pass a non-null pointer to readable storage for the duration of the call.

### `url()` {#url-default-constructor}

{{signature:riwo.core.url-default-constructor}}

Constructs from empty URL text. Call `emplace()` to supply a URL later.

### `~url()` {#url-destructor}

{{signature:riwo.core.url-destructor}}

Releases the owned components and query parameters. Views into this object's storage expire.

### `url(const url&)` {#url-copy-constructor}

{{signature:riwo.core.url-copy-constructor}}

Creates an independent copy of the parsed state, including the query parameters.

### `operator=(const url&)` {#url-copy-assignment}

{{signature:riwo.core.url-copy-assignment}}

Copies the parsed state and returns this object. Reacquire any component or query views after assigning.

### `url(url&&)` {#url-move-constructor}

{{signature:riwo.core.url-move-constructor}}

Transfers the parsed state. The source is reset and can be supplied with new text by calling `emplace()`.

### `operator=(url&&)` {#url-move-assignment}

{{signature:riwo.core.url-move-assignment}}

Replaces this object's state with the source's state and resets the source. Self-assignment preserves the current state.

### `emplace(fmt, args…)` {#url-emplace-format}

{{signature:riwo.core.url-emplace-format}}

Formats the arguments and then replaces the URL by parsing the resulting text. Returns this object.

### `emplace(std::string_view)` {#url-emplace-text}

{{signature:riwo.core.url-emplace-text}}

Replaces every component and the query parameters by parsing the supplied text. Returns this object. Check `is_valid()` after the call.

### `fragment()` {#url-fragment}

{{signature:riwo.core.url-fragment}}

Returns a borrowed view of the decoded fragment. Use `has_fragment()` to distinguish an absent fragment from an empty fragment.

### `has_fragment()` {#url-has-fragment}

{{signature:riwo.core.url-has-fragment}}

Reports whether the fragment is present, including when the input ends in an empty fragment marker `#`.

### `operator std::string()` {#url-string-conversion}

{{signature:riwo.core.url-string-conversion}}

Explicitly converts the URL to its owning serialized string using `to_string()`.

### `set_address` {#url-address-setter}

{{signature:riwo.core.url-address-setter}}

Replaces the address component.

### `set_port` {#url-port-setter}

{{signature:riwo.core.url-port-setter}}

Sets the numeric port.

### `set_path` {#url-path-setter}

{{signature:riwo.core.url-path-setter}}

Sets and encodes the path component.

### `set_fragment` {#url-fragment-setter}

{{signature:riwo.core.url-fragment-setter}}

Sets the fragment component.

### `clear_fragment` {#url-clear-fragment}

{{signature:riwo.core.url-clear-fragment}}

Removes the fragment component.

### `protocol` {#url-protocol}

{{signature:riwo.core.url-protocol}}

Returns the protocol view stored by this URL.

### `host` {#url-host}

{{signature:riwo.core.url-host}}

Returns the host view.

### `port` {#url-port}

{{signature:riwo.core.url-port}}

Returns the parsed numeric port.

### `path` {#url-path}

{{signature:riwo.core.url-path}}

Returns the path component view.

### `encoded_path` {#url-encoded-path}

{{signature:riwo.core.url-encoded-path}}

Returns the path in its encoded representation.

### `encoded_query` {#url-encoded-query}

{{signature:riwo.core.url-encoded-query}}

Serializes the query parameters into an encoded query string.

### `has_query` {#url-has-query}

{{signature:riwo.core.url-has-query}}

Reports whether the URL contains query parameters.

### `is_valid` {#url-is-valid}

{{signature:riwo.core.url-is-valid}}

Reports whether parsing produced a valid URL.

### `to_string` {#url-to-string}

{{signature:riwo.core.url-to-string}}

Serializes a valid URL into an owning string.

### `resolve` {#url-resolve}

{{signature:riwo.core.url-resolve}}

Resolves an absolute or relative reference against a base URL.

### `to_hex_lower<CharT>()` {#to-hex-lower}

{{signature:riwo.core.to-hex-lower}}

Converts the low four bits of the input to one hexadecimal digit in `CharT`. Uses lowercase for letters.

### `to_hex_upper<CharT>()` {#to-hex-upper}

{{signature:riwo.core.to-hex-upper}}

Converts the low four bits of the input to one hexadecimal digit in `CharT`. Uses uppercase for letters.

### `from_percent_encoding` {#from-percent-encoding}

{{signature:riwo.core.from-percent-encoding}}

Decodes percent-encoded bytes using the selected escape marker.

### `to_percent_encoding` {#to-percent-encoding}

{{signature:riwo.core.to-percent-encoding}}

Encodes text while applying the include and exclude character sets.

### `wildcard_match()` {#wildcard-match}

{{signature:riwo.core.wildcard-match}}

Matches the entire input against a case-sensitive pattern. `?` consumes one code unit, and `*` consumes zero or more. Both arguments use the same character type. Returns `-1` on failure, `0` for a literal match, or a positive specificity rank for a wildcard match.

### `wildcard_match_rank()` {#wildcard-match-rank}

{{signature:riwo.core.wildcard-match-rank}}

Computes a rank for a successful match from the numbers of stars and question marks and the length of the input in code units. Lower ranks are more specific when comparing matches against the same input.

### `get` {#mime-get-path}

{{signature:riwo.core.mime-get-path}}

Returns a MIME type for a file path, optionally checking its signature first.

### `is_text` {#mime-is-text}

{{signature:riwo.core.mime-is-text}}

Classifies the path as text content.

### `is_binary` {#mime-is-binary}

{{signature:riwo.core.mime-is-binary}}

Classifies the path as binary content.

### `text_encoding` {#mime-text-encoding}

{{signature:riwo.core.mime-text-encoding}}

Returns the text encoding associated with the detected content.

### MIME stream overloads and registry types {#mime-stream-overloads}

#### `riwo::mime_type::path_t` {#mime-path-t}

{{signature:riwo.core.mime.path-t}}

Aliases `std::filesystem::path`, the type used by the path overloads.

#### `riwo::mime_type::mapping::suffix_type_map` {#mime-suffix-type-map}

{{signature:riwo.core.mime.suffix-type-map}}

Maps a lowercase extension including the leading dot to its MIME type.

#### `riwo::mime_type::mapping::mime_head_map` {#mime-mime-head-map}

{{signature:riwo.core.mime.mime-head-map}}

Maps byte-string signatures to MIME types. Signature matching prefers the longest matching prefix.

#### `riwo::mime_type::mapping::suffix` {#mime-suffix}

{{signature:riwo.core.mime.suffix}}

Returns the shared process-wide extension table by mutable reference.

#### `riwo::mime_type::mapping::signatures` {#mime-signatures}

{{signature:riwo.core.mime.signatures}}

Returns the shared table of byte signatures at the start of the examined data.

#### `riwo::mime_type::mapping::signatures_offset4` {#mime-signatures-offset4}

{{signature:riwo.core.mime.signatures-offset4}}

Returns the shared signature table searched four bytes into the examined prefix.

#### `riwo::mime_type::get` {#mime-get-stream}

{{signature:riwo.core.mime.get-stream}}

Reads a sample from an open narrow file stream and returns a detected type or `unknown`. It can clear stream flags and seek to the beginning for the short-file text check.

#### `riwo::mime_type::is_text` {#mime-is-text-stream}

{{signature:riwo.core.mime.is-text-stream}}

Reads from the current position and applies the text heuristic to a sample. Unopened streams return false.

#### `riwo::mime_type::is_binary` {#mime-is-binary-stream}

{{signature:riwo.core.mime.is-binary-stream}}

Returns the negated result of the stream text heuristic, including true for an unopened stream.

#### `riwo::mime_type::text_encoding` {#mime-text-encoding-stream}

{{signature:riwo.core.mime.text-encoding-stream}}

Reads up to four bytes at the current position for a byte order mark. Returns `unknown` when unmatched. In this implementation the UTF-16LE test runs before UTF-32LE and also matches its prefix.

## Behavior {#behavior}

Check `is_valid()` after constructing or replacing a URL. Use `protocol()`, `host()`, `port()`, and `path()` to inspect decoded components, `encoded_path()` when the encoded form is needed, and `encoded_query()` for the query string. The component accessors return views into URL-owned storage, so copy a view before mutating the URL if it must outlive that state. `resolve()` applies a reference to a base URL using URL resolution rules.

{{snippet:core.algorithms.percent-and-wildcard}}

### MIME stream detection and shared tables {#mime-stream-detection}

Path overloads can look up a lowercase suffix and probe file contents. The `magic_first` argument selects the order. The stream overloads read from their current position and can change stream state. Restore position and flags if another operation will reuse the stream. A short sample can trigger a seek to the beginning for text analysis.

The extension and signature maps are shared mutable objects. Make registry changes before starting concurrent detection, or synchronize modification and all readers externally. The tests are heuristics and may return `unknown`. A true result from `is_binary()` can also come from `is_text()` failing to open a file.

## Errors and boundary cases {#errors}

Malformed input leaves the URL invalid, which can be checked with `is_valid()`. `to_string()` returns an empty string for an invalid URL. Allocations in formatting, query encoding, or resolution may throw. MIME detection depends on the file extension and, when requested, file contents; stream overloads operate on seekable character file streams.

## Related documentation {#related}

- {{page:core.example.algorithms}}
- {{page:module.core}}
