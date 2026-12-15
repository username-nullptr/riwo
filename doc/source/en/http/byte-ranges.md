Byte range helpers parse request ranges and format response metadata.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/range.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Parse the Range value first, then resolve it after determining the actual representation length. A range with no satisfiable slices can be reported with an unsatisfied Content-Range. Each resolved slice uses a starting offset and byte count.

## Public API <a name="declarations"></a>

### `riwo::http::byte_range_spec` <a name="byte-range-spec"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec -->

One parsed byte-range request before representation length is known.

### `riwo::http::byte_range_spec::form` <a name="byte-range-spec-form"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-form -->

Distinguishes explicit intervals, intervals open at the end and suffix byte counts.

### `riwo::http::byte_range_spec::form::closed` <a name="byte-range-spec-form-closed"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-form-closed -->

Closed interval with inclusive first and last offsets.

### `riwo::http::byte_range_spec::form::open_ended` <a name="byte-range-spec-form-open-ended"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-form-open-ended -->

Range from first offset through the end of the representation.

### `riwo::http::byte_range_spec::form::suffix` <a name="byte-range-spec-form-suffix"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-form-suffix -->

Range containing the final requested number of bytes.

### `riwo::http::byte_range_spec::type` <a name="byte-range-spec-type"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-type -->

Kind of the parsed range.

### `riwo::http::byte_range_spec::first` <a name="byte-range-spec-first"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-first -->

Starting offset, or requested suffix length for the suffix form.

### `riwo::http::byte_range_spec::last` <a name="byte-range-spec-last"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-last -->

Inclusive last offset when the form is closed.

### `riwo::http::range_specifier` <a name="range-specifier"></a>

<!-- signature:riwo.http.protocol.byte-ranges.range-specifier -->

Range request with a unit and multiple requested intervals.

### `riwo::http::range_specifier::unit` <a name="range-specifier-unit"></a>

<!-- signature:riwo.http.protocol.byte-ranges.range-specifier-unit -->

Lowercased range unit parsed from the field value.

### `riwo::http::range_specifier::ranges` <a name="range-specifier-ranges"></a>

<!-- signature:riwo.http.protocol.byte-ranges.range-specifier-ranges -->

Parsed requests in header order.

### `riwo::http::resolved_byte_range` <a name="resolved-byte-range"></a>

<!-- signature:riwo.http.protocol.byte-ranges.resolved-byte-range -->

Satisfiable byte slice in a concrete representation.

### `riwo::http::resolved_byte_range::offset` <a name="resolved-byte-range-offset"></a>

<!-- signature:riwo.http.protocol.byte-ranges.resolved-byte-range-offset -->

Zero-based offset of the slice.

### `riwo::http::resolved_byte_range::length` <a name="resolved-byte-range-length"></a>

<!-- signature:riwo.http.protocol.byte-ranges.resolved-byte-range-length -->

Number of bytes in the slice.

### `riwo::http::operator==` <a name="operator-equals"></a>

<!-- signature:riwo.http.protocol.byte-ranges.operator-equals -->

Compares starting offsets and lengths.

### `riwo::http::content_range` <a name="content-range"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range -->

Parsed satisfied or unsatisfied Content-Range metadata.

### `riwo::http::content_range::unit` <a name="content-range-unit"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-unit -->

Lowercased unit from the field value.

### `riwo::http::content_range::satisfied` <a name="content-range-satisfied"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-satisfied -->

True when the value reports an explicit interval.

### `riwo::http::content_range::first` <a name="content-range-first"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-first -->

Inclusive starting offset of a satisfied interval.

### `riwo::http::content_range::last` <a name="content-range-last"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-last -->

Inclusive ending offset of a satisfied interval.

### `riwo::http::content_range::complete_length` <a name="content-range-complete-length"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-complete-length -->

Total representation length when provided by the field.

### `riwo::http::content_range::length` <a name="content-range-length"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-length -->

Computes the inclusive interval length, or zero for an unsatisfied range.

### `riwo::http::parse_range_header` <a name="parse-range-header"></a>

<!-- signature:riwo.http.protocol.byte-ranges.parse-range-header -->

Parses the range unit and comma-separated intervals. Numeric parse errors are reported in sys_expected.

### `riwo::http::resolve_byte_ranges` <a name="resolve-byte-ranges"></a>

<!-- signature:riwo.http.protocol.byte-ranges.resolve-byte-ranges -->

Resolves byte ranges against a known complete length. Skips unsatisfiable intervals and clips their ends to the representation.

### `riwo::http::parse_content_range` <a name="parse-content-range"></a>

<!-- signature:riwo.http.protocol.byte-ranges.parse-content-range -->

Parses satisfied or unsatisfied range syntax, with optional complete length where permitted.

### `riwo::http::format_content_range` <a name="format-content-range"></a>

<!-- signature:riwo.http.protocol.byte-ranges.format-content-range -->

Formats a resolved slice as a satisfied bytes Content-Range using the complete length.

### `riwo::http::format_unsatisfied_content_range` <a name="format-unsatisfied-content-range"></a>

<!-- signature:riwo.http.protocol.byte-ranges.format-unsatisfied-content-range -->

Formats bytes */length for a range that could not be satisfied.

### `riwo::http::parse_multipart_byte_ranges_boundary` <a name="parse-multipart-byte-ranges-boundary"></a>

<!-- signature:riwo.http.protocol.byte-ranges.parse-multipart-byte-ranges-boundary -->

Extracts the boundary from a multipart/byteranges Content-Type, or returns a parse error.

## Errors <a name="errors"></a>

Parsers return expected errors for malformed syntax and out-of-range numeric fields. The resolver returns an empty collection when no supported ranges can be satisfied.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
