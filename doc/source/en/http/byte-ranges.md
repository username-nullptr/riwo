Byte range helpers parse request ranges and format response metadata.

## Headers and CMake {#header-and-cmake}

Include `<riwo/http/protocol/range.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

Parse the Range value first, then resolve it after determining the actual representation length. A range with no satisfiable slices can be reported with an unsatisfied Content-Range. Each resolved slice uses a starting offset and byte count.

## Public API {#declarations}

### `riwo::http::byte_range_spec` {#byte-range-spec}

{{signature:riwo.http.protocol.byte-ranges.byte-range-spec}}

One parsed byte-range request before representation length is known.

### `riwo::http::byte_range_spec::form` {#byte-range-spec-form}

{{signature:riwo.http.protocol.byte-ranges.byte-range-spec-form}}

Distinguishes explicit intervals, intervals open at the end and suffix byte counts.

### `riwo::http::byte_range_spec::form::closed` {#byte-range-spec-form-closed}

{{signature:riwo.http.protocol.byte-ranges.byte-range-spec-form-closed}}

Closed interval with inclusive first and last offsets.

### `riwo::http::byte_range_spec::form::open_ended` {#byte-range-spec-form-open-ended}

{{signature:riwo.http.protocol.byte-ranges.byte-range-spec-form-open-ended}}

Range from first offset through the end of the representation.

### `riwo::http::byte_range_spec::form::suffix` {#byte-range-spec-form-suffix}

{{signature:riwo.http.protocol.byte-ranges.byte-range-spec-form-suffix}}

Range containing the final requested number of bytes.

### `riwo::http::byte_range_spec::type` {#byte-range-spec-type}

{{signature:riwo.http.protocol.byte-ranges.byte-range-spec-type}}

Kind of the parsed range.

### `riwo::http::byte_range_spec::first` {#byte-range-spec-first}

{{signature:riwo.http.protocol.byte-ranges.byte-range-spec-first}}

Starting offset, or requested suffix length for the suffix form.

### `riwo::http::byte_range_spec::last` {#byte-range-spec-last}

{{signature:riwo.http.protocol.byte-ranges.byte-range-spec-last}}

Inclusive last offset when the form is closed.

### `riwo::http::range_specifier` {#range-specifier}

{{signature:riwo.http.protocol.byte-ranges.range-specifier}}

Range request with a unit and multiple requested intervals.

### `riwo::http::range_specifier::unit` {#range-specifier-unit}

{{signature:riwo.http.protocol.byte-ranges.range-specifier-unit}}

Lowercased range unit parsed from the field value.

### `riwo::http::range_specifier::ranges` {#range-specifier-ranges}

{{signature:riwo.http.protocol.byte-ranges.range-specifier-ranges}}

Parsed requests in header order.

### `riwo::http::resolved_byte_range` {#resolved-byte-range}

{{signature:riwo.http.protocol.byte-ranges.resolved-byte-range}}

Satisfiable byte slice in a concrete representation.

### `riwo::http::resolved_byte_range::offset` {#resolved-byte-range-offset}

{{signature:riwo.http.protocol.byte-ranges.resolved-byte-range-offset}}

Zero-based offset of the slice.

### `riwo::http::resolved_byte_range::length` {#resolved-byte-range-length}

{{signature:riwo.http.protocol.byte-ranges.resolved-byte-range-length}}

Number of bytes in the slice.

### `riwo::http::operator==` {#operator-equals}

{{signature:riwo.http.protocol.byte-ranges.operator-equals}}

Compares starting offsets and lengths.

### `riwo::http::content_range` {#content-range}

{{signature:riwo.http.protocol.byte-ranges.content-range}}

Parsed satisfied or unsatisfied Content-Range metadata.

### `riwo::http::content_range::unit` {#content-range-unit}

{{signature:riwo.http.protocol.byte-ranges.content-range-unit}}

Lowercased unit from the field value.

### `riwo::http::content_range::satisfied` {#content-range-satisfied}

{{signature:riwo.http.protocol.byte-ranges.content-range-satisfied}}

True when the value reports an explicit interval.

### `riwo::http::content_range::first` {#content-range-first}

{{signature:riwo.http.protocol.byte-ranges.content-range-first}}

Inclusive starting offset of a satisfied interval.

### `riwo::http::content_range::last` {#content-range-last}

{{signature:riwo.http.protocol.byte-ranges.content-range-last}}

Inclusive ending offset of a satisfied interval.

### `riwo::http::content_range::complete_length` {#content-range-complete-length}

{{signature:riwo.http.protocol.byte-ranges.content-range-complete-length}}

Total representation length when provided by the field.

### `riwo::http::content_range::length` {#content-range-length}

{{signature:riwo.http.protocol.byte-ranges.content-range-length}}

Computes the inclusive interval length, or zero for an unsatisfied range.

### `riwo::http::parse_range_header` {#parse-range-header}

{{signature:riwo.http.protocol.byte-ranges.parse-range-header}}

Parses the range unit and comma-separated intervals. Numeric parse errors are reported in sys_expected.

### `riwo::http::resolve_byte_ranges` {#resolve-byte-ranges}

{{signature:riwo.http.protocol.byte-ranges.resolve-byte-ranges}}

Resolves byte ranges against a known complete length. Skips unsatisfiable intervals and clips their ends to the representation.

### `riwo::http::parse_content_range` {#parse-content-range}

{{signature:riwo.http.protocol.byte-ranges.parse-content-range}}

Parses satisfied or unsatisfied range syntax, with optional complete length where permitted.

### `riwo::http::format_content_range` {#format-content-range}

{{signature:riwo.http.protocol.byte-ranges.format-content-range}}

Formats a resolved slice as a satisfied bytes Content-Range using the complete length.

### `riwo::http::format_unsatisfied_content_range` {#format-unsatisfied-content-range}

{{signature:riwo.http.protocol.byte-ranges.format-unsatisfied-content-range}}

Formats bytes */length for a range that could not be satisfied.

### `riwo::http::parse_multipart_byte_ranges_boundary` {#parse-multipart-byte-ranges-boundary}

{{signature:riwo.http.protocol.byte-ranges.parse-multipart-byte-ranges-boundary}}

Extracts the boundary from a multipart/byteranges Content-Type, or returns a parse error.

## Errors {#errors}

Parsers return expected errors for malformed syntax and out-of-range numeric fields. The resolver returns an empty collection when no supported ranges can be satisfied.

## See also {#related}

{{page:api.http.protocol}}
